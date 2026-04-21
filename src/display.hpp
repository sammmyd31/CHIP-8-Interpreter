#include <SDL.h>
#include "config.hpp"

class DisplaySDL {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* sdlTexture;
public:
    DisplaySDL();
    ~DisplaySDL();

    bool handleEvents(unsigned char* keys);
    void draw(const unsigned char (&gfx)[HEIGHT][WIDTH]);
};
