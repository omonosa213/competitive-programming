# Algorithm notes

[Overview](README.md) · [Full index](INDEX.md)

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
