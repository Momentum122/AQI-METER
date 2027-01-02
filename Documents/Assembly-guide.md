# Assembly Guide
This guide covers everything from connecting everything , soldering , completing enclosure to flashing firmware.

## Tools & Materials needed 
# Hardware 
- 1x Sensiron Sen55 Sensor
- 1x Sen55 6 Pin JST-GH Cable
- 1x Waveshare 2.42inch OLED Display
- 1x Seeed Studio XIAO ESP32C3
- 1x Custom PCB
- 7x 3D Printed Parts
- 1x M3X8mm Screw Pack
- 1x Heat Shrink Tubing Pack
- 1x 26 AWG Silicone Wire
- 1x USB C Cable
- 1x 1 Metre PETG Filament (For Plastic Soldering)
- 2x 4.7k Ohm 0.25W Metal Film Resistor

# Software 
- Arduino IDE

## Step By Step Assembly

### Soldering Parts to the PCB.
1. Use a PCB Holder / Clamp for stable soldering ( Optional )
2. Heat the iron to 320°C – 350°C for leaded solder, or 350°C – 370°C if you are using lead-free solder. ( Can Vary )
3. Place the ESP32 with the USB-C port protuding outwards in the 7 pin male header strips and solder them .
4. If your PCB has a 7-pin 2.54 mm footprint, solder a 7-pin female header onto the PCB so you can plug the OLED's Dupont wires straight in—or strip/tin those wires and solder them directly into the 7 through-holes (VCC, GND, DIN, CLK, CS, DC, RST).
5. Strip and tin the 6 loose ends of your 1.25 mm 6-pin JST-GH cable (5V, GND, SDA, SCL, SEL → GND, NC) and solder them directly into the corresponding through-holes on your PCB.
6. Solder the Resistor with their sides according to the wiring .
7. Thats It!

### Connecting wires.
1. Connect the wire of the display / sensor accordingly.

###  Enclosure Prep
1. Gently drive an M3 × 8 mm SS304 screw halfway into each 2.6 mm PETG pilot hole (and back it out) to clear printing stringing before installing hardware.
2. Seat the PCB on its internal supports and verify a USB-C plug passes cleanly through the rear cutout.
3. Plastic Soldering the Sensor chamber 
   - Set your soldering iron to 225°C – 235°C (using a dedicated tip) and fuse 4–6 points along the seams where the walls meet the base.
    
### Final Assembly 
1. Route the 7-pin display cable through the front slot into the main area, seat the Waveshare 2.42" OLED, and snug down its mounting screws without over-tightening against the glass.
2. Seat the Sensirion SEN55 inside its isolated sensor bay with the intake/exhaust ports aligned flush against the exterior vent grilles. Plug in the 6-pin JST-GH connector until it clicks and route the cable through the chamber notch.
3. Connect a USB-A to USB-C data cable for 30 seconds to confirm the OLED initializes and the SEN55 fan spins smoothly, then unplug. ( Do this after flashing the code)
4. Align the outer wall without pinching any wires and fasten with M3 × 8 mm screw, stopping as soon as each screw head sits flush.

### Flashing Code
1. Connect the esp32 to a PC / Laptop using a USB C to USB A Cable. ( A red led should light up on the Esp 32)
2. Open Arduino IDE and paste Code .
3. Make sure Board and Port are correctly selected.
4. Press Upload Button.
5. Display should be working and displaying information from sensor.
6. Remove the cable from the esp32

