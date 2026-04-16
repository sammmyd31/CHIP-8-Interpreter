#include <iostream>
#include <string>
#include "chip8.hpp"
#include "display.hpp"
#include <thread>
#include <chrono>

int main(int argc, char **argv){
  Chip8 chip8;
  DisplaySDL display;

  const double targetHz = 60.0;
  const double dt = 1.0 / targetHz;
  double accumulator = 0;
  auto previous = std::chrono::high_resolution_clock::now();

  // setup rendering and input handling
  display.setupDisplay();

  // initialize and load rom
  chip8.initialize();
  if (!chip8.loadGame("tests/4-flags.ch8")) {
    printf("Rom could not be loaded: %s\n", "rom");
    exit(1);
  }

  while (true) {
    auto current = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> frameTime = current - previous;
    previous = current;
    accumulator += frameTime.count();

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        exit(0);
      }
    }

    // emulate one cycle
    chip8.emulateCycle();

    // update screen
    if (chip8.drawFlag) {
      display.draw(chip8.gfx);
      chip8.drawFlag = false;
    }

    // store input state (key press/release)

    // update timers at 60hz
    if (accumulator >= dt) {
      chip8.updateTimers();
      accumulator -= dt;
    }
  }

  SDL_Quit();

  return 0;
}
