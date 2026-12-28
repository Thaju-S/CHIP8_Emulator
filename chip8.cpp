#include <iostream>
#include <cstdint>
#include <array>
#include <stack>

std::array<uint8_t, 4096> memory{};
std::array<std::array<uint8_t, 8>, 4> screen{};
uint8_t program_counter{};
uint16_t index_register{};
std::stack<uint16_t> stack{};
int8_t delay_timer{};
int8_t sound_timer{};
std::array<uint8_t, 16> variable_registers{};
uint8_t key{};

int main() {
    std::cout << "Hello World" << std::endl;
}