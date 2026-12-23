#include <iostream>
#include "UniquePtr.hpp"
#include "SharedPtr.hpp"

int main() {
    UniquePtr<int> first(new int(10));
    UniquePtr<int> second(std::move(first));
    std::cout << "UniquePtr: " << *second << '\n';
    std::cout << "First is empty: " << std::boolalpha << !first << '\n';

    SharedPtr<int> shared(new int(20));
    {
        SharedPtr<int> copy = shared;
        std::cout << "SharedPtr: " << *copy << '\n';
        std::cout << "Owners: " << shared.use_count() << '\n';
    }
    std::cout << "Owners after scope: " << shared.use_count() << '\n';
}
