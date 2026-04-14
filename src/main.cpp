// code derived from Will Usher's SDL 2.0 Tutorial
// https://www.willusher.io/pages/sdl2/

#include <iostream>
#include <string>
#include "chip8.hpp"
/* SDL
#include <SDL.h>
#include "res_path.hpp"
*/

int main(int argc, char **argv){
  /* SDL
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0){
    std::cerr << "SDL_Init error: " << SDL_GetError() << std::endl;
    return 1;
  }
  std::cout << "Resource path is: " << getResourcePath() << std::endl;

  SDL_Quit();
  */
  Chip8 chip8;

  // setup rendering and input handling

  // initialize and load rom
  chip8.initialize();
  chip8.loadGame("rom");

  while (true) {

    // emulate one cycle
    chip8.emulateCycle();

    // update screen

    // store input state (key press/release)
  }

  return 0;
}
