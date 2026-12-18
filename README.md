# MRS-4 Rev. B – Modular Reaction System

**Engineered for Reaction**

**Alvajarvi Engineering / R&D 2026**

<p align="center">
  <img src="images/final/20261214_195107.jpg" width="650" alt="MRS-4 Rev. B">
</p>

## Project overview

MRS-4 is an Arduino-based reaction game combining embedded
software, desktop software, custom electronic hardware,
mechanical engineering and additive manufacturing.

The project was initiated as part of the Information
Technology Application Project (IN00FA70) at Oulu
University of Applied Sciences (OAMK).

The system is designed for standalone operation without
requiring a computer. An optional PC-based scoreboard
was developed during the project.

## Current versions

| Component | Version | Status |
|---|---|---|
| Hardware | Rev. B | Assembled |
| Arduino firmware | V1.0 | Compilation verified |
| PC Scoreboard | V1.2 | Functionally tested with firmware V1.0 |
| Enclosure | Rev. B | Completed |
| Standalone system | Rev. B | Functionally demonstrated |

## Technical specifications

- Microcontroller: Arduino UNO R3 / ATmega328P
- Firmware: C/C++
- Desktop application: Python / Tkinter
- Serial communication: USB, 9600 baud
- Display: TM1637 four-digit seven-segment module
- Input: Four game buttons and one start button
- Output: Four independently controlled LEDs
- Power distribution: Custom soldered distribution board
- Wiring: Colour-coded wiring and detachable connectors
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

All five buttons use internal pull-up resistors.

## Operating modes

### MODE 1 – Reaction Game

- Random LED sequence generation
- Physical push-button operation
- Real-time score counting
- Incorrect input detection
- Progressive game speed
- Maximum score of 100 points
- Automatic game termination
- Standalone operation

The game speed increases after every ten generated
sequence elements. The game ends after an incorrect
input, maximum score or completion of the sequence
followed by a one-second timeout.

### MODE 2 – Binary Counter

Additional demonstration functionality.

- Four-bit binary representation using four LEDs
- Binary values from 0 to 15
- Two consecutive demonstration cycles
- Serial diagnostic output
- Automatic return to MODE 1

### MODE 3 – Accelerating LED Sequence

Additional demonstration functionality.

- Sequential LED operation
- Five demonstration rounds
- Progressive acceleration
- Serial diagnostic output
- Automatic return to MODE 1

## Embedded software architecture

Firmware V1.0 uses a modular architecture separating
game logic, display control, LED control and button
handling.

### Technical implementation

- Timer1 CTC mode
- Timer1 compare match interrupt
- PCINT2 pin change interrupts
- Interrupt-driven button handling
- 30 ms software debounce
- Progressive timer interval reduction
- 100-element random sequence buffer
- 100-element user input buffer
- Modular peripheral control
- Serial diagnostic interface

## Firmware structure

Current release directory: `MRS4RevB_Game_V1_0/`

| File | Purpose |
|---|---|
| MRS4RevB_Game_V1_0.ino | Main program and game logic |
| SpedenSpelit.h | Game function declarations |
| buttons.cpp | Interrupt-driven button handling |
| buttons.h | Button module interface |
| display.cpp | TM1637 display implementation |
| display.h | Display module interface |
| leds.cpp | LED control and demonstration modes |
| leds.h | LED module interface |

Earlier firmware versions and individual component
tests are retained for development history.

## Hardware development

The electronic system was developed through several
prototype and integration stages.

- Breadboard prototyping
- Electrical measurements
- Individual component testing
- Soldered power distribution board
- Colour-coded wiring
- Detachable button connectors
- Final enclosure integration

## Mechanical design and manufacturing

The enclosure was designed specifically for MRS-4
using parametric OpenSCAD modelling.

- Modular six-piece enclosure
- Integrated display opening
- Four primary game button positions
- Integrated ventilation
- Separate front and rear panels
- Removable enclosure components
- Additive manufacturing using Prusa MK4

OpenSCAD source files, STL manufacturing models and
PrusaSlicer project files are available in the
`mechanical/` directory.

## PC Scoreboard V1.2

Optional desktop software developed during the
project. V1.2 retains the original industrial-style display and is
compatible with the published V1.0 firmware.

![MRS-4 PC Scoreboard V1.2 running in simulation mode](images/software/mrs4_desktop_scoreboard.webp)

*Windows desktop scoreboard in simulation mode (45 simulated points).*

- Arduino score monitoring
- Player name registration
- Persistent TOP 10 leaderboard
- Session high score
- Fullscreen presentation mode
- Local JSON-based result storage
- Simulation mode

The scoreboard is not required for standalone
operation.

Additional V1.2 features:

- Firmware-aware score completion, including timeout and maximum score
- Mode indication and sequence-based speed level
- Windows launch and EXE build scripts with desktop shortcut creation
- Nine automated protocol and result persistence tests

[Open PC Scoreboard V1.2 source and installation instructions](software/Scoreboard_V1_2/)

Earlier V1.1 source remains available in `software/` for development history.
The V1.2 Windows executable is built locally using `TEE_EXE.bat`; build outside
synchronised folders to avoid file-lock conflicts.

## Build and installation

Requirements:

- Arduino IDE
- Arduino AVR Boards package
- Arduino UNO board selection
- TM1637Display library

Open `MRS4RevB_Game_V1_0.ino` from the V1.0 directory.

Select Arduino UNO as the target board, compile the
firmware and upload it using the appropriate serial
port.

Serial diagnostics operate at 9600 baud.

## Testing and verification

### Firmware V1.0 compilation

Compilation verified on 15 December 2026.

**BUILD PASSED**

| Resource | Used | Capacity | Usage |
|---|---:|---:|---:|
| Flash memory | 5,800 B | 32,256 B | 18.0% |
| Global SRAM | 626 B | 2,048 B | 30.6% |

Remaining SRAM available for local variables:
1,422 bytes.

Remaining flash memory:
26,456 bytes.

### Hardware and functional testing

Testing performed during prototype development:

- Physical button operation verified
- LED operation verified
- TM1637 display operation verified
- Soldered power distribution tested
- Progressive game speed tested
- Incorrect input detection tested
- Standalone operation demonstrated
- Additional operating modes demonstrated
- Successful earlier gameplay test: 45 points

Firmware V1.0 was prepared from the V0.9 source
without functional code changes.

### Desktop software testing

Previously verified during development:

- USB serial communication
- Score monitoring
- Leaderboard persistence
- Application restart and result recovery

### PC Scoreboard V1.2 verification (18 December 2026)

- Windows GUI and simulation verified
- Multiple physical Arduino UNO / firmware V1.0 game tests verified by the developer
- MODE 1 score updates verified
- MODE 2 and MODE 3 demonstration output does not enter the game score stream
- Nine automated protocol and persistence tests passed

No firmware changes were required. Extended reliability testing remains outside
this verification.

## Demonstration video

**MRS-4 Rev. B – Engineered for Reaction**

[Watch the functional demonstration on Panopto](https://oulu.cloud.panopto.eu/Panopto/Pages/Viewer.aspx?id=fff74325-b550-4874-af10-b52100ce88b1)

The video presents standalone operation and the
available operating modes.

**MRS-4 Rev. B – PC Scoreboard V1.2 | Live Hardware Test**

[Watch the PC Scoreboard V1.2 hardware test on Panopto](https://oulu.cloud.panopto.eu/Panopto/Pages/Viewer.aspx?id=18075afc-00e5-456b-b6f9-b52400a97ff9)

The demonstration shows the physical Arduino-based system connected to the
Windows scoreboard during functional testing.

## Development milestones

- [x] Initial firmware prototype
- [x] Python control panel
- [x] Serial communication
- [x] LED and button testing
- [x] Seven-segment score display
- [x] Progressive game speed
- [x] Timer1 implementation
- [x] Pin change interrupts
- [x] Modular firmware architecture
- [x] Soldered power distribution
- [x] Standalone operation
- [x] Additional operating modes
- [x] PC Scoreboard V1.1
- [x] PC Scoreboard V1.2 integration and functional testing
- [x] Windows executable build support
- [x] Persistent TOP 10 leaderboard
- [x] Parametric CAD design
- [x] 3D printing
- [x] Mechanical assembly
- [x] Functional demonstration video
- [x] Firmware V1.0 compilation
- [x] Firmware V1.0 source publication

## Known limitations and future development

- Hardware audio feedback is not implemented.
- Extended reliability testing has not been completed.
- The display uses a TM1637 module instead of the
  original shift-register-based implementation.
- Full compliance with all original course
  specifications has not been independently verified.
- Experimental desktop audio and speech features
  are not included in the current scoreboard release.

## Project status

**MRS-4 Rev. B – Functional prototype completed**

**Firmware V1.0 – Source published**

**PC Scoreboard V1.2 – Functionally verified**

The project demonstrates the integration of embedded
software, electronics, mechanical design, additive
manufacturing and desktop application development
into a functional standalone system.

## Development gallery

### Electronics
<img src="images/electronics/image-1797172803643.jpg" width="320">

[View all electronics images](images/electronics/)

### CAD design
<img src="images/cad/image-1796752675729.jpg" width="320">

[View all CAD images](images/cad/)

### Manufacturing
<img src="images/manufacturing/image-1796905670454.jpg" width="320">

[View all manufacturing images](images/manufacturing/)

### Assembly
<img src="images/assembly/image-1797253890189.jpg" width="320">

[View all assembly images](images/assembly/)

### Completed system

[View all final product images](images/final/)

## Developer

**Marko Korpikoski**

Alvajarvi Engineering / R&D

Information and Communication Technology
Oulu University of Applied Sciences

Designed, developed, assembled and tested
in Alvajarvi, Finland.

Project initiated: November 2026

Last updated: 18 December 2026.
## Software flowcharts

- [Software flowchart – English](MRS4_FLOWCHART.png)
- [Ohjelmiston vuokaavio – Suomi](MRS4_VUOKAAVIO_FI.png)
- [Mermaid source](FLOWCHART.md)
