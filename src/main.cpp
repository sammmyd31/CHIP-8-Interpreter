#include <iostream>
#include <string>
#include "chip8.hpp"
#include "display.hpp"
#include "config.hpp"
#include <thread>
#include <chrono>

int main(int argc, char **argv){
  Chip8 chip8;
  DisplaySDL display;

  // setup rendering and input handling
  display.setupDisplay();

  // initialize and load rom
  chip8.initialize();
  if (!chip8.loadGame("tests/5-quirks.ch8")) {
    printf("Rom could not be loaded: %s\n", "rom");
    exit(1);
  }

  while (true) {
    auto frameStart = std::chrono::high_resolution_clock::now();

    // event handling
    display.handleEvents(chip8.keys);

    chip8.updateTimers();

    for (int i = 0; i < INSTRUCTION_PER_FRAME; ++i) {
      chip8.emulateCycle();
    }

    // update screen
    if (chip8.drawFlag) {
      display.draw(chip8.gfx);
      chip8.drawFlag = false;
    }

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
