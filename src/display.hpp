#include <SDL.h>
#include "config.hpp"

class DisplaySDL {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* sdlTexture;

    SDL_Keycode keymap[NUM_KEYS] {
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

public:
    DisplaySDL();
    ~DisplaySDL();

    bool handleEvents(unsigned char* keys);
    void draw(const unsigned char (&gfx)[HEIGHT][WIDTH]);
};
