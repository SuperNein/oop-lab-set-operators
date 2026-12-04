#include "matrix_set.hpp"

#include <iostream>

int main() {
    Matrix2x2Set stress{};
    std::size_t allocations = 0;
    std::size_t copied = 0;

    for (int i = 0; i < 1000; ++i) {
        std::size_t old_capacity = stress.capacity();
        std::size_t old_size = stress.size();

        stress.add(Matrix2x2(i, 0, 0, 0));

        if (stress.capacity() != old_capacity) {
            ++allocations;
            copied += old_size;
        }
    }

    std::cout << "Capacity growth demonstration:\n";
    std::cout << "> Size: " << stress.size() << '\n';
    std::cout << "> Capacity: " << stress.capacity() << '\n';
    std::cout << "> Allocations: " << allocations << '\n';
    std::cout << "> Copied elements: " << copied << '\n';

    return 0;
}
