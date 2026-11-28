# MicroML: Zero-GC Functional Runtime

MicroML is a high-performance compiler and interpreter built to demonstrate deterministic memory management in latency-critical environments.

Instead of relying on a traditional Garbage Collector (which introduces unpredictable latency spikes), this runtime implements a Deterministic Arena Allocator. Memory is pre-allocated and managed via O(1) bump-pointer arithmetic, making it an exploration into the core architecture required for High-Frequency Trading (HFT) and bare-metal systems.

## What this project does

MicroML implements a tightly optimized pipeline featuring:

- Allocation-free evaluation: expressions and let bindings are evaluated from a bump-pointer arena. 0 heap allocations per evaluation for arithmetic, and for let when the environment map is reused; with a fresh std::map environment there is one allocation per binding (the map node). Lexing and parsing allocate on the heap (10 to 13 allocations per parse).
- Custom recursive-descent parser: builds a typed AST from heap-allocated nodes; building the AST inside the arena is future work.
- Deterministic memory reset: memory is reclaimed by resetting the arena pointer (p99 about 20 ns, p50 below the timer resolution; see Benchmark).

## Performance

Measured numbers, with the method, are in the Benchmark section below. Evaluation from the arena performs no heap allocation; lexing and parsing do. Resetting the arena is a pointer reset (p99 about 20 ns).

## Example REPL Execution

```text
MicroML > let x = 500*2 - 100
  [Memory]   Allocated via Bump Pointer (O(1))
  [Result]   => 900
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

- Evaluating an AST from a bump-pointer arena with no heap allocation (lexing and parsing still allocate; see Benchmark).
- Implementing an O(1) bump allocator to bypass standard heap fragmentation.
- The mechanics of Lexing and Parsing in modern, performance-oriented C++17.

## Benchmark

`bench/bench_microml.cpp` times each stage with rdtsc (timer overhead subtracted) and counts heap allocations with a replaced `operator new`. -O2, one pinned core, WSL2 on a laptop CPU, 1,000,000 evaluations per measurement. Medians of 5 runs for the first expression and of 3 runs for the second.

`1 + 2 * 3` (6 tokens):

| stage | p50 | p99 | p99.9 | heap allocations per op |
|---|---|---|---|---|
| lex + parse | 234 ns | 534 ns | 1153 ns | 10 |
| evaluate + arena reset | 72 ns | 165 ns | 266 ns | 0 |
| arena reset alone | 3 ns | 22 ns | 30 ns | 0 |

`let x = 500*2 - 100` (9 tokens):

| stage | p50 | p99 | p99.9 | heap allocations per op |
|---|---|---|---|---|
| lex + parse | 364 ns | 618 ns | 1114 ns | 13 |
| evaluate + arena reset (environment reused) | 101 ns | 245 ns | 407 ns | 0 |
| evaluate + arena reset (fresh environment) | 112 ns | 225 ns | 471 ns | 1 |
| arena reset alone | 0 ns | 17 ns | 22 ns | 0 |

A p50 of 0 ns means the reset is below what the timer can resolve; read it as "a few ns at most". The one allocation with a fresh environment is the `std::map` node, not the arena. Lexing and parsing build AST nodes and a token vector on the heap, so the pipeline is not allocation-free end to end; only evaluation is. Earlier versions of this README quoted 0 ns pause times, which came from a coarse clock.

Build and run:

    g++ -std=c++17 -O2 -Ithird_party -Iinclude bench/bench_microml.cpp src/lexer.cpp src/parser.cpp src/evaluator.cpp src/allocator.cpp third_party/alloc_counter.cpp -o bench_microml
    taskset -c 3 ./bench_microml "1 + 2 * 3"
    taskset -c 3 ./bench_microml "let x = 500*2 - 100"

The timing and allocation-counting helpers in `third_party/` are copied from my lowlat-md-pipeline repo and are used only by the benchmark.
