#include <iostream>
#include <string>
#include "chip8.hpp"
#include "display.hpp"
#include "config.hpp"
#include <thread>
#include <chrono>

const char* test_roms[8] {
  "tests/1-chip8-logo.ch8",
  "tests/2-ibm-logo.ch8",
  "tests/3-corax+.ch8",
  "tests/4-flags.ch8",
  "tests/5-quirks.ch8",
  "tests/6-keypad.ch8",
  "tests/7-beep.ch8",
  "tests/test_opcode.ch8",
};

const char* roms[8] {
  "roms/flightrunner.ch8",
  "roms/glitchGhost.ch8",
  "roms/Pong [Paul Vervalin, 1990].ch8",
  "roms/RPS.ch8",
  "roms/snake.ch8",
  "roms/Space Invaders [David Winter].ch8",
  "roms/Tetris [Fran Dachille, 1991].ch8",
  "roms/Tic-Tac-Toe [David Winter].ch8",
};

int main(int argc, char **argv){

  // initialize emulator
  Chip8 chip8 = Chip8();

  // setup rendering
  DisplaySDL display = DisplaySDL();

  // load rom
  if (!chip8.loadGame(roms[std::stoi(argv[1]) - 1])) {
    printf("Rom could not be loaded: %s\n", "rom");
    exit(1);
  }

  try {
    while (true) {
      auto frameStart = std::chrono::high_resolution_clock::now();

      // set previous key press array before getting new input
      chip8.setPrevKeys();

      // event handling
      display.handleEvents(chip8.keys);

      // update timers once at 60hz
      chip8.updateTimers();

      // set number instructions executed per frame (~500-1000hz)
      for (int i = 0; i < INSTRUCTIONS_PER_FRAME; ++i) {
        chip8.emulateCycle();
      }

      // update screen
      if (chip8.drawFlag) {
        display.draw(chip8.gfx);
        chip8.drawFlag = false;
      }

      // emulator is run at 60hz: delay timers update independently of CPU
      // delay timers are updated at 60hz
      // CPU runs at 500-1000hz (no formal speed), approx 8-15 instructions per frame
      // wait until next frame
      // essentially, execute instructions in a burst at the start of the frame, wait until frame is over, repeat
      auto frameEnd = std::chrono::high_resolution_clock::now();
      double elapsed = std::chrono::duration<double, std::milli>(frameEnd - frameStart).count();
      if (elapsed < DT_TIME) {
        Uint32 delayMs = static_cast<Uint32>(DT_TIME - elapsed);
        if (delayMs > 0) {
          SDL_Delay(delayMs);
        }
      }
    }
  } catch (const std::exception& e) {
    std::cerr << "Error encountered: " << e.what() << std::endl;
  }

  SDL_Quit();

  return 0;
}
