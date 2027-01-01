# AQI METER 
A 3d Printed , very precise , air quality meter . This model uses a **Sensiron Sen55 environmental sensor** that measures  Particulate Matter , VOC , CO2 , Temperature and Humidity with a **2.42 Inch Oled Display** to show the measurements and a custom PCB with a XIAO Esp32C3 .

Check the interactive 3D Model at : https://cad.onshape.com/documents/9501f884e970208224d64a62/w/da05509ec7f360cd730f5679/e/45ccb48aa1929a813f80b485?renderMode=0&uiState=6b2165c570f0247f6b203f77

<img width="856" height="693" alt="image" src="https://github.com/user-attachments/assets/90b734dd-e2df-4efb-a029-76ef620f49b2" />

## Key Specifications 
- **Sensor** : Sensirion SEN55-SDN-T Environmental Sensor
- **Display** : Waveshare 2.42inch OLED Display
- **PCB** : A custom PCB built on Kicad
- **Microcontroller** : Seeed Studio XIAO ESP32C3
- **Body** : 7 piece split custom enclosure ( 3 chambers )

## WIRING DIAGRAM

<img width="1024" height="1024" alt="image" src="https://github.com/user-attachments/assets/26d50b1a-d863-4407-aa49-0a4903fe89f9" />


## Repository Structure
- 3D Models(PCB,Components)
 - Display 3d model
 - PCB.step
 - Sensor 3d Model
- CAD Models
  - Individual Files
  - Complete Model.step
- PCB Files
  - Gerbers
  - aqim.kicad_pro
  - aqim.kicad_pcb
  - aqim.kicad_sch
    

 <img width="1025" height="827" alt="image" src="https://github.com/user-attachments/assets/03b6babf-8373-4449-9b65-a7b1a2108ff7" />


## Materials 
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


  <img width="979" height="716" alt="image" src="https://github.com/user-attachments/assets/ca2d52e2-ecc0-4a77-967e-59f241d49cd5" />


# Bill of Materials
| S.No. | Component Name | Qty | Unit Price(INR) | Total Price(INR) | Source/Link | Notes |
| :---: | :--- | :---: | :---: | :---: | :--- | :--- |
| 1 | Sensiron Sen55 Sensor | 1 | ₹ 4,792.00 | ₹ 4,792.00 | [robu.in](https://robu.in/product/sensirion-sen55-sdn-t-environmental-sensor-pm2-5-co2-voc-temp-rh/) | Air Quality Sensor |
| 2 | SEN55 6-Pin JST-GH Cable | 1 | ₹ 32.00 | ₹ 32.00 | [robu.in](https://robu.in/product/a1254-06y-1-25mm-6-pin-female-gh-housing-connector-with-300mm-wire30-awg/) | Connection for Sensor to PCB |
| 3 | Waveshare 2.42inch OLED Display | 1 | ₹ 1599.00 | ₹ 1599.00 | [robu.in](https://robu.in/product/waveshare-2-42inch-oled-display-modulec-128x64-resolution-spi-i2c-communication/) | Oled Display for displaying values |
| 4 | Seeed Studio XIAO ESP32C3 | 1 | ₹ 879.00 | ₹ 879.00 | [robu.in](https://robu.in/product/seeed-studio-xiao-esp32c3-tiny-mcu-board-with-wi-fi-and-ble-battery-charge-supported-power-efficiency-and-rich-interface/) | MicroController |
| 5 | Custom PCB | 5 | 2$ / ₹ 180 | ₹ 180 + shipping (aprrx. 10$) | [jlcpcb.com](https://jlcpcb.com/) | Place where each electronics are attached |
| 6 | 3D Printed Parts | 7 | ₹ 120.7 | ₹ 845 | [robu.in](https://robu.in/product/3d-printing-service1/) | Unit Price is average price per unit |
| 7 | M3X8mm Screw Pack | 1 | ₹450 | ₹450 | [amazon.in](https://www.amazon.in/gp/product/B0FR2GL61W?smid=A3QJ5W17I5NVD&psc=1) | Could not find a single pack so decided to get a multi pack |
| 8 | Heat Shrink Tubing Pack | 1 | ₹164 | ₹164 | [amazon.in](https://www.amazon.in/Rpi-shop-Polyolefin-Insulated-Multicolour/dp/B08S3TP2Q6?source=ps-sl-shoppingads-lpcontext&psc=1&smid=AJ6SIZC8YQDZX) | optional but recommend to avoid short circuits |
| 9 | AWG Silicon Wires | 1 | ₹ 68.00 | ₹ 68.00 | [robu.in](https://robu.in/product/26awg-multicore-insulated-cable4-cores-silicone/) | If not in stock buy individual colors |
| 10 | USB C Cable | 1 | ₹ 104.00 | ₹ 104.00 | [robu.in](https://robu.in/product/Black%205A%201.5m%20Type%20A%20to%20Type%20C%20USB%20Fast%20Charging%20Data%20Cable/) | For flashing firmware and giving power |
| 11 | PETG Filament | 1 | 0 | 0 | Vendor | Ask your vendor for a free petg 1 metre sample |
| 12 | TP-Link UH700 USB 3.0 7-Port Hub | 1 | ₹ 2,299.00 | ₹ 2,299.00 | [amazon.in](https://www.amazon.in/dp/B00OTK16FK) | Powered USB hub for powering and flashing |
| 13 | 4.7k Ohm 0.25W Metal Film Resistor | 10 | ₹ 0.38 | ₹ 3.80 | [robu.in](https://robu.in/product/4-7k-ohm-0-25w-metal-film-resistor-pack-of-100/) | To make sure the Sensor works properly | 
| | **TOTAL** | | | ₹ 12235.80 | | Estimated Total Build Cost ( ~132.78$ at ~92.14 INR/USD ) |
| | **Less 100$** | | | **-9214.20** | | Deduction $100  ( ~₹9214.20 at ~92.14 INR/USD ) from Total ( Forge Grant ) |
| | **REMAINING COST** | | | **₹3021.80** | | Paid using Forge's direct project grant (~32.83 USD) |



<img width="1098" height="786" alt="image" src="https://github.com/user-attachments/assets/57167dc2-98fa-4957-b440-5852a7474a18" />


# ASSEMBLY
- Full build instructions on https://github.com/Momentum122/AQI-METER/blob/main/Documents/Assembly-guide.md

# ACKNOWLEDGEMENTS 
- Built for Forge Hackclub.
- Funded and built by the support of Forge Hackclub .

Questions , Issues and complaints are accepted . If you have any contact me on my email. 
EmaiL :- mandeepswami2010@gmail.com
