#include <SDL.h>

class DisplaySDL {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* sdlTexture;
public:
    void setupDisplay();
    void draw(const unsigned char* gfx);
};
