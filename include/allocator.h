#pragma once
#include <cstddef> 
#include <cstdint> 

class ArenaAllocator {
public:
   
    ArenaAllocator(size_t total_size);
    ~ArenaAllocator();

   
    void* allocate(size_t size);

    
    void reset();

private:
    uint8_t* memory_block; 
    size_t capacity;      
    size_t current_offset; 
};