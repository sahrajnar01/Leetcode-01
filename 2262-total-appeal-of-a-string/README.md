# 2262. Total Appeal of A String

- **Platform:** LeetCode
- **Difficulty:** Hard
- **Submission Status:** Accepted (`4 ms`, `13.93 MB` in C++ on `s = "abbca"` -> `28`, `s = "code"` -> `20`)

---

## Problem Description

The **appeal** of a string is the number of **distinct characters** found in the string.

- For example, the appeal of `"abbca"` is `3` because it has `3` distinct characters: `'a'`, `'b'`, and `'c'`.

Given a string `s`, return the **total appeal of all of its substrings**.

A **substring** is a contiguous sequence of characters within a string.

### Examples

- **Example 1:**
  - Input: `s = "abbca"`
  - Output: `28`
  - Explanation: All the substrings of `"abbca"` have the following appeals:
    - Substrings of length 1: `"a"`, `"b"`, `"b"`, `"c"`, `"a"` -> appeals `1, 1, 1, 1, 1` (sum = `5`)
    - Substrings of length 2: `"ab"`, `"bb"`, `"bc"`, `"ca"` -> appeals `2, 1, 2, 2` (sum = `7`)
    - Substrings of length 3: `"abb"`, `"bbc"`, `"bca"` -> appeals `2, 2, 3` (sum = `7`)
    - Substrings of length 4: `"abbc"`, `"bbca"` -> appeals `3, 3` (sum = `6`)
    - Substrings of length 5: `"abbca"` -> appeal `3` (sum = `3`)
    - Total Appeal = `5 + 7 + 7 + 6 + 3 = 28`
- **Example 2:**
  - Input: `s = "code"`
  - Output: `20`

### Constraints

- `1 <= s.length <= 10^5`
- `s` consists of lowercase English letters.

---

## Solution & DP Tables

### Core Idea (DP + Contribution Counting)

Instead of enumerating all `n * (n + 1) / 2` substrings, compute the sum of appeals of all substrings **ending at index `i`**, denoted `dp[i]` (compressed to a single variable `cur`).

When moving from `i - 1` to `i` with character `c = s[i]`:
- Every substring ending at `i - 1` extends by `s[i]`.
- The character `s[i]` is **newly distinct** (not already present later in the substring) for all left endpoints `l` in `[last[c] + 1, i]`.
- The count of such starting indices is `i - last[c]`.
- Transition:
  - `cur = cur + (i - last[c])`
  - `last[c] = i`
  - `ans += cur`

### C++ Implementation (Comment-Free)

```cpp
class Solution {
public:
    long long appealSum(string s) {
        long long last[26];
        for (int c = 0; c < 26; ++c) last[c] = -1;
        long long cur = 0;
        long long ans = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            cur += (i - last[c]);
            last[c] = i;
            ans += cur;
        }
        return ans;
    }
};
```

### Table 1: Upper-Triangle Substring Appeal Grid for `s = "abbca"`

Rows = start index `l`, Columns = end index `r` (value = appeal of `s[l..r]`).

| l \ r | 0 (`a`) | 1 (`b`) | 2 (`b`) | 3 (`c`) | 4 (`a`) | Row Sum |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **0 (`a`)** | 1 | 2 | 2 | 3 | 3 | 11 |
| **1 (`b`)** | - | 1 | 1 | 2 | 3 | 7 |
| **2 (`b`)** | - | - | 1 | 2 | 3 | 6 |
| **3 (`c`)** | - | - | - | 1 | 2 | 3 |
| **4 (`a`)** | - | - | - | - | 1 | 1 |
| **Col Sum (`dp[r]`)** | **1** | **3** | **4** | **8** | **12** | **28** |

### Table 2: DP State Trace for `s = "abbca"`

| Index `i` | `s[i]` | `prev = last[c]` | `delta = i - prev` | `cur` (`dp[i]` / Col Sum) | Updated `last[c]` | `ans` (Total Appeal) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 0 | `a` | -1 | 1 | 1 | `last['a'] = 0` | 1 |
| 1 | `b` | -1 | 2 | 3 | `last['b'] = 1` | 4 |
| 2 | `b` | 1 | 1 | 4 | `last['b'] = 2` | 8 |
| 3 | `c` | -1 | 4 | 8 | `last['c'] = 3` | 16 |
| 4 | `a` | 0 | 4 | 12 | `last['a'] = 4` | 28 |

---

## Alternate Methods (Structured Comparison)

| Approach | Methodology | Time Complexity | Space Complexity | Verdict |
| :--- | :--- | :--- | :--- | :--- |
| **Brute Force Enumeration** | Generate every `(l, r)` substring and count distinct characters with a frequency array/set. | `O(n^3)` (or `O(n^2)` with incremental set) | `O(1)` or `O(n)` | TLE for `n = 10^5`. |
| **1D DP + Last Occurrence (Used)** | Track `cur` = sum of appeals ending at `i`, adding `i - last[s[i]]` per step. | `O(n)` | `O(1)` (26 ints) | Optimal. |
| **Per-Character Contribution (26-Pass / Index Arrays)** | For each character `c`, sum `(pos[k] - pos[k-1]) * (n - pos[k])` across occurrences. | `O(n)` or `O(26 * n)` | `O(n)` or `O(1)` | Equivalent math; slightly more bookkeeping. |

---

## Complexity Analysis & Framed Questions

- **Time Complexity:** `O(n)` where `n = s.size()`. Initializing `last[26]` takes `O(26)` = `O(1)`, and the single loop runs `n` times with `O(1)` work per iteration.
- **Space Complexity:** `O(1)` auxiliary space (`last[26]` is fixed-size regardless of `n`).

### Framed Analytical Questions

1. **Why `long long` instead of `int`?**
   - Maximum `n = 10^5` gives `dp[i]` up to `~10^5` and `ans` up to `~10^15` (for example, all distinct characters yields `n * (n + 1) * (n + 2) / 6`, which overflows 32-bit signed `int`).
2. **Why does `last[c]` start at `-1`?**
   - For the first occurrence of `c` at index `i`, `i - (-1) = i + 1`, matching the `i + 1` substrings `s[0..i], s[1..i], ..., s[i..i]` that all gain `c`.
3. **Why can `cur` be updated with only `i - last[c]` instead of scanning all 26 letters?**
   - Characters `x != s[i]` do not change their last-seen positions at index `i`, so their contribution deltas from `i - 1` to `i` are already captured in `cur`.

---

## Frequently Asked Doubts

- **Do we miss any substring by only adding `i - last[c]`?**
  - No. Every substring `(l, r)` belongs to exactly one column `r`, and its appeal equals the sum of indicator sheets `[x in s[l..r]]` over `x in 'a'..'z'`. Summing `cur` across `i = 0..n-1` sums every cell in the upper triangle.
- **Why not batch substrings in chunks/windows?**
  - There are `n * (n + 1) / 2` substrings; even processing them in batches cannot beat `Omega(n^2)` without algebraic aggregation.
- **How does `s = "bb"` avoid double-counting `'b'`?**
  - At `i = 1`, `last['b'] = 0`, so `delta = 1 - 0 = 1`. Only substring `"b"` (index `1..1`) newly gets `'b'`; `"bb"` (index `0..1`) already counted `'b'` from index `0`.

---

## Interview-Type Questions

1. **Follow-up Variant:** How would you solve [828. Count Unique Characters of All Substrings of a Given String](https://leetcode.com/problems/count-unique-characters-of-all-substrings-of-a-given-string/) (characters appearing **exactly once** in a substring, not at least once)?
2. **Generalization:** If the alphabet size grows from `26` to `k` Unicode characters, how do `time` and `space` complexities change?
3. **Pattern Transfer:** How is this contribution-counting idea related to **Sum of Subarray Minimums** or **Sum of Subarray Ranges**?
4. **Edge Cases:** How does the algorithm behave on `s.size() == 1`, all identical characters (`"aaaa"`), and all distinct characters (`"abcd"`)?
