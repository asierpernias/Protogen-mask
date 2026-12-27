# Protogen Mask with Glove-Controlled Eyes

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
A glove with conductive contacts on the fingerprints. When you touch any finger with your thumb the glove detects it and the length of the touch. Then it sends it by radio to another esp32.

### 2.2 How it works
- The thumbs has the GND and each finger a GPIO with `INPUT_PULLUP`. When they both touch the mcu reads `LOW`.
- It sends a packet over ESP-NOW using broadcast.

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

### 2.4 BOM and fabrication costs

### 2.5 Important files

### 2.6 Screenshots

## 3. License
This project is under the MITNC + License. Read [LICENSE.md](LICENSE.md) for more information.