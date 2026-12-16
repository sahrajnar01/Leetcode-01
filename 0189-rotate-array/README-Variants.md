# LeetCode 189: Rotate Array — Study Notes & Reference

* **Problem:** [189. Rotate Array](https://leetcode.com/problems/rotate-array/)
* **Difficulty:** Medium
* **Core Topics:** Array, Math, Two Pointers
* **Language:** C++

---

## 1. Problem Overview & Constraints

Given an integer array `nums`, rotate the array to the right by `k` steps in-place (`void rotate(vector<int>& nums, int k)`), where `k` is non-negative (`0 <= k <= 10^5` and `1 <= nums.length <= 10^5`).

* **Example 1:** `nums = [1, 2, 3, 4, 5, 6, 7]`, `k = 3` → `[5, 6, 7, 1, 2, 3, 4]`
* **Example 2:** `nums = [-1, -100, 3, 99]`, `k = 2` → `[3, 99, -1, -100]`

---

## 2. Why Naive Shifting Fails

* **Out-of-bounds access:** Shifting backward with `while (m >= 0) { nums[m] = nums[m - 1]; --m; }` reads `nums[-1]` when `m == 0`, causing undefined behavior / sanitizer errors. Stop at `m > 0`.
* **Time complexity bottleneck:** Shifting `n - 1` elements `k` times takes `O(n * k)` time—up to `10^10` operations when `n` and `k` reach `10^5`, leading to Time Limit Exceeded (TLE).

---

## 3. Key Takeaways & New Concepts Learned

* **C++ Vector Function Signatures & Declarations:** Pass by non-const reference (`vector<int>&`) mutates the caller's vector in place without copying, `const vector<int>&` provides read-only access with zero copy cost, `vector<T>` (by value) creates a local copy or accepts moved ownership (`std::move`), and returning `vector<T>` leverages RVO/move semantics. Declarations (prototypes) can be separated from definitions (with optional parameter names), or methods can be defined inline or out-of-line (`ClassName::method`) inside a class.
* **Subrange & 2D In-Memory Reversal (`O(1)` Space):** Two pointers (`left < right`) swap symmetric elements in-place over any subrange `[left, right]` (such as index `4` to `n - 1`). For 2D vectors, mapping a 1D index `idx` in `[0, R * C - 1]` to `(idx / C, idx % C)` enables a full 180° reversal in-place, while swapping row vectors swaps internal vector pointers/metadata rather than copying every element individually.
* **Modular Normalization & Bounds Discipline:** Normalizing `k %= n` wraps large offsets and catches `k == 0` early, guarding `n <= 1` prevents division by zero or invalid bounds, and stopping backward shifts at `m > 0` avoids out-of-bounds (`nums[-1]`) undefined behavior.
* **Space–Time Trade-Offs:** Moving from brute-force shifting (`O(n * k)`) or auxiliary allocation (`O(n)` space) to reversal or cyclic permutations (`O(n)` time, `O(1)` extra space) highlights how slice algebra and index cycles achieve in-place efficiency.

---

## 4. Complexity Analysis & Distinctive Code Snippets by Variant

### Variant 1: Three-Reversal In-Place (`O(n)` Time | `O(1)` Auxiliary Space)
* **Time — `O(n)`:** Each of the three passes (`[0, n-1]`, `[0, k-1]`, `[k, n-1]`) swaps at most `n / 2` pairs, totaling `O(n)` element swaps and cache-friendly sequential accesses.
* **Space — `O(1)`:** Only a handful of index/swap variables are used; no extra array is allocated.

```cpp
k %= n;
if (n <= 1 || k == 0) return;

reverseRange(nums, 0, n - 1);
reverseRange(nums, 0, k - 1);
reverseRange(nums, k, n - 1);

``` cpp  for MultiDimensional Arrays.
// Subrange from index 4 to last element
reverseRange(nums, 4, n - 1);

// 2D full 180-degree reverse via virtual 1D index mapping
swap(mat[left / C][left % C], mat[right / C][right % C]);

// 2D vertical flip via vector pointer/metadata swap
swap(mat[top++], mat[bottom--]);
