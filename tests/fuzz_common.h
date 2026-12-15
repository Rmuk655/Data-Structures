// Shared driver for the differential tree fuzzers.
// Each fuzzer includes one tree implementation (built with -DDS_NO_MAIN) and
// defines a Tree adapter with insert/erase/contains/check. The driver applies
// random insert/erase/find operations to the tree and to a std::set and checks
// that both agree.
//
// Usage: ./fuzz_<tree> [ops_per_seed] [seed ...]
// Default: 200000 ops for each of the seeds 1, 2, 3 (tests/Makefile passes 100000).
#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

[[noreturn]] inline void fuzz_fail(const char *tree, unsigned seed, long op, const std::string &what)
{
    std::fprintf(stderr, "FAIL %s seed=%u op=%ld: %s\n", tree, seed, op, what.c_str());
    std::exit(1);
}

// Runs f() with std::cout redirected into a string (the trees print messages
// such as "Key not found!"; the fuzzers either discard or parse that output).
template <class F>
std::string capture_cout(F f)
{
    std::ostringstream buf;
    std::streambuf *old = std::cout.rdbuf(buf.rdbuf());
    f();
    std::cout.rdbuf(old);
    return buf.str();
}

inline std::vector<int> parse_ints(const std::string &s)
{
    std::istringstream in(s);
    std::vector<int> v;
    int x;
    while (in >> x)
    {
        v.push_back(x);
    }
    return v;
}

template <class Tree>
int fuzz_main(const char *name, int argc, char **argv)
{
    long ops = 200000;
    std::vector<unsigned> seeds = {1, 2, 3};
    if (argc > 1)
    {
        ops = std::atol(argv[1]);
    }
    if (argc > 2)
    {
        seeds.clear();
        for (int i = 2; i < argc; i++)
        {
            seeds.push_back((unsigned)std::strtoul(argv[i], nullptr, 10));
        }
    }

    const long check_every = 50;
    long total = 0;
    for (unsigned seed : seeds)
    {
        std::mt19937 rng(seed);
        Tree tree;
        std::set<int> ref;
        // Key range changes every phase: small ranges give many duplicate
        // inserts and deletes of present keys, large ranges give deep trees.
        const int ranges[] = {8, 64, 1000, 5000};
        int range = 64;
        for (long op = 0; op < ops; op++)
        {
            if (op % 20000 == 0)
            {
                range = ranges[rng() % 4];
            }
            // Bias towards insert while growing, towards erase in drain phases.
            bool drain = (op / 10000) % 4 == 3;
            int key = (int)(rng() % range);
            unsigned r = rng() % 100;
            if (r < (drain ? 25u : 50u))
            {
                tree.insert(key);
                ref.insert(key);
            }
            else if (r < 85)
            {
                tree.erase(key);
                ref.erase(key);
            }
            // Every op: the touched key must agree.
            if (tree.contains(key) != (ref.count(key) == 1))
            {
                fuzz_fail(name, seed, op, "membership of key " + std::to_string(key));
            }
            if (op % check_every == 0 || op == ops - 1)
            {
                std::string err = tree.check(ref, rng);
                if (!err.empty())
                {
                    fuzz_fail(name, seed, op, err);
                }
            }
        }
        // Drain completely, checking along the way, to exercise root collapse.
        std::vector<int> keys(ref.begin(), ref.end());
        std::shuffle(keys.begin(), keys.end(), rng);
        for (size_t i = 0; i < keys.size(); i++)
        {
            tree.erase(keys[i]);
            ref.erase(keys[i]);
            if (tree.contains(keys[i]))
            {
                fuzz_fail(name, seed, ops + (long)i, "key still present after drain erase");
            }
            std::string err = (i % 16 == 0 || ref.empty()) ? tree.check(ref, rng) : "";
            if (!err.empty())
            {
                fuzz_fail(name, seed, ops + (long)i, err);
            }
        }
        total += ops + (long)keys.size();
        std::printf("%s seed=%u ops=%ld ok\n", name, seed, ops);
    }
    std::printf("%s: %ld ops across %zu seeds, no mismatches\n", name, total, seeds.size());
    return 0;
}

inline std::string expect_seq(const std::vector<int> &got, const std::set<int> &ref, const char *what)
{
    std::vector<int> want(ref.begin(), ref.end());
    if (got != want)
    {
        return std::string(what) + " differs from std::set (size " + std::to_string(got.size()) +
               " vs " + std::to_string(want.size()) + ")";
    }
    return "";
}
