// code derived from Will Usher's SDL 2.0 Tutorial
// https://www.willusher.io/pages/sdl2/

#include <iostream>
#include <string>
#include "chip8.hpp"
#include "display.hpp"

int main(int argc, char **argv){
  Chip8 chip8;
  DisplaySDL display;

  // setup rendering and input handling
  display.setupDisplay();

  // initialize and load rom
  chip8.initialize();
  chip8.loadGame("rom");

  while (true) {

    // emulate one cycle
    chip8.emulateCycle();

    // update screen
    if (chip8.drawFlag) {
      display.draw(chip8.gfx);
      chip8.drawFlag = false;
    }

    // store input state (key press/release)
  }

  return 0;
}
