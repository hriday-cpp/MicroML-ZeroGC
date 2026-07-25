
cmake_minimum_required(VERSION 3.10)
project(ZeroGCCompiler)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


include_directories(include)


set(CORE_SOURCES 
    src/lexer.cpp 
    src/parser.cpp 
    src/allocator.cpp 
    src/evaluator.cpp
)


add_executable(microml src/main.cpp ${CORE_SOURCES})

add_executable(test_lexer tests/test_lexer.cpp ${CORE_SOURCES})
add_executable(test_allocator tests/test_allocator.cpp ${CORE_SOURCES})