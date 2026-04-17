#include <iostream>
#include <string>
#include "chip8.hpp"
#include "display.hpp"
#include "config.hpp"
#include <thread>
#include <chrono>

int main(int argc, char **argv){

  // initialize emulator
  Chip8 chip8 = Chip8();

  // setup rendering
  DisplaySDL display = DisplaySDL();

  // load rom
  if (!chip8.loadGame("tests/5-quirks.ch8")) {
    printf("Rom could not be loaded: %s\n", "rom");
    exit(1);
  }

  while (true) {
    auto frameStart = std::chrono::high_resolution_clock::now();

    // event handling
    display.handleEvents(chip8.keys);

    // update timers once at 60hz
    chip8.updateTimers();

    // 8 instructions executed per second (~500hz)
    for (int i = 0; i < INSTRUCTION_PER_FRAME; ++i) {
      chip8.emulateCycle();
    }

    // update screen
    if (chip8.drawFlag) {
      display.draw(chip8.gfx);
      chip8.drawFlag = false;
    }

    // emulator is run at 60hz: delay timers update independently of CPU
    // delay timers are updated at 60hz
    // CPU runs at 500hz, approx 8 instructions per second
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

  SDL_Quit();

  return 0;
}
