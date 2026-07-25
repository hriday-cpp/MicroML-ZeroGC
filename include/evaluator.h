#pragma once
#include <map>
#include <string>
#include <stdexcept>
#include "ast.h"
#include "allocator.h"


struct RuntimeVal {
    int value; 
};

class Evaluator {
public:
    
    Evaluator(ArenaAllocator* arena);
    
   
    RuntimeVal* evaluate(Expr* expr, std::map<std::string, RuntimeVal*>& env);

private:
    ArenaAllocator* memory_arena;
};