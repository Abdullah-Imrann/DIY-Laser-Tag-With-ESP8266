---
title: "DIY-Laser-Tag-With-ESP8266"
github: "https://github.com/Abdullah-Imrann/DIY-Laser-Tag-With-ESP8266"
description: "A complete laser tag system with realtime scoreboard and different game modes."
created_at: "2026-12-20"
total_time: "~10h"
---

## December 21, 2026: DIY Laser Tag System with ESP8266 and Firebase RDB

I built a DIY Laser Tag System prototype with cardboard and esp8266 before joining fabricate. I am submitting this prototype design entry upfront so reviewers know what already exists, and I am joining to turn this into a proper, clean device with a custom PCB and 3D printed casing.

NOTE - A short demo video of how the whole system works is also attached. 

## **PFA DemoVid.mp4, https://drive.google.com/file/d/1ZKB9YoxGKjo1LpudZtFnUrEsTVegnxV4/view?usp=sharing ** - Please note that the 2 laser dots are not a malfunction. The other person in the video decided to point their gun where I was pointing mine.

How it all works:
There are 2 guns and each gun (powered by 4xNiMh AA batteries) is connected to firebase realtime database for communcation with the realtime scoreboard (html, css and js website) that has 3 different game modes - 1. Time (player that can get the most shots in a specific duration wins) ; 2. Target (player that reaches the target number of shots first wins) ; 3. Limited lives (the most thrilling one - each player gets a specific number of lives, 2, 5, 10 or custom number entered by the user and whichever player loses all their lives first loses). Screenshots of the website have been uploaded.

**PFA webSS1.png and webSS2.png**

Each ESP is connected to a 5V laser module for aiming (HW493), 5mm IR LED for shooting, 38kHz ir receiver for hit detection (TSOP1838), momentary microswitch (looks like a gun trigger - KW11-3Z) and an indicator LED (green for p1 and red for p2). The indicator LED blinks while connecting to WiFi and turns solid when connected. If you take it to a friends house where the WiFi network is unfamiliar, you can connect to the ESPs own hosted network and select a network to connect to manually by entering the SSID and password so you can take it anywhere and play stress-free (it's 100% portable). 

Simply put, while the trigger is pressed, the ESP sends signals to the IR LED to emit bursts of 38kHz IR light and the laser module to be on. When the TSOP detects IR light (as in the person has been shot), the node posts the event to firebase. The website also reads every event from the DB and updates the score accordingly.

Two 2N2222 transistors switch the power from the battery side to the laser module and IR LED along with a 1k ohm resistor betweeen the transistor base and ESP8266 GPIO pin.

The current vest is just a piece of cardboard with a TSOP1838 stuck onto it and a string going around the waist to hold it but in the future we plan to implement a double D-ring belt.
**Images of the current prototype - PFA pt1.jpg, pt2.jpg, pt3.jpg and ptVest.jpg**
**Image of curcuit diagram - PFA circuit-diagram.png**

**All these images are in the github repo too. (except the video)**
________________________________________________________________________

## **Next Steps: PCB & 3D Case Plan**

The goal of this phase is to transition from the working prototype to a refined product by getting a custom PCB and 3D printed casing. These are the 2 main things I haven't done and exactly why I need the funds. I want to replace the breadboard wiring and bulky ugly cardboard case with a proper, solid, 'polished' look and feel.

**I have 0 experience with designing a custom PCB and very little experience and knowledge about 3D printing so the next few journals will cover my journey designing the PCB and casing!**

<img width="3072" height="3072" alt="ptVest" src="<img width="1677" height="1037" alt="webSS1" src="https://github.com/user-attachments/assets/afdf6eab-cd88-4bae-8356-690207e22b7f" /><img width="1660" height="1047" alt="webSS2" src="https://github.com/user-attachments/assets/cd4cd782-8eb1-49a8-bb9d-b04492698b3a" />
" />
<img width="3072" height="3072" alt="pt3" src="https://github.com/user-attachments/assets/8cf7e6b4-9c9c-4c9b-b853-b3d0527d77a2" />
<img width="3072" height="3072" alt="pt2" src="https://github.com/user-attachments/assets/50398b36-406d-49f6-8ca1-50f6402ab93a" />
<img width="3072" height="3072" alt="pt1" src="https://github.com/user-attachments/assets/3d9c1034-4cd5-4c94-94ce-5cb5bd1374c3" />
<img width="2230" height="1433" alt="circuit-diagram" src="https://github.com/user-attachments/assets/19fc7fb1-1dd0-427b-b406-091a9714ff28" />
**Prototype Video -** https://drive.google.com/file/d/1ZKB9YoxGKjo1LpudZtFnUrEsTVegnxV4/view?usp=sharing

**Total time spent: 1h**
_________________________________________________________________________________________________________________________________________

## December 22, 2026: Started designing the PCB
I've never designed a PCB so I didn't even know which software to use so asked gemini and opened up EasyEDA(web).

I created a new project and when the workplace first loaded I was completely lost. I had no idea where to start or what to do, so I used gemini live again and understood what was supposed to be done.

I had no idea which part numbers/model numbers correspond to the parts I have so after looking them up I started working - adding the components and wiring them up. 

That's all I actually did but because I had no experience with designing PCBs or using the software that is used to design them, it consumed lots of time. 

I used 5, 2-pin terminal blocks (5mm pitch), 1 for the laser module, one for the IR LED, one for the microswitch, one for the indicator led and for the power from the batter. And one 3-pin terminal block (5mm pitch) for the TSOP. 

3 resistor spaces (2 for the 1k ohm resistors going from the base of the 2N2222 transistors to the esp GPIOs and 1 220 ohm resistor between the indicator LEDs abode and ESP GPIO) 

**PFA schematic.jpg** 
<img width="1080" height="846" alt="schematic" src="https://github.com/user-attachments/assets/daba2c50-0bca-4ed4-8da9-bf9ad876d7be" />

**Total time spent: 2h**
_________________________________________________________________________________________________________________________________________

## December 22, 2026: Finished with the PCB

I finished with the schematic and got back to my computer now but had no idea what steps to take next (in order to go from this design to a custom PCB that can actually be ordered and used in a physical form). 

So I spinned up gemini live again and asked him what to do next. He said click Design then Convert to PCB so I did and then in the PCB editor page there were all my components scattered around and I had to select the dimensions of the PCB. 

I needed good amount of room for wriring the components from the PCB but didn't want to make the gun too long so I decided to make it 100x50mm. 


There were just blue traces going from component to component all over the pcb and I figured I had to make the connections. 

As I started making the connections I learned that no 2 wires can cross each other on the same layer (I'm using a 2 layer PCB). I got so frustrated trying to manually wire everything up for so long but then learned that there's an auto route option. So I arranged the components the way I wanted to and selected auto route. It said it successfully finished everything successfully. 

Although, when I was rechecking the connections I realised that the connections going to the ESP were not in the same places as my ESP that I have at home. In other words the pin layout of that ESP in my schematic wasn't matching with the pin layout of the esp I had. 

This confused me a lot. I couldn't figure why that happened so I thought the auto route made a mistake but then learned that the footprint of the ESP wasn't matching mine. 

So I went back to the library looking for an ESP model that has the same footprint as mine but I couldn't find any so gemini told he that I had to make a custom footprint but I didn't know how to so with a little help with gemini live I made a custom footprint that matches my ESPs and applied it to the part. 

Then auto routed again and checked all the connections. It was all perfect.

So with that we come to the end of the PCB deignig. 

- Next we'll start with designing the 3D case of the gun and vest in tinkercad
<img width="756" height="1493" alt="PCB" src="https://github.com/user-attachments/assets/de0e67b7-1020-4036-91dc-a08cebde1b34" />
<img width="844" height="2135" alt="footprint" src="https://github.com/user-attachments/assets/30809a02-7a5b-421f-ae5e-c2691097f2a9" />


**Total time spent: 2.5h**
_________________________________________________________________________________________________________________________________________

## December 23, 2026: Started designing 3D case for gun

Done with the prototype.
Done with the PCB.

Started with the 3D designing in Tinkercad.

I was quite confident I'd come up with a simple gun design, I was only concerned about how I'd make room for the AA batteries because the battery holder I have holds them in one row, flat - so it occupies some space.

After thinking about it for a while, the best I could come up with is putting it as a block towards the front, below the barrel (I mean the main gun thing).

I aimed to make it 150mm in length or less and 60mm or less in width which is already quite large for a toy gun but I still ended up with a design 180mm in length and 75mm in width which is a bit large for a laser tag gun but I think it's fine.

I wanted to be able to print the gun in 2 halves that can be screwed or held together in someway so that I could assemble everything, put it in the gun and then close it. I couldn't figure out how to do it yet so I just went ahead with designing the whole thing and I'll figure something out later.

I also need to learn how to make a cap for the battery holder. Right now, I don't know how to design a cap with a screw or a cap that just snaps shut so I'll learn that and then implement it later towards the end.

So now all that's left is:
1. Design the case for the vest.
2. Figure out how to slpit the gun into halves
3. Figure out how to close the battery area with a lid that screws or snaps shut
4. Check how much all the parts I need will cost along with the PCB and 3D printing and make the BOM.csv.
> And most importantly, sort my github repo and write the README.md

This may be simple for many people but because I had nearly 0 experience with 3D designing it took me some time.

You can find screenshots of my work - PFA CADss1,2,3,4.png

There's 2 holes in the front, one for the IR LED and one for the laser module. There's 2 holes in the trigger area for the pins of the trigger/microswitch. One hole at the back for the TSOP wires and the big open box looking thing placed vertically towards the front of the gun is where the battery holder will be placed and I need to design a lid for it.

The indicator LED has to come from the top of the gun so I need to close it from the top (definetly shouldn't have left it open and thought about it earlier)

- **Important Note - the code was all written in the prototype phase and is uploaded under firmware/ on github**

That's about it for now.
<img width="831" height="582" alt="CADss4" src="https://github.com/user-attachments/assets/a94dfddd-84a4-4860-9a29-633143984f9d" />
<img width="1197" height="977" alt="CADss3" src="https://github.com/user-attachments/assets/817e6d9b-5aab-4454-bbcb-889f898b740c" />
<img width="1739" height="972" alt="CADss2" src="https://github.com/user-attachments/assets/baffc79b-19dd-456f-b7aa-70f32dae76a9" />
<img width="611" height="636" alt="CADss1" src="https://github.com/user-attachments/assets/5092ed74-356e-4b41-8b5f-7fd613074bce" />


**Total time spent: 2h**
_________________________________________________________________________________________________________________________________________

## December 24, 2026: Continued designing the casing

I learned that fabricate needs a .STEP file and I'm designing on Tinkercad (doesn't support .STEP) so was just thinking about converting the whole model at the end once.

I also learned that you need all the components/electronics in the casing so I was just downloading 3D models of my components from the web to implement them in my design.

Also, earlier I had 2 holes for the pins of my microswitch in the trigger area to connect wires from the other side. However I decided to replace the holes with one rectangular 12x0.9mm block hole because I was not sure the holes were perfect.

About splitting the gun in half for assembly, I thought I'll just have a lid that has magnets (both in the top of the main body of the gun and the lid). Same goes for the battery area because I figured I'd be able to just assemble all the electronics from the top only. So I went ahead and designed the lid for the top of the gun and the battery area.

## **IMPORTANT NOTE - The gun body has a hole deep enough to house 2 magnets. The cap does not have any hole to place a magnet. The magnets on the lid will be exposed and just superglued directly on the lid. The magnets on the lid will then go into the hole of the gun body which already has one magnet at the bottom of the hole. Both magnets are attracted to each other and the gun stays closed.

The magnets are 3mm in height and 6mm in diameter so the holes are 6.4mm in dia and 6.4mm in height considering the 3D printing shrink and other factors. **

Now all I need to do is:
> Design the case for the vest
> Convert the whole design into .STEP
> Prepare the BOM
> Sort out the github repo

For today, I put all the components in the design (laser module and IR LED in the front, hole for the TSOP from the back, PCB in the main gun and trigger in the trigger area). I also found a way to shut the gun top and the battery area.

## **All important details about the design will go in the REAME on github once everything is finalised**
<img width="1037" height="480" alt="CADss6" src="https://github.com/user-attachments/assets/e8569b4a-6cfc-4958-b319-57deabb3624b" />


**Total time spent: 2h**
_________________________________________________________________________________________________________________________________________

## December 25, 2026: Designed a hinge to close the battery area and done with gun

The magnets didn't seem suitable for the battery area so replaced it with a hinged door that snaps shut. 

I had no idea how to create a hinge so followed a 20 minute long YouTube tutorial and tried to create the best hinge I could. 

Fully done with the gun, now all that remains is the BOM, github repo and vest designing
<img width="697" height="445" alt="finishedGunIMG2" src="https://github.com/user-attachments/assets/6d325821-ac24-4bf6-89bc-58afbc349318" />
<img width="911" height="562" alt="finishedGunIMG1" src="https://github.com/user-attachments/assets/28b6d272-e437-416d-b649-857d661c398b" />

**Total time spent: 1h**
_________________________________________________________________________________________________________________________________________

## December 27, 2026: Finished designing vest and finished preparing BOM

You can find images of the vest.

The BOM is updated on both fabricate and github.

So now I'm done with everything:

Designing the PCB
Designing the 3D case for gun and vest
Preparing the BOM
Now all that's left to do is write the README and sort out the github repo

**Total time spent: 0.2h**
