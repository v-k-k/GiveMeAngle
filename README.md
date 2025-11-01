# GiveMeAngle

![Build Status](https://img.shields.io/badge/build-manual-yellow) ![Platform](https://img.shields.io/badge/platform-Windows-blue) ![License](https://img.shields.io/badge/license-MIT-lightgrey)

Simple Windows console utility that tracks the angle between a user-defined start point and the current mouse cursor anywhere on the screen and prints the angle in degrees.

## Features
- Global mouse tracking using a low-level hook (WH_MOUSE_LL) so tracking works across all windows  
- Real-time angle calculation where 0° = up and angle increases clockwise  
- Minimal console UI: left-click to start, release to finish; press `q` to quit  
- Small, native C++ binary with no extra runtime dependencies

## Build
- Visual Studio (recommended)
  - Open the solution, set Configuration (Debug/Release) and Platform (x64/x86)
  - Ensure Linker → System → Subsystem = Console or add this to a source file:
    ```cpp
    #pragma comment(linker, "/SUBSYSTEM:CONSOLE")
    ```
  - Build the solution
- MinGW / g++
  - g++ global_angle_console.cpp -o GiveMeAngle.exe

## Run
- Launch the compiled executable from a console window
- The program installs a global mouse hook and prints angle updates in the console

## Usage
1. Left-click anywhere on the screen to set the start point and hold the button to begin tracking  
2. Move the mouse — the console shows the current angle in degrees in real time  
3. Release the left mouse button to display the final angle  
4. Press `q` in the console to quit the program

## Examples
- Start tracking from a point and rotate the mouse clockwise: output shows angle increasing from 0° (up) to 90° (right), 180° (down), 270° (left)  
- Use across multiple applications — click inside a browser, move over another app, release to capture final angle

## Troubleshooting
- Hook failed to install: run from an elevated command prompt or check antivirus / endpoint protection settings  
- Excessive console flicker: throttle updates (e.g., update ≤30 FPS) or buffer output  
- "unresolved external symbol WinMain" error: switch project Subsystem to Console or use mainCRTStartup entry (see Build)

## Contributing
- Fork the repo, create a feature branch, open a PR with a clear description and tests if applicable  
- Keep changes minimal and document any API/behavior changes

## Tags
- give-me-angle; global-mouse-hook; WH_MOUSE_LL; console-utility; windows; cpp; native; diagnostics

## License
MIT — see LICENSE file for details

## Contact
Open an issue or PR on the repository for bugs, feature requests, or questions.
