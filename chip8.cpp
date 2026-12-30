#include <iostream>
#include <fstream>
#include <cstdint>
#include <array>
#include <stack>
#include <vector>
#include <iterator>

std::array<uint8_t, 4096> memory{};
std::array<std::array<uint8_t, 8>, 4> screen{};
uint8_t program_counter{};
uint16_t index_register{};
std::stack<uint16_t> stack{};
int8_t delay_timer{};
int8_t sound_timer{};
std::array<uint8_t, 16> variable_registers{};
uint8_t key{};
uint16_t instruction{};

int main() {
    std::ifstream ROM{"C:\\Users\\thaju\\OneDrive\\Documents\\Code\\CHIP-8\\IBM Logo.ch8", std::ios::binary};
    // std::ifstream ROM{"..\\IBM Logo.ch8", std::ios::binary};
    if (!ROM) {
        std::cerr << "Could not open file";
        return 1;
    }
    std::vector<uint8_t> buffer(
        (std::istreambuf_iterator<char>(ROM)),
        std::istreambuf_iterator<char>()
    );

    ROM.close();
    while (program_counter < buffer.size()) {
        instruction = (uint16_t)buffer[program_counter] | ((uint16_t)buffer[program_counter + 1] << 8);
        std::cout << instruction << std::endl;
        program_counter += 2;
    }
    return 0;
}