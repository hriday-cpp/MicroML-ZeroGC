#include "../include/evaluator.h"


Evaluator::Evaluator(ArenaAllocator* arena) : memory_arena(arena) {}


RuntimeVal* Evaluator::evaluate(Expr* expr, std::map<std::string, RuntimeVal*>& env) {
    
   
    if (auto num_node = dynamic_cast<NumberNode*>(expr)) {
        RuntimeVal* val = static_cast<RuntimeVal*>(memory_arena->allocate(sizeof(RuntimeVal)));
        val->value = num_node->value;
        return val;
    }

 
    if (auto var_node = dynamic_cast<VariableNode*>(expr)) {
       
        if (env.find(var_node->name) == env.end()) {
            throw std::runtime_error("Variable not found: " + var_node->name);
        }
        return env[var_node->name];
    }

  
    if (auto bin_op = dynamic_cast<BinaryOpNode*>(expr)) {
        
        RuntimeVal* left_val = evaluate(bin_op->left.get(), env);
        RuntimeVal* right_val = evaluate(bin_op->right.get(), env);

       
        RuntimeVal* result = static_cast<RuntimeVal*>(memory_arena->allocate(sizeof(RuntimeVal)));
        
        if (bin_op->op == TokenType::PLUS) {
            result->value = left_val->value + right_val->value;
        } 

        else if (bin_op->op == TokenType::MINUS) {
            result->value = left_val->value - right_val->value;
        } 
        else if (bin_op->op == TokenType::MULTIPLY) {
            result->value = left_val->value * right_val->value;
        }
        return result;
    }

   
    if (auto let_node = dynamic_cast<LetBindingNode*>(expr)) {
      
        RuntimeVal* val = evaluate(let_node->value.get(), env);
        
        
        env[let_node->variable_name] = val; 
        
        return val;
    }

    throw std::runtime_error("Unknown AST Node type during execution");
}