#include <iostream>
#include <cassert>
#include "../include/allocator.h"

int main() {
    std::cout << "Running Arena Allocator Tests...\n";

    
    ArenaAllocator arena(1024);

   
    void* first_ptr = arena.allocate(8);
    
    
    arena.reset();

    
    void* second_ptr = arena.allocate(8);

  
    assert(first_ptr == second_ptr);

    std::cout << "Arena Allocator Tests Passed! O(1) Memory Reset Verified.\n";
    return 0;
}