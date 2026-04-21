#include "display.hpp"
#include <SDL.h>
#include <cstdint>

unsigned char keymap[NUM_KEYS] = {
  SDLK_x,
  SDLK_1,
  SDLK_2,
  SDLK_3,
  SDLK_q,
  SDLK_w,
  SDLK_e,
  SDLK_a,
  SDLK_s,
  SDLK_d,
  SDLK_z,
  SDLK_c,
  SDLK_4,
  SDLK_r,
  SDLK_f,
  SDLK_v,
};

DisplaySDL::DisplaySDL() {
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        exit(1);
    }

    window = SDL_CreateWindow(
            "CHIP-8 Emulator",
            SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
            WIDTH * SCALE, HEIGHT * SCALE, SDL_WINDOW_SHOWN
    );
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n",
                SDL_GetError());
        exit(2);
    }

    renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_RenderSetScale(renderer, SCALE, SCALE);

    sdlTexture = SDL_CreateTexture(renderer,
            SDL_PIXELFORMAT_ARGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            WIDTH, HEIGHT);
}

  DisplaySDL::~DisplaySDL() {
    if (sdlTexture != NULL) {
      SDL_DestroyTexture(sdlTexture);
    }
    if (renderer != NULL) {
      SDL_DestroyRenderer(renderer);
    }
    if (window != NULL) {
      SDL_DestroyWindow(window);
    }
    SDL_Quit();
  }

bool DisplaySDL::handleEvents(unsigned char* keys) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

      // quit
      if (event.type == SDL_QUIT) {
        return false;
      }

      // store key press
      if (event.type == SDL_KEYDOWN) {
        for (int i = 0; i < NUM_KEYS; ++i) {
          if (event.key.keysym.sym == keymap[i]) {
            keys[i] = 1;
          }
        }
      }

      // store key release
      if (event.type == SDL_KEYUP) {
        for (int i = 0; i < NUM_KEYS; ++i) {
          if (event.key.keysym.sym == keymap[i]) {
            keys[i] = 0;
          }
        }
      }
    }
    
    return true;
}

void DisplaySDL::draw(const unsigned char (&gfx)[HEIGHT][WIDTH]) {
    uint32_t pixels[WIDTH * HEIGHT];

    // sets pixels to white (1) or black (0)
    for (int r = 0; r < HEIGHT; ++r) {
      for (int c = 0; c < WIDTH; ++c) {
        pixels[(r * WIDTH) + c] = gfx[r][c] ? 0xFFFFFFFF : 0xFF000000;
      }
    }

    SDL_UpdateTexture(sdlTexture, NULL, pixels, WIDTH * sizeof(Uint32));

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, sdlTexture, NULL, NULL);
    SDL_RenderPresent(renderer);
}