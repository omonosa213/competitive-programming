# Competitive programming in C++

**101 standalone programs** · 78 AtCoder · 22 CSES · 1 Kattis

[Browse by topic](INDEX.md) · [Read the algorithm notes](NOTES.md) · [Run the checks](check.py)

This is my collection of contest practice code. Each program reads from standard input and links to its original problem. The notes focus on the decision that makes each approach work, from choosing a DP state to deciding which candidates a search can safely discard.

## Five places to start

Problem | Key idea | Time
---|---|---
[Programming Contest](solutions/AtCoder/abc184/abc184_f-programming-contest.cpp) | Split a subset search into two sorted lists of sums | O(n · 2ⁿᐟ²)
[Max Min](solutions/AtCoder/abc247/abc247_e-max-min.cpp) | Count valid starts using the last positions of three events | O(n)
[Maximum Subarray Sum II](solutions/CSES/1644-maximum-subarray-sum-ii.cpp) | Maintain eligible prefix sums in a sliding multiset | O(n log n)
[Count Interval](solutions/AtCoder/abc233/abc233_d-count-interval.cpp) | Count earlier prefixes before inserting the current one | O(n log n)
[Increasing Subsequence](solutions/CSES/1145-increasing-subsequence.cpp) | Keep the smallest possible tail for each subsequence length | O(n log n)

For a different perspective on dynamic programming, compare [Knapsack 1](solutions/AtCoder/dp/dp_d-knapsack-1.cpp) and [Knapsack 2](solutions/AtCoder/dp/dp_e-knapsack-2.cpp). The first tracks the best value at each weight limit. The second tracks the lightest way to reach each value.

## Contest template

My [C++ starter file](template/contest.cpp) collects the helpers I keep available during practice. Its empty `main` is intentional. The solutions above keep only the parts needed for each problem.

Helper | Example in use | Detail to check before reuse
---|---|---
Fenwick tree and coordinate compression | [Increasing Subsequence II](solutions/CSES/1748-increasing-subsequence-ii.cpp) | Indices start at 1 and sums use modular arithmetic.
Rooted tree utilities | [Through Path](solutions/AtCoder/abc187/abc187_e-through-path.cpp) | The tree uses one-based vertices and defaults to root 1.
Double rolling hash | [Yet Another Sigma Problem](solutions/AtCoder/abc353/abc353_e-yet-another-sigma-problem.cpp) | Hash matches can collide. Verify exact matches when required.

The template also includes Dijkstra’s algorithm, sieves and modular arithmetic. Check the fixed array limits and modulus before using them in a new contest. The template is compiled separately and excluded from the 101 problem count.

## Run one program

Use GNU C++17 with GCC and libstdc++. Some solutions use GNU policy-based data structures. Each file has its own entry point.

```sh
g++ -std=gnu++17 -O2 solutions/AtCoder/abc247/abc247_e-max-min.cpp -o solution
printf '4 3 1\n1 3 2 1\n' | ./solution
```

Expected output is `4`. Using one-based inclusive indices, the valid intervals are [1, 2], [1, 3], [1, 4] and [2, 4].

## Verification

All 101 programs compiled with GCC 14.2 and matched 261 saved test cases in total. The local checks compare whitespace-separated tokens, with a tolerance of 1e-9 for floating-point answers in Coins and Figure Skating Judging. These results cover the available fixtures only. Online judge verdicts and performance on hidden cases are unverified.

Run `python3 check.py` from the repository root to reproduce 200 additional checks across the five featured programs. The script generates small inputs with a fixed seed and compares each program against exhaustive enumeration. It requires Python 3.9+ and g++.

## Source notes

The problem implementations come from my local practice files. Repository preparation used AI assistance to organise the archive, trim unused template code, write documentation and build the test harness. Xor Sum 4 uses the modular exponentiation helper from my template in place of the AtCoder Library call. The repository excludes local editor metadata, binaries and unfinished drafts.
