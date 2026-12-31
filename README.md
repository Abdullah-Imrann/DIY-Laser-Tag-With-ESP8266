**Project Name - Complete DIY Laser Tag System**

**Brief Description:**
A complete DIY Laser Tag System with realtime scoreboard and different game modes 

**Full disclosure: the firmware is currently fully AI-generated because I'm still learning to code it.**

**Everything else is done by me.**

**Why I Built It:**

My siblings and cousins went laser tag once and my younger bros found it really fun but I found it a little expensive so thought of building it by myself at home so we can play anywhere, anytime. 

**How it works:**

Principle - When the TSOP sensor senses IR Light from the IR LED (at 38kHz) it registers a hit. 

All powered by 4xNiMh 1.2V AA batteries

The ESP8266 is connected to an HW-493 5V laser module (for aiming), a 5mm 940nm IR LED (for shooting bursts of 38kHz), a momentary microswitch with a lever (looks like a gun trigger), an indicator LED (green for P1 and red for P2) and a TSOP 1838 'module' for detecting hits. 

While the trigger is pressed, the laser module turns on (via a 2N2222 transistor that allows current from the batteries) and the IR LED emits bursts of 38kHz IR light (also via a transistor). There are 1kohm resistors between the ESP GPIOs and transistor bases. 

The indicator LED blinks while it's connecting to WiFi and turns solid once connected. 

If it fails to connect to any network withing 30 seconds then it starts blinking very quickly which means that it's hosting its own hotspot and you can connect to it and allow it to connect to any network of your choice by entering an SSID and password which means it's 100% portable and can be played anywhere (you can even connect it to your phones hotspot). 

Alternatively, you can press and hold the trigger whole turning the gun on so it boots on hotspot mode. 

**How to use it:**
1. Plug the batteries in and shut the lid.
2. Wear the vest using the double d-ring belt (put the belt in through one slot, remove it from the other and put it around your waist).
3. Wait for the LED on top to turn solid or connect to it's hotspot (LaserTag-<P1/P2>-Setup) and choose your own network to connect to.
4. Open the laser tag website, select your game mode and hit start.

**CAD and enclosure:**

 - 3D Model (STEP) - [CAD/Laser-Tag-Final.step](CAD/Laser-Tag-Final.step)

 
 - Tinkercad source (view on tinker CAD) - https://www.tinkercad.com/things/8yantQHOeNL-diy-laser-tag?sharecode=eGc8kagFU9GS2z6YZMxB4eLwEJyXd105Pj5Qm6O-_cA


**Repo Contents and Media:**
PCB/ - PCB source files and Gerber archive
firmware/ - Full device/ESP code 
BOM.csv - Matching bill of materials
CAD/ - .step assembly

IMPORTANT MEDIA/ASSETS TO VIEW:

[images/finishedGunIMG1.png](images/finishedGunIMG1.png) and [images/finishedGunIMG2.png](images/finishedGunIMG2.png)
 - Complete 3D annotated case view along with components inside. 
images/

[images/finishedVestIMG.jpg](images/finishedVestIMG.jpg) 

- 3D annotated vest view

[images/PCB.jpg](images/PCB.jpg) and [images/PCBFinalIMG.png](images/PCBFinalIMG.png)

- Final PCB image. Has 30 pins in the centre for the ESP (15 on either side). 5, 2 pin screw terminal blocks for the 4 components (laser module, IR LED, indicator LED and microswitch) + 1 for the power coming from the batteries. And 1, 3 pin screw terminal block for the TSOP Module.

**Prototype video -** https://drive.google.com/file/d/1ZKB9YoxGKjo1LpudZtFnUrEsTVegnxV4/view?usp=sharing
**Prototype images-** [images/pt1.jpg](images/pt1.jpg), [images/pt2.jpg](images/pt2.jpg), [images/pt3.jpg](images/pt3.jpg) and  [images/ptVest.jpg](images/ptVest.jpg),

[images/circuit-diagram.png](images/circuit-diagram.png)

- Complete circuit diagram of the prototype, nothing has changed, only put into the form of a PCB.

[images/webSS1.png](images/webSS1.png) and [images/webSS2.png](images/webSS2.png)  

- Screenshots of the fully functioning realtime scoreboard website


**BOM**

[BOM.csv](BOM.csv)

**Journal**
[journal.md](journal.md)

