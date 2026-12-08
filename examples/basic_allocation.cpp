
#include "arena.hpp"

#include <iostream>
#include <string>

int main() {

    std::cout << "ARX MEMORY ALLOCATOR\n";

    // Create an arena with a 1 KB initial chunk
    Arx::Arena arena(1024);

    std::cout << "[1] Creating arena\n";
    std::cout << "Initial reserved memory: "
              << arena.bytes_reserved() << " bytes\n\n";

    // Allocate an integer
    int* number = arena.make<int>(100);

    std::cout << "[2] Allocating integer\n";
    std::cout << "Value: " << *number << '\n';
    std::cout << "Memory used: "
              << arena.bytes_used() << " bytes\n\n";

    // Allocate a double
    double* decimal = arena.make<double>(25.5);

    std::cout << "[3] Allocating double\n";
    std::cout << "Value: " << *decimal << '\n';
    std::cout << "Memory used: "
              << arena.bytes_used() << " bytes\n\n";

    // Allocate a string
    std::string* message =
        arena.make<std::string>("Hello from ARX!");

    std::cout << "[4] Allocating string\n";
    std::cout << "Value: " << *message << '\n';
    std::cout << "Memory used: "
              << arena.bytes_used() << " bytes\n\n";

    // Reset the arena
    std::cout << "[5] Resetting arena\n";
    arena.reset();

    std::cout << "Memory used after reset: "
              << arena.bytes_used() << " bytes\n";
    std::cout << "Reserved memory: "
              << arena.bytes_reserved() << " bytes\n";

    return 0;
}
