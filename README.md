# Competitive Programming & Algorithm Design

My collection of **102 C++ contest programs** from AtCoder, CSES and Kattis, with algorithm walkthroughs and reproducible tests against brute-force solutions.

[**Problem index**](INDEX.md) &nbsp; / &nbsp; [**Algorithm notes**](NOTES.md) &nbsp; / &nbsp; [**Contest template**](template/contest.cpp) &nbsp; / &nbsp; [**Test suite**](check.py)

| [AtCoder](solutions/AtCoder) | [CSES](solutions/CSES) | [Kattis](solutions/Kattis) | Saved cases | Generated checks |
|:---:|:---:|:---:|:---:|:---:|
| **79** | **22** | **1** | **261** | **660** |

## Featured solutions

### [ABC474 F · Increment All Divisors](solutions/AtCoder/abc474/abc474_f-increment-all-divisors.cpp)

**Number theory · O(n log n)**

How do you minimise the number of operations when changing one position also changes all its divisors? I work backwards from the largest index, express each operation count in terms of a single unknown target, then intersect the bounds that keep every count nonnegative.

[Worked example](NOTES.md#divisor-inversion) · [Problem](https://atcoder.jp/contests/abc474/tasks/abc474_f) · [C++ source](solutions/AtCoder/abc474/abc474_f-increment-all-divisors.cpp)

| Solution | Key insight | Time |
|---|---|---|
| [ABC341 E · Alternating String](solutions/AtCoder/abc341/abc341_e-alternating-string.cpp) | Flipping an interval changes only boundary comparisons; track equal neighbours in an ordered set. | O(log n) per query |
| [ABC222 F · Expensive Expense](solutions/AtCoder/abc222/abc222_f-expensive-expense.cpp) | Turn each destination cost into a leaf edge. Two diameter endpoints answer all starting cities. | O(n) |
| [ABC353 E · Yet Another Sigma Problem](solutions/AtCoder/abc353/abc353_e-yet-another-sigma-problem.cpp) | Count matching prefixes with double rolling hashes instead of comparing every pair of strings. | O(L log(L + 1)) |
| [ABC184 F · Programming Contest](solutions/AtCoder/abc184/abc184_f-programming-contest.cpp) | Split the items in half and binary search the second list of subset sums. | O(n · 2<sup>n/2</sup>) |
| [DP S · Digit Sum](solutions/AtCoder/dp/dp_s-digit-sum.cpp) | Count valid integers one digit at a time, keeping only the remainder and whether the prefix still matches the upper bound. | O(m · d) |

Here L is the total number of characters, m is the number of digits and d is the divisor. [Read the reasoning and edge cases →](NOTES.md)

## Explore by technique

[Tree algorithms](INDEX.md#trees-and-graphs) · [Dynamic programming](INDEX.md#dynamic-programming) · [Data structures](INDEX.md#data-structures) · [Number theory](INDEX.md#number-theory-and-counting) · [Strings](INDEX.md#strings-and-hashing)

- **Two ways to model knapsack.** Compare [weight as the state](solutions/AtCoder/dp/dp_d-knapsack-1.cpp) with [value as the state](solutions/AtCoder/dp/dp_e-knapsack-2.cpp).
- **Two ways to use prefix sums.** Compare [counting exact matches](solutions/AtCoder/abc233/abc233_d-count-interval.cpp) with [optimising inside a moving window](solutions/CSES/1644-maximum-subarray-sum-ii.cpp).

## Contest template

My [C++ starter file](template/contest.cpp) collects the helpers I keep available during practice. Its empty `main` is intentional. The solutions above keep only the parts needed for each problem.

Helper | Example in use | Detail to check before reuse
---|---|---
Fenwick tree and coordinate compression | [Increasing Subsequence II](solutions/CSES/1748-increasing-subsequence-ii.cpp) | Indices start at 1 and sums use modular arithmetic.
Rooted tree utilities | [Through Path](solutions/AtCoder/abc187/abc187_e-through-path.cpp) | The tree uses one-based vertices and defaults to root 1.
Double rolling hash | [Yet Another Sigma Problem](solutions/AtCoder/abc353/abc353_e-yet-another-sigma-problem.cpp) | Hash matches can collide. Verify exact matches when required.

The template also includes Dijkstra’s algorithm, sieves and modular arithmetic. Check the fixed array limits and modulus before using them in a new contest. The template is compiled separately and excluded from the 102 problem count.

## Run one program

Use GNU C++17 with GCC and libstdc++. Some solutions use GNU policy-based data structures. Each file has its own entry point.

```sh
g++ -std=gnu++17 -O2 solutions/AtCoder/abc247/abc247_e-max-min.cpp -o solution
printf '4 3 1\n1 3 2 1\n' | ./solution
```

Expected output is `4`. Using one-based inclusive indices, the valid intervals are [1, 2], [1, 3], [1, 4] and [2, 4].

## Verification

The original 101 programs compiled with GCC 14.2 and matched 261 saved test cases in total. The local checks compare whitespace-separated tokens, with a tolerance of 1e-9 for floating-point answers in Coins and Figure Skating Judging. These results cover the available fixtures only. Online judge verdicts and performance on hidden cases are unverified.

Run `python3 check.py` from the repository root to reproduce 360 additional checks across nine programs, including the original five featured solutions. The script generates small inputs with a fixed seed and compares each program against a direct reference calculation. It requires Python 3.9+ and g++.

The additional ABC341 E solution was compiled and passed 300 randomized tests against a direct simulation. Run `python3 check_abc341_e.py` to reproduce them. The independently derived invariant is documented in [Algorithm notes](NOTES.md#boundary-invariant-and-ordered-set); AI assistance was limited to boundary-index debugging, source preparation and testing.

See the [review note](INDEX.md#review-note) for a counterexample found after the saved cases passed.

## Source notes

The problem implementations come from my local practice files. Repository preparation used AI assistance to organise the archive, trim unused template code, write documentation and build the test harness. Xor Sum 4 uses the modular exponentiation helper from my template in place of the AtCoder Library call. The repository excludes local editor metadata, binaries and unfinished drafts.
