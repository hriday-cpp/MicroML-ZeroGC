#include "../include/allocator.h"
#include <stdexcept>
#include <cstdlib> 


ArenaAllocator::ArenaAllocator(size_t total_size) {
    capacity = total_size;
    current_offset = 0;
    
   
    memory_block = static_cast<uint8_t*>(std::malloc(capacity));
    
    if (!memory_block) {
        throw std::runtime_error("System failed to provide Arena memory!");
    }
}

ArenaAllocator::~ArenaAllocator() {
    std::free(memory_block);
}


void* ArenaAllocator::allocate(size_t size) {
    
    size_t aligned_size = (size + 7) & ~7;

    
    if (current_offset + aligned_size > capacity) {
        throw std::runtime_error("Arena Out of Memory! (Trading tick allocated too much)");
    }

    
    void* ptr = memory_block + current_offset;
    
    
    current_offset += aligned_size;

    return ptr;
}


void ArenaAllocator::reset() {
    current_offset = 0;
}