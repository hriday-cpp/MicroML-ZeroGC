#include <cstdio>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "../include/lexer.h"
#include "../include/parser.h"
#include "../include/allocator.h"
#include "../include/evaluator.h"
#include "ll/common.hpp"
#include "ll/histogram.hpp"
#include "ll/alloc_counter.hpp"

static const void* volatile g_sink;

static std::unique_ptr<Expr> parse_once(const std::string& src, size_t& ntok) {
    Lexer lexer(src);
    std::vector<Token> tokens;
    Token t = lexer.next_token();
    while (t.type != TokenType::END_OF_FILE) {
        tokens.push_back(t);
        t = lexer.next_token();
    }
    tokens.push_back(t);
    ntok = tokens.size();
    Parser parser(tokens);
    return parser.parse();
}

static void report(const char* name, const ll::Histogram& h, double allocs) {
    double npt = ll::ns_per_tick();
    std::printf("%-30s p50 %7.0f  p99 %7.0f  p99.9 %8.0f ns | heap allocs/op: %.3f\n", name,
                h.quantile(0.5) * npt, h.quantile(0.99) * npt, h.quantile(0.999) * npt, allocs);
}

int main(int argc, char** argv) {
    std::string src = argc > 1 ? argv[1] : "1 + 2 * 3";
    const unsigned long long ovh = ll::timer_overhead_ticks();
    auto net = [&](unsigned long long d) { return d > ovh ? d - ovh : 0ULL; };

    size_t ntok = 0;
    std::unique_ptr<Expr> ast;
    ArenaAllocator arena(1048576);
    Evaluator engine(&arena);
    std::map<std::string, RuntimeVal*> env;
    RuntimeVal* r = nullptr;
    try {
        ast = parse_once(src, ntok);
        r = engine.evaluate(ast.get(), env);
    } catch (const std::exception& e) {
        std::printf("error: %s\n", e.what());
        return 1;
    }
    arena.reset();
    std::cout << "expr: " << src << " | tokens: " << ntok << " | result: " << r->value << "\n";

    const int NP = 200000, NE = 1000000;
    for (int i = 0; i < 20000; ++i) { size_t n; auto a = parse_once(src, n); g_sink = a.get(); }

    ll::Histogram hp;
    unsigned long long a0 = ll::thread_alloc_count();
    for (int i = 0; i < NP; ++i) {
        size_t n;
        unsigned long long t0 = ll::tsc_now();
        auto a = parse_once(src, n);
        unsigned long long d = ll::tsc_now() - t0;
        g_sink = a.get();
        hp.record(net(d));
    }
    double parse_allocs = double(ll::thread_alloc_count() - a0) / NP;

    for (int i = 0; i < 20000; ++i) { g_sink = engine.evaluate(ast.get(), env); arena.reset(); }

    ll::Histogram he;
    a0 = ll::thread_alloc_count();
    for (int i = 0; i < NE; ++i) {
        unsigned long long t0 = ll::tsc_now();
        RuntimeVal* v = engine.evaluate(ast.get(), env);
        arena.reset();
        unsigned long long d = ll::tsc_now() - t0;
        g_sink = v;
        he.record(net(d));
    }
    double eval_allocs = double(ll::thread_alloc_count() - a0) / NE;

    ll::Histogram hf;
    a0 = ll::thread_alloc_count();
    for (int i = 0; i < NE; ++i) {
        unsigned long long t0 = ll::tsc_now();
        {
            std::map<std::string, RuntimeVal*> fresh;
            RuntimeVal* v = engine.evaluate(ast.get(), fresh);
            arena.reset();
            g_sink = v;
        }
        unsigned long long d = ll::tsc_now() - t0;
        hf.record(net(d));
    }
    double fresh_allocs = double(ll::thread_alloc_count() - a0) / NE;

    ll::Histogram hr;
    for (int i = 0; i < NE; ++i) {
        g_sink = engine.evaluate(ast.get(), env);
        unsigned long long t0 = ll::tsc_now();
        arena.reset();
        unsigned long long d = ll::tsc_now() - t0;
        hr.record(net(d));
    }

    report("lex + parse", hp, parse_allocs);
    report("evaluate + reset (env reused)", he, eval_allocs);
    report("evaluate + reset (fresh env)", hf, fresh_allocs);
    report("arena.reset() alone", hr, 0.0);
}
