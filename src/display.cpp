#include "display.hpp"
#include <SDL.h>
#include <cstdint>

void DisplaySDL::setupDisplay() {
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        printf( "SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
        exit(1);
    }

    window = SDL_CreateWindow(
            "CHIP-8 Emulator",
            SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
            WIDTH * SCALE, HEIGHT * SCALE, SDL_WINDOW_SHOWN
    );
    if (window == NULL){
        printf( "Window could not be created! SDL_Error: %s\n",
                SDL_GetError() );
        exit(2);
    }

    renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_RenderSetScale(renderer, SCALE, SCALE);

    sdlTexture = SDL_CreateTexture(renderer,
            SDL_PIXELFORMAT_ARGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            64, 32);
}

void DisplaySDL::draw(const unsigned char* gfx) {
    uint32_t pixels[64 * 32];

    for (int i = 0; i < 64 * 32; ++i) {
        pixels[i] = gfx[i] ? 0xFFFFFFFF : 0xFF000000;
    }

    SDL_UpdateTexture(sdlTexture, NULL, pixels, 64 * sizeof(Uint32));

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, sdlTexture, NULL, NULL);
    SDL_RenderPresent(renderer);
}