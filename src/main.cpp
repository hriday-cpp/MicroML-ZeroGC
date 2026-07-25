#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include "../include/lexer.h"
#include "../include/parser.h"
#include "../include/allocator.h"
#include "../include/evaluator.h"

int main() {
    std::cout << "====================================================\n";
    std::cout << "  MicroML: Low-Latency Functional Runtime (Zero-GC) \n";
    std::cout << "  Memory Mode: Deterministic Arena Allocator        \n";
    std::cout << "====================================================\n\n";

    ArenaAllocator arena(1048576); 
    Evaluator engine(&arena);
    std::string user_input;

    while (true) {
        std::cout << "\nMicroML > ";
        if (!std::getline(std::cin, user_input)) break;
        if (user_input == "exit" || user_input == "quit") break;
        if (user_input.empty()) continue;

        std::map<std::string, RuntimeVal*> env;

        try {
            auto comp_start = std::chrono::high_resolution_clock::now();
            
            Lexer lexer(user_input);
            std::vector<Token> tokens;
            Token t = lexer.next_token();
            while (t.type != TokenType::END_OF_FILE) {
                tokens.push_back(t);
                t = lexer.next_token();
            }
            tokens.push_back(t);
            Parser parser(tokens);
            std::unique_ptr<Expr> ast = parser.parse();

            auto comp_end = std::chrono::high_resolution_clock::now();
            auto comp_time = std::chrono::duration_cast<std::chrono::nanoseconds>(comp_end - comp_start).count();

            int iterations = 10000;
            RuntimeVal* final_result = nullptr;

            auto exec_start = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < iterations; i++) {
                final_result = engine.evaluate(ast.get(), env);
                arena.reset();
            }
            auto exec_end = std::chrono::high_resolution_clock::now();
            
            auto total_exec_time = std::chrono::duration_cast<std::chrono::nanoseconds>(exec_end - exec_start).count();
            long long avg_exec_time = total_exec_time / iterations;

            std::cout << "  [Compiler] AST Generated in " << comp_time << " ns\n";
            std::cout << "  [Runtime]  Avg Execution Time (10k ops): " << avg_exec_time << " ns/op\n";
            std::cout << "  [Memory]   Allocated via Bump Pointer (O(1))\n";
            std::cout << "  [Result]   => " << final_result->value << "\n";
            
        } catch (const std::exception& e) {
            std::cout << "  [Error] " << e.what() << "\n";
        }

        auto gc_start = std::chrono::high_resolution_clock::now();
        arena.reset();
        auto gc_end = std::chrono::high_resolution_clock::now();
        auto gc_time = std::chrono::duration_cast<std::chrono::nanoseconds>(gc_end - gc_start).count();

        std::cout << "  [GC]       Arena pointer reset. Pause time: " << gc_time << " ns\n";
    }

    return 0;
}