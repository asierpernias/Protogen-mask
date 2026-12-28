# Protogen Mask with Glove-Controlled Eyes
[![License: MITNC-1.1](https://img.shields.io/badge/License-MITNC--1.1-red.svg)](https://github.com/the-shop/mitnc/blob/v1.1/LICENSE)
## Table of contents
1. [The idea](#1-the-idea)
2. [Glove](#2-glove)
3. [Mask](#3-mask)
4. [Todo](#4-to-do)
5. [License](#5-license)

## 1. The idea
The plan is to build a fully 3d printed protogen mask with two led matrix for the eyes. The eyes animations will be controlled through a glove where one finger has a gnd and the rest different connections that will be controlled through a esp32 and, through wifi, it connects to the controller of the eyes. 

## 2. Glove
### 2.1 Description
A glove with conductive contacts on the fingerprints. When you touch any finger with your thumb the glove detects it and the how long the touch was (short/long/double). Then it sends it by radio to another Esp32.

### 2.2 How it works
- The thumbs are wired to the GND and each finger to a a GPIO with `INPUT_PULLUP`. When they both touch, the MCU reads `LOW`.
- It sends a packet over ESP-NOW using broadcast.

#### 2.2.1 Types of touches
| Type | Value | Rule |
| --- | --- | --- |
| Short | 1 | Under 500ms, **sent 300ms later due to comprovations** |
| Long | 2 | More than 500ms, it is sent on release |
| Double | 3 | Two short touches between 300ms |

#### The packet sent
| Field | Value |
| --- | --- |
| `finger` | 1 to 8 |
| `type` | 1 to 3 (values of the touch) |
### 2.3 Pins
| Finger | GPIO |
| --- | --- |
| 1 | 32 |
| 2 | 25 |
| 3 | 26 |
| 4 | 27 |
| 5 | 18 |
| 6 | 19 |
| 7 | 21 |
| 8 | 22 |

**Both thumbs are directly conected to GND**
Fingers 1-4 are one hand and 5-8 the other. Each one has its own connector (J1/J2)

### 2.4 BOM and fabrication costs
**The prices were gotten from JLCPCB**

| Ref | Value | Part (LCSC part number) |
|---|---|---|
| C1, C2 | 4.7 µF | C19666 |
| C3, C6 | 1 µF | C15849 |
| C4 | 100 nF | C14663 |
| C5 | 10 µF | C19702 |
| D1 | Schottky | C8598 (B5819W SL) |
| D2 | White LED | C2290 |
| R1-R8 | 220 Ω | C25091 |
| R9 | 4.7 kΩ | C25900 |
| R10 | 1 kΩ | C11702 |
| R11, R12 | 100 kΩ | C25741 |
| SW1 | Slide switch | C221841 (PCM12SMTR) |
| U2 | MCP73831 | C424093 |
| U3 | AP2112K-3.3 | C23380830 |

| Item | Cost |
| --- | --- |
| Pcb | $6.96 |
| Assembly | ~$75 |
| Shipping | ~$22.5 |
| Rest of parts (glove/battery/conductive pads) | I havent checked this parts yet |
| **Total:** | ~$110 |

### 2.5 Important files

```
 /KICAD/glove_1/                 Kicad project (schematic and PCB files).
 /code/gloves/Receptor.ino       Firmware to be used AS AN EXAMPLE for the receptor.
 /code/gloves/Emissor.ino        Firmware for the gloves PCB.
 /CAD/Pcb_glove_case/            3d printable case for the PCB.
 /Production/Gloves/production/  Production files for the PCB.
```
### 2.6 Screenshots
<img width="713" height="537" alt="Captura de pantalla 2026-12-27 233019" src="https://github.com/user-attachments/assets/7a17c0fd-8022-43fb-b664-08323b141b86" />
<img width="681" height="526" alt="Captura de pantalla 2026-12-27 233006" src="https://github.com/user-attachments/assets/dccd51bd-21e6-4a22-b4bf-3679967e0dd0" />
<img width="538" height="452" alt="image" src="https://github.com/user-attachments/assets/9b7d77a5-5883-4114-bea4-9d10296cff28" />
<img width="590" height="626" alt="image" src="https://github.com/user-attachments/assets/381517e5-9b68-4aed-8a11-e74cee8c1862" />

## 3. Mask

## 4. To do
- [x] Glove schematic and PCB.
- [x] Emissor / Receptor firmware.
- [Ongoing] 3d printed pcb enclosure and decorative claws. (needs to be adapted due to the fact that the pcb measures changed)
- [] Eye matrixs and designing its expressions with my own art.
- [] Mask electronics and its pcb.
- [] 3d printed protogen mask.

## 5. License
This project is under the MITNC + License. Read [LICENSE.md](LICENSE.md) for more information.
