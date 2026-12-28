**Project Name - Complete DIY Laser Tag System**

**Brief Description:**
A complete DIY Laser Tag System with realtime scoreboard and different game modes 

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
All values in INR,,,,,,,,
Part,Type,Quantity,Unit price (INR),Line total (INR),Link,Vendor,Funding,Notes
ESP8266,Part,2,250,500,,,Already own,
2N2222 transistor,Part,4,3,12,,,Already own,
220ohm resistor,Part,2,1,2,,,Already own,
1k ohm resistor,Part,4,1,4,,,Already own,
HW 493 Laser Module,Part,2,40,80,,,Already own,
5mm IR LED 940nm,Part,2,7,14,,,Already own,
Momentary Microswitch,Part,2,15,30,,,Already own,
,,,,,,,,
(1) TSOP 1838 Module,Part,2,27,54,https://quartzcomponents.com/products/infrared-ir-sensor-receiver-module-for-arduino?variant=45110242377962,Quartz Components,Grant,
(2) 5mm pitch 2 pin screw terminal block,Part,5,5,25,https://quartzcomponents.com/collections/all/products/2-pin-pcb-mount-terminal-block-screw-type,Quartz Components,Grant,
(3) 5mm pitch 3 pin screw terminal blocks,Part,1,7,7,https://quartzcomponents.com/products/3-pin-pcb-mount-terminal-block-screw-type?variant=37780615856312,Quartz Components,Grant,
All electronic parts/components (3) shipping cost,Shipping,1,50,50,,Quartz Components,Grant,
All electronic parts/components (3) tax cost,Tax or fee,1,24.48,24.48,,,Grant,
,,,,,,,,
PCB cost (min. order - 5),PCB,5,74.4,372,,JLCPCB,Grant,Shipping is an additional 1070 rupees
PCB shipping,Shipping,1,1067.9,1067.9,,JLCPCB,Grant,
,,,,,,,,
3D printing cost,3D printed,2,2352,4704,,x3dstudios.com,Grant,
3D printing shipping,Shipping,0,0,0,,,,Shipping is Free
3D printing custom colour fee,Tax or fee,2,800,1600,,x3dstudios.com,Grant,
3D printing support removal fee,Tax or fee,2,120,240,,x3dstudios.com,Grant,
3D printing christmas discount,Tax or fee,1,-235,-235,,,Grant,
,,,,,,,,
Double D ring belt,Part,2,124.5,249,https://www.amazon.in/ZORO-Cotton-buckle-Leather-light/dp/B0BC812VFW/ref=sr_1_1_sspa?crid=2OC5AFI6M26XS&dib=eyJ2IjoiMSJ9.wrpuIJ0HC0IizqfUef7QrugmHe2ChlI0emQJX3aQhVS5vqG5xQHKJWDMlHvmtNbxsgi7TWQHXnggespw5nC7qih_jhNUtfBLrxuoy42TIJo_m-mtAk_oFc1tFXiTp4hmScNcSu28cTU_Q0eAGViCwRcG9W4QeU_gIehgL3Aqqqua3xqKpE8RDzIbSGgIdzftnvuPAQhLqjD_i7FHzu38UhQQzKBFf0wCKQKDjo03GDQxnpjjrRGxYGaZhLjDBSYsnkpF4q4fMyz_x9X1nsli21Q6FgVdDWn5bzhYoW7bbtk.4rpR-NkuCYLcOrOBX3YaoksXZ2gwuc4slbc29RXV5Vs&dib_tag=se&keywords=double%2Bd%2Bring%2Bbelt&qid=1798378531&sprefix=double%2Bd%2Bring%2Bbe%2Caps%2C355&sr=8-1-spons&aref=hPg9DB6Z7e&sp_csd=d2lkZ2V0TmFtZT1zcF9hdGY&th=1,Amazon.in - ZORO,Grant,
Double D ring belt shipping,Shipping,1,40,40,,Amazon.in - ZORO,Grant,
Double D ring belt marketplace fee,Tax or fee,1,5,5,,Amazon.in - ZORO,Grant,
,,,,,,,,
Total electronic parts,Part,0,160.48,0,,,Grant,
Total PCB,PCB,0,1439.9,0,,,Grant,
Total 3D printing ,3D printed,0,6309,0,,,Grant,
Total Double D ring belts,Part,0,294,0,,,Grant,
Total Already Own,Part,0,642,0,,,Already own,
GRAND TOTAL,Part,0,8203.38,0,,,Grant,
,,,,,,,,
,,,,,,,,
,,,,,,,,

