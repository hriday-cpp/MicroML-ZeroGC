# MicroML: Zero-GC Functional Runtime

MicroML is a high-performance compiler and interpreter built to demonstrate deterministic memory management in latency-critical environments.

Instead of relying on a traditional Garbage Collector (which introduces unpredictable latency spikes), this runtime implements a Deterministic Arena Allocator. Memory is pre-allocated and managed via O(1) bump-pointer arithmetic, making it an exploration into the core architecture required for High-Frequency Trading (HFT) and bare-metal systems.

## What this project does

MicroML implements a tightly optimized pipeline featuring:

- Zero-Allocation Execution: Mathematical expressions and bindings (let) are evaluated without triggering kernel-level malloc or new calls on the hot path.
- Custom Recursive Descent Parser: Builds a strongly-typed Abstract Syntax Tree (AST) directly into the pre-allocated arena.
- Deterministic Memory Reset: At the end of an execution cycle, memory is reclaimed instantly by resetting a pointer (Pause time: 0 ns).

## Performance Profile

Benchmarked with a 10,000-operation stress test loop, the engine achieves:

- AST Generation: Sub-nanosecond resolution.
- Average Execution Time: ~355 ns / operation.
- GC Pause Time: 0 ns.

## Example REPL Execution

```text
MicroML > let x = 500*2 - 100
  [Compiler] AST Generated in 0 ns
  [Runtime]  Avg Execution Time (10k ops): 355 ns/op
  [Memory]   Allocated via Bump Pointer (O(1))
  [Result]   => 900
  [GC]       Arena pointer reset. Pause time: 0 ns
```

## Project structure

- src/ — lexer, parser, evaluator, and main entry point.
- include/ — headers for the core compiler and arena runtime components.
- tests/ — unit tests verifying memory arena integrity and token generation.
- examples/ — sample language programs.

## Building the project

### Prerequisites

- CMake 3.10 or newer
- A C++17-compatible compiler
- GCC / Clang on Linux and macOS
- MinGW or MSVC on Windows

### Build steps

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

### Windows with MinGW

If you are using MinGW on Windows:

```bash
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```

## Running the interpreter

After building, run the executable to access the REPL:

```bash
./build/microml
```

On Windows:

```powershell
.\build\microml.exe
```

Type expressions at the prompt and use exit or quit to leave.

## Running the tests

You can build and run the test targets to verify the memory allocator's behavior:

```bash
cmake --build build --target test_lexer
cmake --build build --target test_allocator
```

## Technical Takeaways

This repository serves as a practical demonstration of:

- Building an Abstract Syntax Tree (AST) without dynamic memory allocation overhead.
- Implementing an O(1) bump allocator to bypass standard heap fragmentation.
- The mechanics of Lexing and Parsing in modern, performance-oriented C++17.
