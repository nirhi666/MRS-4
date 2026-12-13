# MRS-4 – Modular Reaction System

**Alvajarvi Engineering 2026**

## Project overview

MRS-4 is an Arduino-based reaction game combining embedded software, desktop software, custom electronic hardware and 3D-printed mechanical components.

The project was initiated as part of the Information Technology Application Project (IN00FA70) at Oulu University of Applied Sciences (Oamk).

The system is designed for standalone operation with an optional PC-based scoreboard.

## Current versions

| Component | Version | Status |
|---|---|---|
| Hardware | Rev. B | Functional prototype |
| Arduino firmware | V0.3 | Compilation and hardware tested |
| PC Scoreboard | V1.1 | Functionally tested |
| Enclosure | Rev. B | Manufacturing and assembly in progress |

## Technical specifications

- Microcontroller: Arduino UNO R3
- Firmware: C/C++
- Desktop application: Python / Tkinter
- Serial communication: USB, 9600 baud
- Display: TM1637 four-digit seven-segment module
- Input: Four game buttons and one start button
- Output: Four independently controlled LEDs
- Power distribution: Custom soldered distribution board
- Mechanical design: OpenSCAD
- Manufacturing: Prusa MK4 3D printer
- Enclosure dimensions: 240 × 180 × 90 mm
- Version control: Git / GitHub
- Development environment: VS Code and Arduino IDE

## Hardware configuration

| Component | Arduino pin |
|---|---|
| Red button | D2 |
| Yellow button | D3 |
| Green button | D4 |
| Blue button | D5 |
| Start button | D6 |
| TM1637 CLK | D10 |
| TM1637 DIO | D11 |
| Red LED | A2 |
| Yellow LED | A3 |
| Green LED | A4 |
| Blue LED | A5 |

## Current functionality

### Embedded system

- Random reaction sequence generation
- Physical push-button operation
- Real-time score counting
- Incorrect input detection
- Progressive game speed
- Timer-based game operation
- Modular LED control
- Four-digit hardware score display
- Standalone game operation
- Serial communication and diagnostic output

### PC Scoreboard V1.1

- Real-time Arduino score monitoring
- Player name registration
- Persistent TOP 10 leaderboard
- Session high score
- Fullscreen presentation mode
- Local JSON-based result storage
- Simulation mode

## Firmware structure

- `MRS4_RevB_Game_V0_3.ino` – Main program and game logic
- `leds.cpp` – LED control implementation
- `leds.h` – LED module interface

Earlier firmware versions and individual component tests are retained for development history.

## Testing and verification

### Arduino UNO compilation

Verified on 13 December 2026.

| Resource | Usage | Capacity |
|---|---:|---:|
| Program memory | 4,704 bytes (14%) | 32,256 bytes |
| Dynamic memory | 562 bytes (27%) | 2,048 bytes |
| Remaining dynamic memory | 1,486 bytes | |

### Hardware testing

- Physical button operation verified
- LED operation verified
- TM1637 display operation verified
- Soldered power distribution tested
- Successful gameplay test: 45 points

### Desktop software testing

- USB serial communication verified
- Score monitoring verified
- Leaderboard persistence verified
- Application restart and result recovery tested

## Development roadmap

- [x] Initial firmware prototype
- [x] Python control panel
- [x] Serial communication testing
- [x] LED testing
- [x] Digital input testing
- [x] Physical push buttons
- [x] Seven-segment score display
- [x] Progressive game speed
- [x] Modular LED implementation
- [x] Soldered power distribution
- [x] Standalone game operation
- [x] PC Scoreboard V1.1
- [x] Persistent TOP 10 leaderboard
- [x] Initial hardware integration testing
- [ ] Complete firmware modularisation
- [ ] Hardware audio feedback
- [ ] Complete 3D-printed enclosure assembly
- [ ] Final cable management
- [ ] Extended reliability testing
- [ ] Final technical documentation
- [ ] Final system testing

## Known limitations

- The firmware is still under development.
- The current display implementation uses a TM1637 module and library instead of the original shift-register-based design.
- Full compliance with the original course specifications has not yet been verified.
- Experimental desktop audio and speech features are not included in the current scoreboard release.

## Project status

**Functional prototype – Rev. B**

The embedded system and PC scoreboard have reached a functional prototype stage.

Development continues through mechanical assembly, software refinement, documentation and system verification.

## Developer

Marko Korpikoski

Alvajarvi Engineering

Information and Communication Technology  
Oulu University of Applied Sciences

Project initiated in November 2026.

Last updated: 13 December 2026.
