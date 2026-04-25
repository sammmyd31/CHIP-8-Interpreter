# CHIP-8 Interpreter

A CHIP-8 emulator written in C++20 with SDL2 rendering and input handling.

This project emulates the CHIP-8 virtual machine, loads ROMs, executes opcodes,
and renders a scaled 64x32 display at a steady 60 Hz frame rate.

## Features

- CHIP-8 core with fetch/decode/execute cycle
- 4 KB memory model with fontset loaded into interpreter space
- 16 general-purpose registers plus flag behavior in VF
- Index register and subroutine stack support
- Delay and sound timer logic updated at 60 Hz
- SDL2 windowed renderer with 64x32 monochrome framebuffer
- Keyboard input mapped to the CHIP-8 hexadecimal keypad
- ROM selection menu at startup
- Configurable emulator speed via instructions-per-frame

## How It Works

### Runtime Loop

At a high level, each frame:

1. Polls SDL events and updates keypad state
2. Updates CHIP-8 timers once (60 Hz)
3. Executes multiple CPU instructions (burst per frame)
4. Draws the framebuffer if a draw flag is set
5. Delays until the next frame boundary

This keeps visual/timer timing stable while allowing CPU speed tuning via
`INSTRUCTIONS_PER_FRAME`.

### Core Components

- `Chip8` (`src/chip8.hpp`, `src/chip8.cpp`):
	- Memory, registers, stack, timers, opcode execution, ROM loading
- `DisplaySDL` (`src/display.hpp`, `src/display.cpp`):
	- SDL setup, input events, texture update, and rendering
- `main` (`src/main.cpp`):
	- ROM menu, emulator/display initialization, frame loop
- `config` (`src/config.hpp`):
	- Display dimensions, timing values, memory constants

## Prerequisites

On Linux (Ubuntu/Debian), install SDL2 development libraries:

```bash
sudo apt-get update
sudo apt-get install -y \
	libsdl2-dev \
	libsdl2-image-dev \
	libsdl2-mixer-dev \
	libsdl2-net-dev \
	libsdl2-ttf-dev
```

Or run the included setup helper once:

```bash
./SETUP_ONCE.sh
```

## Build

From the project root:

```bash
make exe
```

This builds the release executable at:

```bash
bin/main
```

Additional targets provided by the Makefile:

- `make exe_dbg` - debug build
- `make exe_cov` - coverage build
- `make exe_prf` - profiling build
- `make all` - docs + all binary variants + test targets
- `make clean` - remove generated build artifacts

## Run

Run the emulator with:

```bash
make run
```

or directly:

```bash
./bin/main
```

At launch, choose a ROM from the terminal menu by entering its number.

## Controls

CHIP-8 keypad is mapped to your keyboard as follows:

```
CHIP-8: 1 2 3 C      Keyboard: 1 2 3 4
        4 5 6 D                Q W E R
		7 8 9 E                A S D F
		A 0 B F                Z X C V
```

The emulator uses this keymap internally:

- `X 1 2 3`
- `Q W E A`
- `S D Z C`
- `4 R F V`

Close the SDL window to quit.

## Configuration

Adjust runtime behavior in `src/config.hpp`:

- `WIDTH`, `HEIGHT`, `SCALE` - display resolution and pixel scaling
- `DT_TIME` - frame timing in milliseconds (about 16.67 ms for 60 Hz)
- `INSTRUCTIONS_PER_FRAME` - CPU work per frame (speed tuning)

Suggested tuning:

- Increase `INSTRUCTIONS_PER_FRAME` if games run too slowly
- Decrease it if animation/input feels too fast

## ROMs

Bundled playable ROMs are under `roms/`.

To add your own ROM:

1. Place it in `roms/`
2. Add its path to the ROM list in `src/main.cpp`
3. Add a matching display name in `src/main.cpp`

## Testing and Validation ROMs

The `tests/` directory includes CHIP-8 test ROMs useful for behavioral
verification (opcode behavior, quirks, keypad, beep checks, etc.).

You can manually load these ROMs by adding them to the launch menu arrays in
`src/main.cpp`.
