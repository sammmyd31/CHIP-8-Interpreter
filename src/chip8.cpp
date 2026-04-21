#include "chip8.hpp"
#include <cstddef>
#include <fstream>
#include <chrono>


unsigned char fontset[FONTSET_SIZE] =
{ 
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

struct Clear {
    void operator()(unsigned char &n) const {
        n = 0;
    }
};

Chip8::Chip8() {
    pc = PROG_START_ADDRESS;
    opcode = 0;
    I = 0;
    drawFlag = false;

    // clear display
    for (int r = 0; r < HEIGHT; ++r) {
        std::for_each(std::begin(gfx[r]), std::end(gfx[r]), Clear());
    }

    // clear registers and keys
    for (int i = 0; i < 16; ++i) {
        V[i] = 0;
        keys[i] = 0;
    }

    // clear stack
    while (!stack.empty()) {
        stack.pop();
    }

    // clear memory
    std::for_each(std::begin(memory), std::end(memory), Clear());

    // load fontset
    for (unsigned int i = 0; i < FONTSET_SIZE; ++i) {
        memory[FONTSET_ADDRESS + i] = fontset[i];
    }

    // seed random number generator
    std::srand(time(NULL));

    delay_timer = 0;
    sound_timer = 0;
}

bool Chip8::loadGame(const char* path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    
    if (!file.is_open()) {
        return false;
    }

    // get size and create buffer
    std::streamsize size = file.tellg();
    char* buffer = new char[size];

    // load rom into buffer
    file.seekg(0, std::ios::beg);
    file.read(buffer, size);
	file.close();

    // load buffer into memory
    for (int i = 0; i < size; ++i)
    {
        memory[PROG_START_ADDRESS + i] = buffer[i];
    }

    delete[] buffer;

    return true;
}

void Chip8::updateTimers() {
    if (delay_timer > 0) {
        --delay_timer;
    }
    if (sound_timer > 0) {
        // play beep
        --sound_timer;
    }
}

void Chip8::setPrevKeys() {
    std::copy(std::begin(keys), std::end(keys), std::begin(prev_keys));
}

void Chip8::emulateCycle() {

    // fetch opcode
    opcode = memory[pc] << 8 | memory[pc + 1];
    pc += 2;

    // extract nibbles
    unsigned short P = (opcode & 0xF000) >> 12;
    unsigned short X = (opcode & 0x0F00) >> 8;
    unsigned short Y = (opcode & 0x00F0) >> 4;
    unsigned short N = opcode & 0x000F;
    unsigned short NN = opcode & 0x00FF;
    unsigned short NNN = opcode & 0x0FFF;

    unsigned char F = 0xF;

    // decode/execute opcode
    switch (P) {

        // 0x00E_
        case 0x0:
            switch (N) {

                // 0x00E0: clear screen
                case (0x0):
                    for (int r = 0; r < HEIGHT; ++r) {
                        std::for_each(std::begin(gfx[r]), std::end(gfx[r]), Clear());
                    }
                    break;

                // 0x00EE: return from subroutine
                case (0xE):
                    if (stack.size() == 0) {
                        throw std::underflow_error("Stack is empty, nothing to return to.");
                    }
                    pc = stack.top();
                    stack.pop();
                    break;
            }
            break;

        // 0x1NNN: jump to NNN
        case 0x1:
            pc = NNN;
            break;
        
        // 0x2NNN: call subroutine at NNN
        case 0x2:
            if (stack.size() >= 16) {
                throw std::overflow_error("Maximum stack limit exceeded.");
            }
            stack.push(pc);
            pc = NNN;
            break;

        // 0x3XNN: skips instruction if VX == NN
        case 0x3:
            if (V[X] == NN) {
                pc += 2;
            }
            break;

        // 0x4XNN: skips instruction if VX != NN
        case 0x4:
            if (V[X] != NN) {
                pc += 2;
            }
            break;
        
        // 0x5XY0: skips instruction if VX == VY
        case 0x5:
            if (V[X] == V[Y]) {
                pc += 2;
            }
            break;

        // 0x6XNN: sets VX to NN
        case 0x6:
            V[X] = NN;
            break;

        // 0x7XNN: adds NN to VX
        case 0x7:
             V[X] += NN;
            break;

        // 0x8XY_
        case 0x8:
            switch (N) {
                
                // 0x8XY0: sets VX to VY
                case 0x0:
                    V[X] = V[Y];
                    break;

                // 0x8XY1: sets VX to the bitwise OR of VX and VY
                case 0x1:
                    V[X] |= V[Y];
                    V[F] = 0;
                    break;

                // 0x8XY2: sets VX to the bitwise AND of VX and VY
                case 0x2:
                    V[X] &= V[Y];
                    V[F] = 0;
                    break;

                // 0x8XY3: sets VX to the bitwise XOR of VX and VY
                case 0x3:
                    V[X] ^= V[Y];
                    V[F] = 0;
                    break;

                // 0x8XY4: sets VX to VX + VY
                case 0x4:
                    V[X] += V[Y];
                    V[F] = V[X] < V[Y];
                    break;

                // 0x8XY5: sets VX to VX - VY
                case 0x5:
                {
                    unsigned char vx = V[X];
                    unsigned char vy = V[Y];
                    V[X] -= V[Y];
                    V[F] = vx >= vy ? 1 : 0;
                    break;
                }

                // 0x8XY6: shifts VX one bit to the right
                case 0x6:
                {
                    V[X] = V[Y];
                    unsigned char vf = V[X] & 1;
                    V[X] >>= 1;
                    V[F] = vf;
                    break;  
                }

                // 0x8XY7: sets VX to VY - VX
                case 0x7:
                {
                    unsigned char vx = V[X];
                    unsigned char vy = V[Y];
                    V[X] = V[Y] - V[X];
                    V[F] = vy >= vx ? 1 : 0;
                    break;
                }
                    V[X] = V[Y] - V[X];
                    V[F] = V[Y] >= V[Y] - V[X] ? 1 : 0;
                    break;

                // 0x8XYE: shifts VX one bit to the left
                case 0xE:
                {
                    V[X] = V[Y];
                    unsigned char vf = (V[X] >> 7) & 1;
                    V[X] <<= 1;
                    V[F] = vf;
                    break;
                }
            }
            break;

        // 0x9XY0: skips instruction if VX != VY
        case 0x9:
            if (V[X] != V[Y]) {
                pc += 2;
            }
            break;

        // 0xANNN: sets index register to NNN
        case 0xA:
            I = NNN;
            break;

        // 0xBNNN: jump to address NN with offset V0
        case 0xB:
            pc = NNN + V[0];
            break;

        // 0xCXNN: sets VX to the bitwise AND of a random number and NN
        case 0xC:
            V[X] = (std::rand() % (0xFF + 1)) & NN;
            break;

        // 0xDXYN: draws a sprite N pixels tall from the index register at coordinates (VX, VY)
        case 0xD:
        {
            unsigned char x = V[X] % WIDTH;
            unsigned char y = V[Y] % HEIGHT;

            V[F] = 0;

            for (unsigned int ypos = 0; ypos < N; ++ypos) {
                if (y + ypos >= HEIGHT) {
                    break;
                }
                unsigned char pixel = memory[I + ypos];

                for (unsigned int xpos = 0; xpos < 8; ++xpos) {
                    if (x + xpos >= WIDTH) {
                        break;
                    }

                    if ((pixel & (0x80 >> xpos)) != 0) {

                        if (gfx[y + ypos][x + xpos] == 1) {
                            V[F] = 1;
                        }
                        gfx[y + ypos][x + xpos] ^= 1;
                    }
                }
            }
            drawFlag = true;
            break;
        }

        // 0xEX__
        case 0xE:
            switch (NN) {

                // 0xEX9E: skip instruction if the key in VX is pressed
                case 0x9E:
                    if (keys[V[X]] != 0) {
                        pc += 2;
                    }
                    break;

                // 0xEX9E: skip instruction if the key in VX is not pressed
                case 0xA1:
                    if (keys[V[X]] == 0) {
                        pc += 2;
                    }
                    break;
            }
            break;

        // 0xFX__
        case 0xF:
            switch (NN) {

                // 0xFX07: sets VX to the value of the delay timer
                case 0x07:
                    V[X] = delay_timer;
                    break;

                // 0xFX0A: stops executing instructions until a key is released
                case 0x0A:
                    pc -= 2;
                    for (unsigned char i = 0; i < NUM_KEYS; ++i) {
                        if (prev_keys[i] == 1 && keys[i] == 0) {
                            pc += 2;
                            V[X] = i;
                            prev_keys[i] = 0;
                            break;
                        }
                    }
                    break;

                // 0xFX15: sets delay timer to the value of the VX
                case 0x15:
                    delay_timer = V[X];
                    break;

                // 0xFX18: sets sound timer to the value of the VX
                case 0x18:
                    sound_timer = V[X];
                    break;

                // 0xFX1E: adds VX to the index register
                case 0x1E:
                    I += V[X];
                    break;

                // 0xFX29: sets index register to the value of the character in VX
                case 0x29:
                    I = FONTSET_ADDRESS + ((V[X] & 0x0F) * 5);
                    break;

                // 0xFX33: stores the three decimal digits of VX starting at the index register
                case 0x33:
                {
                    int current = V[X];
                    for (int i = 2; i >= 0; --i) {
                        memory[I + i] = current % 10;
                        current /= 10;
                    }
                    break;
                }
                    
                 // 0xFX55: stores V0 to VX in memory starting at the index register
                case 0x55:
                    for (int i = 0; i <= X; ++i, ++I) {
                        memory[I] = V[i];
                    }
                    break;

                 // 0xFX65: loads the values starting at the index register into V0 to VX
                case 0x65:
                    for (int i = 0; i <= X; ++i, ++I) {
                        V[i] = memory[I];
                    }
                    break;
            }
            break;
        default:
            printf("Unknown opcode: 0x%04X\n", opcode);
    }
}
