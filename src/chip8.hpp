#include <stack>
#include <config.hpp>

class Chip8 {
private:
    unsigned char memory[MEMORY_SIZE];  // 4 kB memory (4096 bytes)
    unsigned short pc;                  // current instruction in memory
    unsigned short I;                   // stores addresses for data operations

    unsigned char V[REGISTERS_SIZE];    // 15 general purposes registers (VF -> flag register)

    unsigned short opcode;              // current opcode (2 bytes)

    std::stack<unsigned short> stack;   // holds current location before jumping

    unsigned char fontset[FONTSET_SIZE] {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    unsigned char delay_timer;          // decremented at 60hz until 0
    unsigned char sound_timer;          // decremented at 60hz until 0 (plays beep if not 0)

    unsigned char prev_keys[NUM_KEYS];  // holds state of keys on the previous frame (for releases)
public:
    unsigned char gfx[HEIGHT][WIDTH];   // 64x32 pixel display
    bool drawFlag;                      // whether to draw this cycle

    unsigned char keys[NUM_KEYS];       // hexadecimal keypad

    Chip8();                            // initialize memory and registers

    void emulateCycle();                // one cycle of fetch/decode/execute
    bool loadGame(const char * path);   // load rom into memory
    void updateTimers();                // decrement delay and sound timers
    void setPrevKeys();                 // copy keys into prev_keys
};
