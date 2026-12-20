
# Digital Stopwatch Using Raspberry Pi Pico 2 W

## Author
Wilson Huang
CET 2411 - Final Project

## Project Purpose
The purpose of this project is to develop a digital stopwatch using
a Raspberry Pi Pico 2 W and C++ programming. The stopwatch allows
users to start, stop, resume, and reset elapsed time.

## Features
- Start and resume using the green pushbutton.
- Stop and reset using the red pushbutton.
- Display elapsed time in minutes and seconds.
- Monitor elapsed time through USB serial communication.
- Object-oriented C++ programming.

## Hardware Components
- Raspberry Pi Pico 2 W
- Four-digit seven-segment display
- Green pushbutton
- Red pushbutton
- Breadboard
- Current-limiting resistors
- 220k ohms resistors
- Jumper wires
- USB data cable

## GPIO Assignments

| Component | GPIO |
|---|---|
| Segment A | GP0 |
| Segment B | GP1 |
| Segment C | GP2 |
| Segment D | GP3 |
| Segment E | GP4 |
| Segment F | GP5 |
| Segment G | GP6 |
| Decimal Point | GP7 |
| Digit 1 | GP8 |
| Digit 2 | GP9 |
| Digit 3 | GP10 |
| Digit 4 | GP11 |
| Colon (simulation only, if used) | GP12 |
| Green Button | GP14 |
| Red Button | GP15 |

## Software Design
The program uses three C++ classes:

- Stopwatch: Controls timing operations.
- Button: Detects and debounces button inputs.
- SevenSegmentDisplay: Displays elapsed time.

## Software Requirements
- Visual Studio Code
- Raspberry Pi Pico Extension
- Raspberry Pi Pico C/C++ SDK
- CMake
- Ninja
- Python 3
- Wokwi Simulator
- Serial Monitor Extension

## Build Instructions

Configure the project:

```powershell
cmake -S . -B build-pico2w -G Ninja -DPICO_BOARD=pico2_w
```

Compile the project:

```powershell
cmake --build build-pico2w
```

## Upload Instructions
1. Hold BOOTSEL while connecting the Pico 2 W to the computer.
2. Copy FinalProject.uf2 from the build-pico2w folder to the RP2350 drive.
3. Allow the Pico to restart.
4. Open the Serial Monitor and select the USB serial port.

## Operating Instructions
1. Press the green button to start the stopwatch.
2. Press the red button to stop the stopwatch.
3. Press the green button to resume.
4. Press the red button twice while running to stop and reset.

## Testing

| Test | Expected Result | Actual Result |
|---|---|---|
| Start | Time begins counting | Pending |
| Stop | Time stops counting | Pending |
| Reset | Time returns to zero | Pending |
| Accuracy | Time matches reference stopwatch | Pending |

## Circuit Diagram
![Circuit Diagram](circuit.png)

## Physical Prototype
![Physical Prototype](prototype.jpg)

## Future Improvements
- Add lap-time functionality.
- Improve the display wiring.
- Add Bluetooth communication.

## References
- https://github.com/raspberrypi/pico-sdk
- https://www.raspberrypi.com/documentation/microcontrollers/
- https://wokwi.com/
