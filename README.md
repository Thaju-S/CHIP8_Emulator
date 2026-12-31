# CHIP-8 Emulator

This is the repository for a CHIP-8 emulator I am making in C++. It is a WIP project with only the core computation parts finished, so some CHIP-8 ROMs will not work properly with the current version of the project.

### Installation

1. Download the `chip8.cpp` file from this repository
2. Open the source code with a text editor of your choice
3. Find the part of the code with a file path and replace it with the path to your own CHIP-8 ROM
4. Compile it with `g++ -o chip8.exe chip8.cpp`
5. Run the emulator with ./chip8.exe

### Todo:

- Update timers to have better customizability and added functionality
- Upgrade display system to use SDL instead of terminal
- Add audio
- Add the ability to enter inputs
- Add an easier way to input ROMs
- Refactor code to be better organized amongst multiple files
