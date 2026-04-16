#include <stack>

class Chip8 {
private:
    unsigned char memory[4096];         // 4 kB memory (4096 bytes)
    unsigned short pc;                  // current instruction in memory
    unsigned short I;                   // stores addresses for data operations

    unsigned char V[16];                // 15 general purposes registers (VF -> flag register)

    unsigned short opcode;              // current opcode (2 bytes)

    std::stack<unsigned short> stack;   // holds current location before jumping

    unsigned char delay_timer;          // decremented at 60hz until 0
    unsigned char sound_timer;          // decremented at 60hz until 0 (plays beep if not 0)
    double timeElapsed;

    unsigned char key[16];              // hexadecimal keypad
public:
    unsigned char gfx[64 * 32];         // 64x32 pixel display
    bool drawFlag;                      // whether to draw this cycle

    void initialize();                  // initialize memory and registers
    void emulateCycle();                // one cycle of fetch/decode/execute
    bool loadGame(const char * path);   // load rom into memory
    void updateTimers();                // decrement delay and sound timers
};
