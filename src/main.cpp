// code derived from Will Usher's SDL 2.0 Tutorial
// https://www.willusher.io/pages/sdl2/

#include <iostream>
#include <string>
#include "chip8.hpp"
#include "display.hpp"
#include <thread>

int main(int argc, char **argv){
  Chip8 chip8;
  DisplaySDL display;
  bool running = true;

  // setup rendering and input handling
  display.setupDisplay();

  // initialize and load rom
  chip8.initialize();
  if (!chip8.loadGame("roms/2-ibm-logo.ch8")) {
    printf("Rom could not be loaded: %s\n", "rom");
    exit(1);
  }

  while (running) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    if (!running) {
      break;
    }

    // emulate one cycle
    chip8.emulateCycle();

    // update screen
    if (chip8.drawFlag) {
      display.draw(chip8.gfx);
      chip8.drawFlag = false;
    }

    // store input state (key press/release)

    // slow down emulation
    std::this_thread::sleep_for(std::chrono::microseconds(1200));
  }

  SDL_Quit();

  return 0;
}
