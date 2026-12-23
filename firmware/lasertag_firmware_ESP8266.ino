/*
 * DIY LASER TAG - ESP8266 gun firmware (same sketch for both guns)
 * Board: any ESP8266 (NodeMCU / Wemos D1 mini), any ESP8266 core version
 * IMPORTANT: Arduino IDE -> Tools -> CPU Frequency -> 160 MHz (halves the time every Firebase call takes)
 * No extra libraries: Firebase is used through its REST API over HTTPS.
 *
 * Flow: the gun whose TSOP sees a shot is the TARGET. The shooter is the other player.
 * It uploads  hits/<gameId>/<eventId> = {shooter, target, ts(server time)}.
 *
 * Note: the TSOP1838 must be powered from 5V (VIN/VU), not 3.3V.
 *
 * TRIGGER:
 *   - The laser is switched by the trigger interrupt itself: ON the instant you press, OFF the instant you
 *     release (it stays on at least LASER_MIN_MS so a very quick tap is still visible). It never waits for the
 *     main loop, so network traffic cannot delay it.
 *   - The IR shot is rate-limited to one per FIRE_COOLDOWN. Holding the trigger fires at that rate, so
 *     tapping faster than that gains nothing and nobody needs to spam the switch.
 *
 * WI-FI (no re-upload needed to change network):
 *   1. On every boot the gun scans and joins the first network from this priority list that is in range:
 *        [network saved from your phone]  ->  NETS[0]  ->  NETS[1]  -> ...
 *   2. If none can be joined it opens its own setup hotspot "LaserTag-P1-Setup" (password: lasertag).
 *      Join it with your phone, open 192.168.4.1 (a page usually pops up by itself), type the SSID +
 *      password, Save. The gun stores it in flash, reboots and joins it.
 *   3. You can also force the setup hotspot: HOLD THE TRIGGER while powering on / pressing reset.
 *   The gun reports which network it joined to Firebase (/devices/P1) so the website can show it.
 *
 * Serial Monitor (115200) shows Wi-Fi / game / upload status. Set DEBUG_SERIAL false to silence it.
 */
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <EEPROM.h>

#ifndef IRAM_ATTR
#define IRAM_ATTR ICACHE_RAM_ATTR
#endif

#if F_CPU < 160000000L
#warning "Set Tools -> CPU Frequency -> 160 MHz: Firebase calls are about twice as fast, so the gun is blocked half as long."
#endif

// ======================= CONFIGURATION =======================
#define PLAYER_ID "P2"            // <<< set to "P1" or "P2" before uploading to each gun

// Known networks, highest priority first. Add more lines any time (SSID is case-sensitive).
// Networks that are not in range are simply skipped, so listing both the plain and the _EXT name is harmless.
struct Net { const char* ssid; const char* pass; };
const Net NETS[] = {
  { "aaidlink",     "qaswa058" },
  { "aaidlink_EXT", "qaswa058" },
  { "imran58_EXT",  "qaswa058" },
  { "ABC",          "qaswa058" },
};
const uint8_t NNETS = sizeof(NETS) / sizeof(NETS[0]);

const char* SETUP_AP_PASS = "lasertag";   // password of the setup hotspot (min 8 characters)

const char* DB_HOST   = "joko-cards-default-rtdb.asia-southeast1.firebasedatabase.app";
const String DB_URL   = String("https://") + DB_HOST;

const bool DEBUG_SERIAL = true;

const uint8_t PIN_TSOP = D1, PIN_TRIG = D5, PIN_IR = D6, PIN_LASER = D7, PIN_LED = D8;

const uint8_t  IR_BURSTS      = 20;     // carrier bursts per shot (still ONE shot)
const uint8_t  IR_CYCLES      = 23;     // 38 kHz cycles per burst (~600 us; TSOP1838 wants >= 10)
const uint16_t IR_GAP_US      = 700;    // gap between bursts (TSOP1838 needs >= 10 cycles gap)
const uint8_t  RX_MIN_BURSTS  = 8;      // min detected bursts to accept a shot (noise filter)
const uint8_t  RX_MAX_BURSTS  = 80;     // more than this = continuous interference, ignore
const uint32_t RX_END_GAP_US  = 8000;   // silence this long = the shot has ended
const uint32_t IMMUNITY_MS    = 5000;   // invulnerable after being hit
const uint32_t FIRE_COOLDOWN  = 400;    // ms between IR shots (protects the IR LED). Holding = auto-fire at this rate
const uint32_t LASER_MIN_MS   = 60;     // laser stays on at least this long so a quick tap is still visible
const uint32_t HEARTBEAT_MS   = 30000;  // how often the gun tells the website it is alive
const uint32_t WIFI_TRY_MS    = 12000;  // give each network this long to connect
const uint32_t PORTAL_MS      = 300000; // setup hotspot stays open this long, then the gun reboots and retries
// =============================================================

const char* OPPONENT = (PLAYER_ID[1] == '1') ? "P2" : "P1";

// ---- ISR shared state ----
volatile uint8_t  edgeCount = 0;
volatile uint32_t lastEdgeUs = 0;
volatile bool     trigFlag = false;
volatile bool     laserOn = false;
volatile uint32_t laserOnAt = 0;

void IRAM_ATTR onIrEdge() {          // TSOP output goes LOW while a carrier burst is received
  lastEdgeUs = micros();
  if (edgeCount < 255) edgeCount++;
}

// Trigger interrupt (fires on press AND release). It drives the laser directly so there is no delay,
// even if the main loop is busy talking to Firebase.
void IRAM_ATTR onTrigger() {
  if (digitalRead(PIN_TRIG) == LOW) {            // pressed: laser ON right now
    digitalWrite(PIN_LASER, HIGH);
    laserOn = true;
    laserOnAt = millis();
    trigFlag = true;                             // tells the main loop a new press happened
  } else if (laserOn && (millis() - laserOnAt) >= LASER_MIN_MS) {   // released: laser OFF right now
    digitalWrite(PIN_LASER, LOW);
    laserOn = false;
  }                                              // (a very short tap is switched off by updateLaser())
}

// ---- state ----
bool     immune = false;
uint32_t immuneStart = 0, lastShotMs = 0, rxBlockUntil = 0;
bool     fbOk = false, tlsReady = false;
String   gameId = "";
uint32_t nextTry = 0;
String   bootTag;
uint16_t seq = 0;

// Pending hit queue (offline buffer). Each entry is an idempotent event ID + the game it belongs to.
struct Hit { String id, game; uint32_t born; bool retried; };
const uint8_t QMAX = 8;
Hit queue[QMAX]; uint8_t qHead = 0, qLen = 0;

WiFiClientSecure tls;
HTTPClient httpc;                    // one shared client: the HTTPS connection is kept open between requests

void pollGame();

// ================= WI-FI SELECTION =================
enum WState { W_SCAN, W_TRY, W_UP, W_PORTAL };
WState   wstate = W_SCAN;
bool     scanning = false, portalReady = false, needHello = false;
uint32_t nextScanAt = 0, wStart = 0, lostSince = 0, portalStart = 0, nextHello = 0, nextBeat = 0;
uint8_t  wFails = 0;
String   curSsid = "";

#define MAXCAND 8
const char* cSsid[MAXCAND];
const char* cPass[MAXCAND];
uint8_t nCand = 0, ci = 0;

// network saved from the phone setup page (kept in flash, survives reboots and re-uploads)
char savedSsid[33] = "", savedPass[65] = "";
const uint8_t EE_MAGIC = 0xA5;

void loadSaved() {
  EEPROM.begin(128);
  if (EEPROM.read(0) == EE_MAGIC) {
    for (int i = 0; i < 33; i++) savedSsid[i] = EEPROM.read(1 + i);
    for (int i = 0; i < 65; i++) savedPass[i] = EEPROM.read(34 + i);
    savedSsid[32] = 0; savedPass[64] = 0;
  }
}
void saveNet(const String& s, const String& p) {
  EEPROM.write(0, EE_MAGIC);
  for (int i = 0; i < 33; i++) EEPROM.write(1 + i, i < (int)s.length() ? s[i] : 0);
  for (int i = 0; i < 65; i++) EEPROM.write(34 + i, i < (int)p.length() ? p[i] : 0);
  EEPROM.commit();
}
void forgetNet() { EEPROM.write(0, 0); EEPROM.commit(); }

bool visible(int n, const char* ssid) {
  for (int i = 0; i < n; i++) if (WiFi.SSID(i) == ssid) return true;
  return false;
}

void buildCandidates(int n) {                    // priority order: saved first, then the built-in list
  nCand = 0;
  if (savedSsid[0] && visible(n, savedSsid)) { cSsid[nCand] = savedSsid; cPass[nCand++] = savedPass; }
  for (uint8_t i = 0; i < NNETS && nCand < MAXCAND; i++)
    if (visible(n, NETS[i].ssid)) { cSsid[nCand] = NETS[i].ssid; cPass[nCand++] = NETS[i].pass; }
}

String htmlEsc(const String& s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '&') o += "&amp;"; else if (c == '<') o += "&lt;"; else if (c == '>') o += "&gt;";
    else if (c == '"') o += "&quot;"; else if (c == '\'') o += "&#39;"; else o += c;
  }
  return o;
}
String jsonEsc(const String& s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}

// ---- setup hotspot (captive portal) ----
ESP8266WebServer web(80);
DNSServer dns;

void portalPage() {
  String h = F("<!doctype html><meta name=viewport content='width=device-width,initial-scale=1'><title>Laser tag Wi-Fi</title>"
               "<body style='font:18px sans-serif;background:#04050d;color:#e9f4ff;padding:20px;max-width:480px;margin:auto'>"
               "<h2>Gun ");
  h += PLAYER_ID;
  h += F(" Wi-Fi setup</h2>");
  if (savedSsid[0]) { h += F("<p>Saved network: <b>"); h += htmlEsc(savedSsid); h += F("</b></p>"); }
  h += F("<form method=post action=/save>Network name (SSID, case-sensitive)<br>"
         "<input name=s maxlength=32 required style='width:100%;font-size:18px;margin:6px 0 14px;padding:8px'><br>"
         "Password<br><input name=p maxlength=64 type=password style='width:100%;font-size:18px;margin:6px 0 14px;padding:8px'><br>"
         "<button style='font-size:18px;padding:10px 20px'>Save and reboot</button></form>");
  if (savedSsid[0]) h += F("<form method=post action=/forget style='margin-top:24px'><button style='font-size:16px;padding:8px 16px'>Forget saved network</button></form>");
  web.send(200, "text/html", h);
}
void portalDone(const __FlashStringHelper* msg) {
  web.send(200, "text/html", String(F("<meta name=viewport content='width=device-width,initial-scale=1'><body style='font:18px sans-serif;padding:20px'>")) + msg + F("</body>"));
  delay(800);
  ESP.restart();
}
void portalSave() {
  String s = web.arg("s"), p = web.arg("p");
  if (s.length() == 0 || s.length() > 32 || p.length() > 64) { portalPage(); return; }
  saveNet(s, p);
  portalDone(F("Saved. The gun is rebooting and will join that network."));
}
void portalForget() {
  forgetNet();
  portalDone(F("Forgotten. The gun is rebooting."));
}

void startPortal() {
  wstate = W_PORTAL; portalStart = millis(); scanning = false;
  WiFi.disconnect();
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP((String("LaserTag-") + PLAYER_ID + "-Setup").c_str(), SETUP_AP_PASS);
  dns.start(53, "*", WiFi.softAPIP());           // every address opens the setup page
  if (!portalReady) {
    portalReady = true;
    web.on("/", HTTP_GET, portalPage);
    web.on("/save", HTTP_POST, portalSave);
    web.on("/forget", HTTP_POST, portalForget);
    web.onNotFound(portalPage);
  }
  web.begin();
  if (DEBUG_SERIAL) Serial.printf("Setup hotspot open: LaserTag-%s-Setup (password %s), page at 192.168.4.1\n", PLAYER_ID, SETUP_AP_PASS);
}

// ---- joining a network ----
void beginTry(uint32_t now) {
  if (DEBUG_SERIAL) Serial.printf("Trying Wi-Fi '%s'\n", cSsid[ci]);
  WiFi.begin(cSsid[ci], cPass[ci]);
  wstate = W_TRY; wStart = now;
}
void allFailed(uint32_t now) {
  if (++wFails >= 2) { startPortal(); return; }  // nothing worked twice: open the setup hotspot
  nextScanAt = now + 3000; wstate = W_SCAN; scanning = false;
}

void wifiTask(uint32_t now) {
  switch (wstate) {
    case W_SCAN: {
      if (!scanning) {
        if (now < nextScanAt) return;
        WiFi.disconnect();
        WiFi.scanNetworks(true, true);           // async: the gun keeps working while it scans
        scanning = true;
        return;
      }
      int n = WiFi.scanComplete();
      if (n == WIFI_SCAN_RUNNING) return;
      scanning = false;
      if (n >= 0) { buildCandidates(n); WiFi.scanDelete(); } else nCand = 0;
      if (DEBUG_SERIAL) Serial.printf("Scan found %d networks, %u known in range\n", n, nCand);
      if (nCand > 0) { ci = 0; beginTry(now); } else allFailed(now);
      return;
    }
    case W_TRY:
      if (WiFi.status() == WL_CONNECTED) {
        wstate = W_UP; wFails = 0; lostSince = 0;
        curSsid = cSsid[ci]; needHello = true; nextHello = 0;
        if (DEBUG_SERIAL) Serial.printf("Wi-Fi connected to '%s'\n", curSsid.c_str());
      } else if (now - wStart > WIFI_TRY_MS) {
        WiFi.disconnect();
        if (++ci < nCand) beginTry(now); else allFailed(now);
      }
      return;
    case W_UP:
      if (WiFi.status() == WL_CONNECTED) lostSince = 0;
      else if (lostSince == 0) lostSince = now;
      else if (now - lostSince > 20000) {        // lost it for good: pick a network again
        lostSince = 0; fbOk = false; nextScanAt = 0; wFails = 0;
        wstate = W_SCAN; scanning = false;
        if (DEBUG_SERIAL) Serial.println("Wi-Fi lost, searching again");
      }
      return;
    default: return;
  }
}

// ---------- 38 kHz IR transmit ----------
// Square wave timed with the CPU cycle counter (works on every ESP8266 core version, 80 or 160 MHz).
// One burst = IR_CYCLES carrier periods of ~26.3 us (38 kHz), 50% duty.
void irBurst() {
  const uint32_t HALF = (uint32_t)ESP.getCpuFreqMHz() * 1000UL / 76UL;   // CPU cycles per half period
  noInterrupts();                                   // keep the carrier clean (~600 us only)
  uint32_t t = ESP.getCycleCount();
  for (uint8_t i = 0; i < IR_CYCLES; i++) {
    digitalWrite(PIN_IR, HIGH);
    t += HALF;
    while ((int32_t)(ESP.getCycleCount() - t) < 0) { }
    digitalWrite(PIN_IR, LOW);
    t += HALF;
    while ((int32_t)(ESP.getCycleCount() - t) < 0) { }
  }
  interrupts();
}

void fireShot() {                                // IR only; the laser is handled by the trigger interrupt
  for (uint8_t i = 0; i < IR_BURSTS; i++) {
    irBurst();
    delayMicroseconds(IR_GAP_US);
    yield();
  }
  digitalWrite(PIN_IR, LOW);                     // IR LED off the moment the shot is done
  rxBlockUntil = millis() + 60;                  // don't let our own IR LED trigger our own TSOP
  lastShotMs = millis();
}

// Turns the laser off after a very short tap (the interrupt could not, because of LASER_MIN_MS).
// Also a safety net: the laser can never stay on while the trigger is released.
void updateLaser() {
  if (laserOn && digitalRead(PIN_TRIG) == HIGH && (millis() - laserOnAt) >= LASER_MIN_MS) {
    noInterrupts();
    if (digitalRead(PIN_TRIG) == HIGH) { digitalWrite(PIN_LASER, LOW); laserOn = false; }
    interrupts();
  }
}

void handleTrigger(uint32_t now) {
  if (now - lastShotMs <= FIRE_COOLDOWN) { trigFlag = false; return; }   // cooling down: extra presses are ignored
  if (trigFlag || digitalRead(PIN_TRIG) == LOW) {                        // new press OR trigger held
    trigFlag = false;
    fireShot();
  }
}

// ---------- receive ----------
void clearEdges() { noInterrupts(); edgeCount = 0; interrupts(); }

void enqueueHit(uint32_t now) {
  if (gameId.length() == 0) pollGame();          // don't know the game yet? ask Firebase right now
  if (gameId.length() == 0) {                    // still nothing -> there is no game to score in
    if (DEBUG_SERIAL) Serial.println("Hit NOT uploaded: no game found (is Firebase reachable / is a game started?)");
    return;
  }
  if (qLen == QMAX) { qHead = (qHead + 1) % QMAX; qLen--; }   // drop oldest
  Hit &h = queue[(qHead + qLen) % QMAX];
  h.id = String(PLAYER_ID) + "_" + bootTag + "_" + String(++seq);  // unique per physical hit
  h.game = gameId; h.born = millis(); h.retried = false; qLen++;
}

void handleReceive(uint32_t now) {
  if (immune) {                                   // 5 s immunity: ignore the TSOP completely
    if (now - immuneStart >= IMMUNITY_MS) { immune = false; clearEdges(); }
    else { clearEdges(); return; }
  }
  if (now < rxBlockUntil) { clearEdges(); return; }
  noInterrupts(); uint8_t c = edgeCount; uint32_t last = lastEdgeUs; interrupts();
  if (c == 0) return;
  if (c > RX_MAX_BURSTS) { clearEdges(); return; }
  if (micros() - last > RX_END_GAP_US) {          // silence => the whole burst train is finished
    if (c >= RX_MIN_BURSTS) {                     // ONE shot -> ONE hit, however many bursts
      immune = true; immuneStart = now;
      if (DEBUG_SERIAL) Serial.printf("HIT detected (%u bursts)\n", c);
      enqueueHit(now);
      immuneStart = millis();                     // immunity counts from after any blocking lookup
    }
    clearEdges();
  }
}

// ---------- LED ----------
void updateLed(uint32_t now) {
  if (immune) { digitalWrite(PIN_LED, LOW); return; }
  if (wstate == W_PORTAL) { digitalWrite(PIN_LED, (now / 80) & 1); return; }   // fast blink = setup hotspot is open
  bool ok = (WiFi.status() == WL_CONNECTED) && fbOk;
  digitalWrite(PIN_LED, ok ? HIGH : ((now / 250) & 1));   // solid = connected, slow blink = connecting
}

// ---------- Firebase REST ----------
// The HTTPS connection is kept open between requests (a fresh TLS handshake costs 1-2 s on an ESP8266).
// If the kept-open connection has gone stale, the request is repeated once on a new connection.
int http(const char* method, const String& path, const String& body, String& resp) {
  int code = -1;
  for (uint8_t attempt = 0; attempt < 2; attempt++) {
    httpc.setTimeout(4000);
    if (!httpc.begin(tls, DB_URL + path)) return -1;
    httpc.addHeader("Content-Type", "application/json");
    code = httpc.sendRequest(method, body);
    if (code > 0) resp = httpc.getString();
    httpc.end();
    if (code > 0) return code;
    tls.stop();
  }
  return code;
}

void pollGame() {
  String r; int code = http("GET", "/game/id.json", "", r);
  if (code == 200) {
    fbOk = true; r.trim(); r.replace("\"", "");
    String g = (r == "null") ? "" : r;
    if (g != gameId && DEBUG_SERIAL) Serial.printf("Game id: '%s'\n", g.c_str());
    gameId = g;
  } else {
    fbOk = false;
    if (DEBUG_SERIAL) Serial.printf("Game lookup failed: %s (code %d)\n", HTTPClient::errorToString(code).c_str(), code);
  }
}

void uploadHead() {
  Hit &h = queue[qHead];
  if (millis() - h.born > 60000UL) { qHead = (qHead + 1) % QMAX; qLen--; return; }   // stale
  String body = String("{\"shooter\":\"") + OPPONENT + "\",\"target\":\"" + PLAYER_ID +
                "\",\"ts\":{\".sv\":\"timestamp\"}}";
  String r; int code = http("PUT", "/hits/" + h.game + "/" + h.id + ".json", body, r);
  if (code == 200) {
    if (DEBUG_SERIAL) Serial.printf("Hit uploaded: %s\n", h.id.c_str());
    fbOk = true; qHead = (qHead + 1) % QMAX; qLen--; nextTry = 0;
  } else if (code == 401) {                       // rules said no
    // The game id is only looked up when needed, so it may be stale (a new game started). Check once.
    bool resend = false;
    if (!h.retried) {
      h.retried = true;
      String before = h.game;
      pollGame();
      if (gameId.length() && gameId != before) { h.game = gameId; resend = true; }
    }
    if (resend) {
      if (DEBUG_SERIAL) Serial.println("Game changed, re-sending the hit to the new game");
      nextTry = 0;
    } else {                                      // game not started yet / already over / duplicate: final
      if (DEBUG_SERIAL) Serial.printf("Hit REJECTED by database rules: %s\n", r.c_str());
      fbOk = true; qHead = (qHead + 1) % QMAX; qLen--; nextTry = 0;
    }
  } else {                                        // network problem: keep it and retry with the SAME event ID
    if (DEBUG_SERIAL) Serial.printf("Upload failed: %s (code %d), will retry\n", HTTPClient::errorToString(code).c_str(), code);
    fbOk = false; nextTry = millis() + 2000;
  }
}

// Tell the website which Wi-Fi this gun joined (sent on every boot / reconnect), then a heartbeat every 30 s.
bool sendHello() {
  String body = String("{\"ssid\":\"") + jsonEsc(curSsid) + "\",\"ip\":\"" + WiFi.localIP().toString() +
                "\",\"rssi\":" + String(WiFi.RSSI()) +
                ",\"boot\":{\".sv\":\"timestamp\"},\"seen\":{\".sv\":\"timestamp\"}}";
  String r; int code = http("PUT", String("/devices/") + PLAYER_ID + ".json", body, r);
  if (DEBUG_SERIAL) Serial.printf("Reported Wi-Fi '%s' to the website (code %d)\n", curSsid.c_str(), code);
  if (code == 200) fbOk = true;
  return code == 200 || code == 401;              // 401 = rules not updated yet: don't keep retrying
}
void heartbeat() {
  String body = String("{\"rssi\":") + String(WiFi.RSSI()) + ",\"seen\":{\".sv\":\"timestamp\"}}";
  String r; int code = http("PATCH", String("/devices/") + PLAYER_ID + ".json", body, r);
  fbOk = (code == 200 || code == 401);
}

void network(uint32_t now) {
  if (wstate != W_UP || WiFi.status() != WL_CONNECTED) { fbOk = false; return; }
  if (edgeCount > 0 || now < rxBlockUntil) return;       // never start a request mid-shot
  if (!tlsReady) {                                       // one-time TLS setup
    tlsReady = true;
    if (DEBUG_SERIAL) Serial.printf("IP %s\n", WiFi.localIP().toString().c_str());
    // Small buffers save memory, but only if the server supports them; otherwise keep the defaults.
    if (tls.probeMaxFragmentLength(DB_HOST, 443, 1024)) tls.setBufferSizes(1024, 512);
    return;
  }
  if (qLen > 0 && now >= nextTry) { uploadHead(); return; }          // scoring always goes first

  // Everything below is housekeeping. A request blocks the gun for a moment, so it only runs while nobody
  // is shooting: trigger released and no shot in the last 2 seconds.
  if (digitalRead(PIN_TRIG) == LOW || now - lastShotMs < 2000) return;
  if (needHello && now >= nextHello) {
    if (sendHello()) { needHello = false; nextBeat = now + HEARTBEAT_MS; pollGame(); } else nextHello = now + 5000;
    return;
  }
  if (!needHello && now >= nextBeat) { nextBeat = now + HEARTBEAT_MS; heartbeat(); }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TSOP, INPUT);
  pinMode(PIN_TRIG, INPUT_PULLUP);
  pinMode(PIN_IR, OUTPUT);    digitalWrite(PIN_IR, LOW);
  pinMode(PIN_LASER, OUTPUT); digitalWrite(PIN_LASER, LOW);
  pinMode(PIN_LED, OUTPUT);
  bool forcePortal = (digitalRead(PIN_TRIG) == LOW);     // trigger held while powering on = Wi-Fi setup
  attachInterrupt(digitalPinToInterrupt(PIN_TSOP), onIrEdge, FALLING);
  attachInterrupt(digitalPinToInterrupt(PIN_TRIG), onTrigger, CHANGE);   // press AND release
  bootTag = String(ESP.getChipId() ^ micros(), HEX);
  tls.setInsecure();                              // personal project: skip certificate pinning
  loadSaved();
  WiFi.persistent(false);                         // don't wear the flash on every connection attempt
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  if (DEBUG_SERIAL) Serial.printf("\nLaser tag gun %s starting at %u MHz\n", PLAYER_ID, ESP.getCpuFreqMHz());
  if (forcePortal) startPortal();                 // otherwise wifiTask() scans and joins in the background
}

void loop() {
  uint32_t now = millis();
  handleTrigger(now);
  updateLaser();
  handleReceive(now);
  updateLed(now);
  if (wstate == W_PORTAL) {
    dns.processNextRequest();
    web.handleClient();
    if (now - portalStart > PORTAL_MS) ESP.restart();   // nobody used it: reboot and try the known networks again
  } else {
    wifiTask(now);
    network(now);
  }
  yield();
}
