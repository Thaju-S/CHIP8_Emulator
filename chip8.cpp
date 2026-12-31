#include <iostream>
#include <fstream>
#include <cstdint>
#include <array>
#include <stack>
#include <vector>
#include <iterator>
#include <cstdlib>
#include <ctime>
#include <cmath>

std::array<uint8_t, 4096> memory{};
std::array<uint8_t, 80> font{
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
std::array<std::array<bool, 64>, 32> screen{};
uint16_t program_counter{512};
uint16_t index_register{};
std::stack<uint16_t> stack{};
int8_t delay_timer{};
int8_t sound_timer{};
std::array<uint8_t, 16> variable_registers{};
uint16_t instruction{};
std::array<uint16_t, 4> nibbles{};
uint16_t category{};
int x{};
int y{};
bool wait{false};

int main() {
    for (int i = 0; i < font.size(); i++) {
        memory[50 + i] = font[i];
    }

    srand(time(0));

    std::ifstream ROM{"C:\\Users\\thaju\\OneDrive\\Documents\\Code\\CHIP-8\\ibm.ch8", std::ios::binary};
    // std::ifstream ROM{"..\\IBM Logo.ch8", std::ios::binary};

    if (!ROM) {
        std::cerr << "Could not open file" << std::endl;
        return 1;
    }

    std::vector<uint8_t> code(
        (std::istreambuf_iterator<char>(ROM)),
        std::istreambuf_iterator<char>()
    );
    
    ROM.close();

    std::copy(code.begin(), code.end(), memory.begin() + 512);

    while (program_counter < memory.size()) {
        if (delay_timer > 0) {
            delay_timer -= 1;
        }

        if (sound_timer > 0) {
            sound_timer -= 1;
        }

        if (wait) {
            continue;
        }
        //instruction = (uint16_t)memory[program_counter] | ((uint16_t)memory[program_counter + 1] << 8);
        instruction = (uint16_t)memory[program_counter + 1] | ((uint16_t)memory[program_counter] << 8);
        //std::cout << instruction << std::endl;

        program_counter += 2;

        for (int i = 0; i < nibbles.size(); i++) {
            int offset = (nibbles.size() - i - 1) * 4;
            nibbles[i] = (instruction & (0b0000000000001111 << offset)) >> offset;
            //std::cout << nibbles[i] << std::endl;
        }
        //std::cout << nibbles[0] << std::endl;

        switch (nibbles[0]) {

            case 0:
                switch (nibbles[3]) {

                    case 0:
                        for (int i = 0; i < screen.size(); i++) {
                            for (int j = 0; j < screen[i].size(); j++) {
                                screen[i][j] = false;
                            }
                        }
                        break;

                    case 14:
                        if (stack.empty()) {
                            break;
                        }
                        program_counter = stack.top();
                        stack.pop();
                        break;

                    default:
                        std::cerr << "Unknown instruction" << std::endl;
                        return 1;
                }
                break;

            case 1:
                program_counter = nibbles[3] | (nibbles[2] << 4) | (nibbles[1] << 8);
                break;

            case 2:
                stack.push(program_counter);
                program_counter = nibbles[3] | (nibbles[2] << 4) | (nibbles[1] << 8);
                break;

            case 3:
                if (variable_registers[nibbles[1]] == (nibbles[3] | (nibbles[2] << 4))) {
                    program_counter += 2;
                }
                break;

            case 4:
                if (variable_registers[nibbles[1]] != (nibbles[3] | (nibbles[2] << 4))) {
                    program_counter += 2;
                }
                break;

            case 5:
                if (variable_registers[nibbles[1]] == variable_registers[nibbles[2]]) {
                    program_counter += 2;
                }
                break;

            case 6:
                variable_registers[nibbles[1]] = nibbles[3] | (nibbles[2] << 4);
                break;

            case 7:
                variable_registers[nibbles[1]] += nibbles[3] | (nibbles[2] << 4);
                break;

            case 8:
                switch (nibbles[3]) {

                    case 0:
                        variable_registers[nibbles[1]] = variable_registers[nibbles[2]];
                        break;

                    case 1:
                        variable_registers[nibbles[1]] = (variable_registers[nibbles[1]] | variable_registers[nibbles[2]]);
                        break;

                    case 2:
                        variable_registers[nibbles[1]] = (variable_registers[nibbles[1]] & variable_registers[nibbles[2]]);
                        break;

                    case 3:
                        variable_registers[nibbles[1]] = (variable_registers[nibbles[1]] ^ variable_registers[nibbles[2]]);
                        break;

                    case 4:
                        if ((int)variable_registers[nibbles[1]] + (int)variable_registers[nibbles[2]] > 255) {
                            variable_registers[15] = 1;
                        }
                        else {
                            variable_registers[15] = 0;
                        }
                        variable_registers[nibbles[1]] = (variable_registers[nibbles[1]] + variable_registers[nibbles[2]]);
                        break;

                    case 5:
                        if (variable_registers[nibbles[1]] >= variable_registers[nibbles[2]]) {
                            variable_registers[15] = 1;
                        }
                        else {
                            variable_registers[15] = 0;
                        }
                        variable_registers[nibbles[1]] = (variable_registers[nibbles[1]] - variable_registers[nibbles[2]]);
                        break;

                    case 6:
                        if ((variable_registers[nibbles[1]] & 0b00000001) > 0) {
                            variable_registers[15] = 1;
                        }
                        else {
                            variable_registers[15] = 0;
                        }
                        variable_registers[nibbles[1]] = variable_registers[nibbles[1]] >> 1;
                        break;
                        
                    case 7:
                        if (variable_registers[nibbles[2]] >= variable_registers[nibbles[1]]) {
                            variable_registers[15] = 1;
                        }
                        else {
                            variable_registers[15] = 0;
                        }
                        variable_registers[nibbles[1]] = (variable_registers[nibbles[2]] - variable_registers[nibbles[1]]);
                        break;

                    case 14:
                        if ((variable_registers[nibbles[1]] & 0b10000000) > 0) {
                            variable_registers[15] = 1;
                        }
                        else {
                            variable_registers[15] = 0;
                        }
                        variable_registers[nibbles[1]] = variable_registers[nibbles[1]] << 1;
                        break;
                    
                    default:
                        std::cerr << "Unknown instruction" << std::endl;
                        return 1;
                    }
                break;

            case 9:
                if (variable_registers[nibbles[1]] != variable_registers[nibbles[2]]) {
                    program_counter += 2;
                }
                break;

            case 10:
                index_register = nibbles[3] | (nibbles[2] << 4) | (nibbles[1] << 8);
                break;

            case 11:
                program_counter = (nibbles[3] | (nibbles[2] << 4) | (nibbles[1] << 8)) + variable_registers[0];
                break;

            case 12:
                variable_registers[nibbles[1]] = rand() & (nibbles[3] | (nibbles[2] << 4));
                break;

            case 13:

                y = variable_registers[nibbles[2]] % screen.size();

                variable_registers[15] = 0;

                for (int i = 0; i < nibbles[3]; i++) {
                    
                    uint8_t byte = memory[index_register + i];

                    x = variable_registers[nibbles[1]] % screen[0].size();

                    for (int j = 0; j < 8; j++) {

                        int offset = 8 - j - 1;
                        
                        bool pixel = ((byte & (1 << offset)) >> offset) > 0;

                        if (screen[y][x] && pixel) {
                            variable_registers[15] = 1;
                        }

                        screen[y][x] = (screen[y][x] != pixel);

                        x += 1;
                        if (x >= screen[0].size()) {
                            break;
                        }
                    }

                    y += 1;
                    if (y >= screen.size()) {
                        break;
                    }
                }
                break;

            case 14:
                switch (nibbles[3] | (nibbles[2] << 4)) {

                    case 158:
                        // TODO
                        break;

                    case 161:
                        // TODO
                        break;

                    default:
                        std::cerr << "Unknown instruction" << std::endl;
                        return 1;
                }
                break;

            case 15:
                switch (nibbles[3] | (nibbles[2] << 4)) {

                    case 7:
                        variable_registers[nibbles[1]] = delay_timer;
                        break;

                    case 15:
                        delay_timer = variable_registers[nibbles[1]];
                        break;

                    case 18:
                        sound_timer = variable_registers[nibbles[1]];
                        break;

                    case 30:
                        if (index_register + variable_registers[nibbles[1]] > 4095) {
                            variable_registers[15] = 1;
                        }
                        else {
                            variable_registers[15] = 0;
                        }
                        index_register += variable_registers[nibbles[1]];
                        break;

                    case 10:
                        // TODO
                        break;

                    case 41:
                        index_register = 50 + ((variable_registers[nibbles[1]] & 0b00001111) * 5);
                        break;

                    case 51:
                        memory[index_register] = variable_registers[nibbles[1]] / 100;
                        memory[index_register + 1] = (variable_registers[nibbles[1]] % 100) / 10;
                        memory[index_register + 2] = (variable_registers[nibbles[1]] % 100) % 10;
                        break;

                    case 85:
                        for (int i = 0; i <= nibbles[1]; i++) {
                            memory[index_register + i] = variable_registers[i];
                            // memory[index_register] = variable_registers[i];
                            // index_register += 1;
                        }
                        break;

                    case 101:
                        for (int i = 0; i <= nibbles[1]; i++) {
                            variable_registers[i] = memory[index_register + i];
                            // variable_registers[i] = memory[index_register];
                            // index_register += 1;
                        }
                        break;
                    
                    default:
                        std::cerr << "Unknown instruction" << std::endl;
                        return 1;
                }
                break;

            default:
                std::cerr << "Unknown instruction" << std::endl;
                return 1;
        }

        for (int j = 0; j < screen.size(); j++) {
            for (int k = 0; k < screen[j].size(); k++) {
                if (screen[j][k] > 0) {
                    std::cout << "#";
                }
                else {
                    std::cout << ".";
                }
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
    return 0;
}