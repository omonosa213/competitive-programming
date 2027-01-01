# Algorithm notes

[Overview](README.md) · [Full index](INDEX.md)

## Divisor inversion

[ABC474 F · Increment All Divisors](solutions/AtCoder/abc474/abc474_f-increment-all-divisors.cpp)

Let **t** be the final common value. Choosing k adds one to every position whose index divides k. At position i, the total increase must equal `t − A[i]`. Some of that increase comes from operations on larger multiples of i.

Work downwards. Once every larger multiple has been processed, subtract its contribution. The remaining amount is exactly the number of times i must be chosen. Each count is linear in t, so requiring every count to be nonnegative gives lower bounds, upper bounds or a feasibility check independent of t.

For the array **[2, 3, 6]**, the three counts are:

| Position | Required operations | Constraint |
|---|---|---|
| 3 | t − 6 | t ≥ 6 |
| 2 | t − 3 | t ≥ 3 |
| 1 | (t − 2) − (t − 3) − (t − 6) = 7 − t | t ≤ 7 |

The smallest feasible target is 6. Choose index 2 three times and index 1 once. Every operation increments the first position, so the minimum number of operations is **6 − 2 = 4**. The loop visits each index’s multiples, giving O(n log n) time and O(n) space.

## Weighted tree diameter

[ABC222 F · Expensive Expense](solutions/AtCoder/abc222/abc222_f-expensive-expense.cpp)

Attach an extra leaf to each city with edge weight equal to its destination fee. The distance to a leaf now includes both travel and the fee. Find one diameter endpoint, traverse from it to locate the other, then traverse from the second endpoint. The last two traversals give both distance arrays.

A farthest vertex in a tree can always be found at one of the diameter endpoints. If an endpoint represents the starting city’s own fee, use the opposite endpoint to exclude that destination. Each edge is visited a constant number of times. A queue works with weighted edges here because each pair of vertices has just one simple path.


## Boundary invariant and ordered set

[ABC341 E · Alternating String](solutions/AtCoder/abc341/abc341_e-alternating-string.cpp)

Store the right endpoint of every equal adjacent pair in an ordered set. Flipping all characters in an interval preserves equality or inequality for pairs wholly inside that interval; only comparisons at L and R+1 may change. A substring is alternating exactly when the set has no element in (L, R]. Binary search in the ordered set answers this without touching the entire string. Each operation takes O(log n) time, with O(n) memory. The invariant and ordered-set algorithm were independently derived; AI helped debug the boundary indexing. The published source is reconstructed from the original practice code and the confirmed corrections. The separate [differential test](check_abc341_e.py) compares the solution against a direct simulation on 300 generated cases.

## Prefix contributions

[ABC353 E · Yet Another Sigma Problem](solutions/AtCoder/abc353/abc353_e-yet-another-sigma-problem.cpp)

Two strings sharing a prefix of length k contribute one match at each of the first k lengths. For example, `cat`, `car` and `cap` share three pairs at `c` and three more at `ca`, giving six in total. Look up each prefix’s previous frequency before incrementing it, so no string pairs with itself.

The ordered map stores pairs of rolling hashes. This takes O(L log(L + 1)) time for L characters. A hash collision can overcount matches. A trie is an exact alternative.

## Digit DP

[DP S · Digit Sum](solutions/AtCoder/dp/dp_s-digit-sum.cpp)

Two prefixes at the same position have identical valid suffixes if their digit sums have the same remainder and they have the same upper-bound restriction. The memo table therefore only needs position, remainder and a flag for whether the prefix is still equal to the bound.

Leading zeros let shorter numbers share the same state space. Subtract one at the end to exclude zero itself. For m digits and divisor d there are O(m · d) states with at most ten transitions per state.

## 1. Meet in the middle

[Programming Contest](solutions/AtCoder/abc184/abc184_f-programming-contest.cpp)

Split the items in half. Each list starts with the empty subset sum, zero. For a new item, append its value plus each sum that existed **before** this step. Freezing that loop bound prevents the same item from being selected twice.

For a fixed left sum `s`, the right side has a budget of `T - s`. The predecessor of `upper_bound` gives the largest affordable right sum. For example, with budget 7 and right sums [0, 3, 7, 9], the search stops at 9 and steps back to 7. Zero guarantees a predecessor whenever the budget is nonnegative.

Sorting and searching cost O(n · 2^(n/2)) time. The two lists occupy O(2^(n/2)) space.

## 2. Count intervals by their right endpoint

[Max Min](solutions/AtCoder/abc247/abc247_e-max-min.cpp)

A valid interval must contain both boundary values and stay within their range. At each right endpoint, remember the last out-of-range position and the last appearance of each boundary. Initialise all three positions to −1.

A start must lie strictly after the last violation and no later than the earlier of the two last appearances. This leaves exactly

```text
max(0, min(lastX, lastY) - lastViolation)
```

choices. When both boundary values coincide, the two positions update together and the formula still works. One scan takes O(n) time and O(1) working state beyond the input.

## 3. Optimise over a moving range

[Maximum Subarray Sum II](solutions/CSES/1644-maximum-subarray-sum-ii.cpp)

Write an interval sum as `prefix[right] - prefix[left]`. For lengths from a to b, the eligible left indices run from `max(0, right - b)` through `right - a`. The smallest prefix in this range gives the best sum ending at this right endpoint, even when every array element is negative.

The map tracks which index expires. The multiset tracks the minimum prefix value. Two equal prefixes can expire at different times, so erase a single iterator when an index leaves the window. Erasing by value could remove a still-valid candidate.

Time is O(n log n) and storage is O(n), including the prefix array.

## 4. Count earlier matches

[Count Interval](solutions/AtCoder/abc233/abc233_d-count-interval.cpp)

For a target sum k, each prefix equal to `prefix[right] - k` gives one valid left endpoint. Seed the frequency map with one zero for the empty prefix. Look up the answer before inserting the new prefix to avoid counting a zero-length interval when k is zero.

For [2, −2, 2] and k = 2, the first element contributes one interval and the last contributes two. Both earlier zero prefixes matter. This works with negative values because it makes no monotonicity assumption about the sums.

The ordered map gives O(n log n) time and O(n) storage.

## 5. Keep only the best tail

[Increasing Subsequence](solutions/CSES/1145-increasing-subsequence.cpp)

For each length, a smaller final value leaves at least as many options for extending a strictly increasing subsequence. The tails array stores that minimum for each achievable length.

With [3, 5, 2], the tails become [2, 5]. Those entries summarise separate subsequences, so reading the array back would give an invalid reconstruction. Its length is still the correct answer. Using `lower_bound` replaces an equal value instead of allowing duplicates to extend the length.

Binary search gives O(n log n) time and O(n) storage.
