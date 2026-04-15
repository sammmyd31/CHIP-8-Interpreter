#include <SDL.h>

class DisplaySDL {
private:
    const int WIDTH  = 64;
    const int HEIGHT = 32;
    const int SCALE = 10;

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* sdlTexture;
public:
    void setupDisplay();
    void draw(const unsigned char* gfx);
};
