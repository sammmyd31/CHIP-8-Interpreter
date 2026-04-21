#include <iostream>
#include <string>
#include <limits>
#include "chip8.hpp"
#include "display.hpp"
#include "config.hpp"
#include <thread>
#include <chrono>

int main(int argc, char **argv){

  const char* roms[6] {
    "roms/flightrunner.ch8",
    "roms/Pong (alt).ch8",
    "roms/RPS.ch8",
    "roms/snake.ch8",
    "roms/Tank.ch8",
    "roms/Tetris [Fran Dachille, 1991].ch8",
  };

  const char* rom_names[6] {
    "Flight Runner",
    "Pong",
    "Rock, Paper, Scissors",
    "Snake",
    "Tank",
    "Tetris",
  };

  // get user input
  const int rom_count = sizeof(roms) / sizeof(roms[0]);

  std::cout << "Enter a selection:" << std::endl;
  for (int i = 0; i < rom_count; ++i) {
    std::cout << "[" << (i + 1) << "] " << rom_names[i] << std::endl;
  }
  
  int selection;
  while (!(std::cin >> selection) || selection <= 0 || selection > rom_count) {
    std::cout << "Invalid selction. Please try again." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  // initialize emulator
  Chip8 chip8 = Chip8();

  // load rom
  if (!chip8.loadGame(roms[selection - 1])) {
    printf("Rom could not be loaded: %s\n", "rom");
    exit(1);
  }

  // setup rendering
  DisplaySDL display = DisplaySDL();

  try {
    bool running = true;
    while (running) {
      auto frameStart = std::chrono::high_resolution_clock::now();

      // set previous key press array before getting new input
      chip8.setPrevKeys();

      // event handling
      if (!display.handleEvents(chip8.keys)) {
        running = false;
        break;
      }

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
  
  return 0;
}
