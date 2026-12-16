# 268. Missing Number

## Problem Description

Given an array `nums` containing `n` distinct numbers in the range `[0, n]`, return *the only number in the range that is missing from the array*.

### Examples
* **Example 1:**
  * **Input:** `nums = [3, 0, 1]`
  * **Output:** `2`
  * **Explanation:** `n = 3` since there are `3` numbers, so all numbers are in the range `[0, 3]`. `2` is the missing number in the range since it does not appear in `nums`.
* **Example 2:**
  * **Input:** `nums = [0, 1]`
  * **Output:** `2`
  * **Explanation:** `n = 2` since there are `2` numbers, so all numbers are in the range `[0, 2]`. `2` is the missing number in the range since it does not appear in `nums`.
* **Example 3:**
  * **Input:** `nums = [9, 6, 4, 2, 3, 5, 7, 0, 1]`
  * **Output:** `8`
  * **Explanation:** `n = 9` since there are `9` numbers, so all numbers are in the range `[0, 9]`. `8` is the missing number in the range since it does not appear in `nums`.

### Constraints
* `n == nums.length`
* `1 <= n <= 10^4`
* `0 <= nums[i] <= n`
* All the numbers of `nums` are **unique**.

---

## Complexity and Analysis (With Questions Framed)

| Approach | Methodology | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :--- |
| **Brute Force (Linear Search)** | For each target integer `i` from `0` to `n`, scan `nums` to check if `i` exists; return the first `i` not found. | `O(n^2)` | `O(1)` |
| **Hashing / Frequency Array** | Store present elements in a hash set or boolean/count array of size `n + 1`, then iterate `0` to `n` to find the unmarked index. | `O(n)` | `O(n)` |
| **Sorting** | Sort `nums` in ascending order and check where `nums[i] != i` (or if `nums[n] == n` is absent). | `O(n log n)` | `O(1)` to `O(n)` (sort stack) |
| **Gauss's Sum Formula** | Compute expected sum `n * (n + 1) / 2` and subtract the sum of elements in `nums`. | `O(n)` | `O(1)` |
| **Bit Manipulation (XOR)** | XOR all indices/values from `0` to `n` with all elements in `nums`; identical pairs cancel out (`x ^ x = 0`), leaving the missing number. | `O(n)` | `O(1)` |

### Questions Framed on Complexity & Trade-offs
* **Why does Gauss's sum formula use `long long` in C++?** For `n` up to `10^4` (or larger constraints in interviews), `n * (n + 1) / 2` can approach or exceed 32-bit signed `int` limits if multiplied carelessly, so promoting to a wider integer type prevents signed overflow.
* **Why is XOR often preferred when integer overflow is a concern?** XOR combines values bitwise without arithmetic addition, so intermediate results stay bounded within the bit width of the input integers.
* **When might sorting or hashing still be useful?** If the problem is extended to return *all* missing numbers in a range or handle unsorted arbitrary ranges where a single mathematical invariant does not apply.

---

## Frequently Asked Doubts (takeUforward)

### Why use the sum formula instead of iterative checks?
Iterative checks (such as scanning the array for each number from `0` to `n`) take `O(n^2)` time in the worst case. The sum formula computes the expected total in constant time and finds the difference in a single pass, bringing time complexity down to `O(n)` with `O(1)` extra space.

### What happens if the missing number is `0` or `n`?
Because the valid range is inclusive `[0, n]` for an array of length `n`, both boundary values are valid answers:
* If `0` is missing (e.g., `nums = [1, 2]`, `n = 2`), the expected sum `2 * 3 / 2 = 3` minus actual sum `3` (or XOR cancellation) yields `0`.
* If `n` is missing (e.g., `nums = [0, 1]`, `n = 2`), the expected sum `3` minus actual sum `1` (or XOR cancellation) yields `2` (`n`).

---

## Interview Type Questions (takeUforward)

### How would you handle the problem if duplicates are allowed in the array?
If duplicates are allowed and more than one number can be missing from `[0, n]`, a single sum difference or single XOR pass can no longer isolate a single missing value. Instead, you can mark seen values using a boolean/visited array or hash set of size `n + 1` (or index-marking in place if mutating the array is allowed), then collect every index `i` in `[0, n]` that was never marked.

### How does the performance compare between the sum formula and XOR methods?
Both achieve `O(n)` time complexity and `O(1)` auxiliary space complexity, performing a single linear pass over `nums`. In practice, performance is nearly identical for standard arrays, though XOR avoids any risk of arithmetic sum overflow while the sum formula is often immediately intuitive to derive during an interview.
