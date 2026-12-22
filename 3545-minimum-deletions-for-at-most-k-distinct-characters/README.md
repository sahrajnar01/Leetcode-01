<h2><a href="https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters">3871. Minimum Deletions for At Most K Distinct Characters</a></h2><h3>Easy</h3><hr><p>You are given a string <code>s</code> consisting of lowercase English letters, and an integer <code>k</code>.</p>

<p>Your task is to delete some (possibly none) of the characters in the string so that the number of <strong>distinct</strong> characters in the resulting string is <strong>at most</strong> <code>k</code>.</p>

<p>Return the <strong>minimum</strong> number of deletions required to achieve this.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">s = &quot;abc&quot;, k = 2</span></p>

<p><strong>Output:</strong> <span class="example-io">1</span></p>

<p><strong>Explanation:</strong></p>

<ul>
	<li><code>s</code> has three distinct characters: <code>&#39;a&#39;</code>, <code>&#39;b&#39;</code> and <code>&#39;c&#39;</code>, each with a frequency of 1.</li>
	<li>Since we can have at most <code>k = 2</code> distinct characters, remove all occurrences of any one character from the string.</li>
	<li>For example, removing all occurrences of <code>&#39;c&#39;</code> results in at most <code>k</code> distinct characters. Thus, the answer is 1.</li>
</ul>
</div>

<p><strong class="example">Example 2:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">s = &quot;aabb&quot;, k = 2</span></p>

<p><strong>Output:</strong> <span class="example-io">0</span></p>

<p><strong>Explanation:</strong></p>

<ul>
	<li><code>s</code> has two distinct characters (<code>&#39;a&#39;</code> and <code>&#39;b&#39;</code>) with frequencies of 2 and 2, respectively.</li>
	<li>Since we can have at most <code>k = 2</code> distinct characters, no deletions are required. Thus, the answer is 0.</li>
</ul>
</div>

<p><strong class="example">Example 3:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">s = &quot;yyyzz&quot;, k = 1</span></p>

<p><strong>Output:</strong> <span class="example-io">2</span></p>

<p><strong>Explanation:</strong></p>

<ul>
	<li><code>s</code> has two distinct characters (<code>&#39;y&#39;</code> and <code>&#39;z&#39;</code>) with frequencies of 3 and 2, respectively.</li>
	<li>Since we can have at most <code>k = 1</code> distinct character, remove all occurrences of any one character from the string.</li>
	<li>Removing all <code>&#39;z&#39;</code> results in at most <code>k</code> distinct characters. Thus, the answer is 2.</li>
</ul>
</div>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= s.length &lt;= 16</code></li>
	<li><code>1 &lt;= k &lt;= 16</code></li>
	<li><code>s</code> consists only of lowercase English letters.</li>
</ul>

<p> </p>

# 3545. Minimum Deletions for At Most K Distinct Characters

## Problem Description

You are given a string `s` consisting of lowercase English letters, and an integer `k`.

Your task is to delete some (possibly none) of the characters in the string so that the number of **distinct** characters in the resulting string is **at most** `k`.

Return the **minimum** number of deletions required to achieve this.

### Examples

**Example 1:**
- **Input:** `s = "abc", k = 2`
- **Output:** `1`
- **Explanation:** `s` has three distinct characters: `'a'`, `'b'`, and `'c'`, each with frequency `1`. Since we can have at most `k = 2` distinct characters, remove all occurrences of any one character (e.g., `'c'`), resulting in `1` deletion.

**Example 2:**
- **Input:** `s = "aabb", k = 2`
- **Output:** `0`
- **Explanation:** `s` has two distinct characters (`'a'` and `'b'`). Since `2 <= k`, no deletions are required.

**Example 3:**
- **Input:** `s = "yyyzz", k = 1`
- **Output:** `2`
- **Explanation:** `s` has two distinct characters: `'y'` (frequency `3`) and `'z'` (frequency `2`). Removing all occurrences of `'z'` leaves `1` distinct character with `2` deletions.

### Constraints
- `1 <= s.length <= 16`
- `1 <= k <= 16`
- `s` consists only of lowercase English letters.

---

## Core Idea (Greedy)

Deleting *some* occurrences of a character does not reduce the number of distinct characters unless you delete **all** occurrences of it. Therefore, to minimize deletions while keeping at most `k` distinct characters:
1. Count the frequency of every character in `s`.
2. Let `u` be the number of distinct characters. If `u <= k`, return `0`.
3. Otherwise, we must eliminate exactly `d = u - k` distinct characters.
4. Greedily delete the `d` characters with the **smallest frequencies** and sum their counts.

---

## Complexity & Analysis

Let `n = s.length`, `u` = number of distinct characters in `s`, and `Sigma = 26` (lowercase English alphabet).

### Primary Approach: Frequency Array + Sort
- **Time Complexity:** `O(n + Sigma * log(Sigma))`, which simplifies to **`O(n)`** because `Sigma = 26` is constant (`26 * log2(26) ~= 122`).
- **Space Complexity:** **`O(Sigma)` = `O(1)`** extra space to store the `freq[26]` array and non-zero counts.

### Comparison of All Approaches

| Approach | Methodology | Time Complexity | Space Complexity | Best When |
| :--- | :--- | :--- | :--- | :--- |
| **Frequency Array + Sort** | Count in `freq[26]`, collect non-zero counts, sort ascending, sum first `u - k` counts. | `O(n + Sigma * log(Sigma))` = `O(n)` | `O(Sigma)` = `O(1)` | Fixed small alphabet (cleanest & fastest in practice). |
| **Min-Heap (`priority_queue`)** | Push all non-zero frequencies into a min-heap; pop and sum the smallest `u - k` elements. | `O(n + u * log(u))` = `O(n)` | `O(u)` = `O(1)` | Streaming data or when `u - k` is much smaller than `u`. |
| **Max-Heap of size `d` (`u - k`)** | Keep the `d` smallest frequencies in a max-heap of size `d`; evict larger ones and sum remaining. | `O(n + u * log(d))` | `O(d)` | Large alphabet where `d = u - k` is small. |
| **Bucket / Counting Sort** | Create `buckets[n + 1]` counting how many characters have each frequency `f`; sweep `f` from `1` to `n` until `u - k` characters are removed. | `O(n)` strictly | `O(n)` | Very large alphabet AND large `n` (avoids any log factor). |
| **Bitmask Subset Brute Force** | Enumerate all subsets of distinct characters of size `<= k` and pick the maximum kept frequency sum. | `O(n + 2^u * u)` | `O(u)` | Only educational; viable solely because constraints are tiny (`n <= 16`). |

---

## Frequently Asked Doubts

1. **Can we delete a character only partially instead of all its occurrences?**
   No. Deleting 1 out of 3 `'a'`s leaves 2 `'a'`s, so `'a'` still counts as a distinct character. Partial deletions waste moves without reducing `distinct`.

2. **Why isn't sorting considered `O(n log n)` here?**
   We are NOT sorting the string `s` of length `n`. We are sorting at most `26` character frequencies. Even if `n` were `1,000,000`, the sorted list has at most `26` elements, so `26 * log(26)` is strictly `O(1)`.

3. **What if there is a tie in frequencies (e.g., `"aabbcc"`, `k = 2`)?**
   It does not matter which tied character is deleted. All tied characters have the same frequency, so deleting any one of them adds the exact same cost to the total deletions.

4. **Do we need to handle `k >= distinct` or `k == 0`?**
   - If `k >= distinct`, `d = distinct - k <= 0`, so we immediately return `0`.
   - Under constraints `1 <= k <= 16`, `k == 0` won't occur, though our `d = distinct - k` logic naturally handles `k == 0` by returning `n` (all characters deleted).

5. **Is a Min-Heap better than Sorting here?**
   For `Sigma = 26`, sorting a contiguous `vector<int>` is usually faster due to CPU cache locality and zero heap-node overhead, and the code is simpler. A heap only pulls ahead asymptotically when the alphabet is unbounded and `d` is much smaller than `u`.

---

## Interview-Style Follow-Up Questions

### Q1. What if the input string can contain arbitrary Unicode characters instead of just lowercase English letters?
- **Change needed:** Replace the fixed `freq[26]` array with an `unordered_map<char, int>` (or `unordered_map<uint32_t, int>` for full Unicode code points).
- **Complexity impact:** Time becomes `O(n + u * log(u))` with sorting, or `O(n)` strictly using Bucket Sort (`buckets[n + 1]`). Space becomes `O(u)` (or `O(n)` for bucket sort).

### Q2. How would you achieve strict `O(n)` time if the alphabet size `Sigma` is unbounded and `n` is huge (e.g., `10^6`)?
- Use **Bucket Sort** over frequencies `1` to `n`:
  1. Count frequencies using a hash map: `O(n)`.
  2. Populate `buckets[f]++` for each frequency `f`: `O(u)`.
  3. Iterate `f` from `1` to `n`, greedily taking `take = min(buckets[f], remaining_to_remove)`, adding `take * f` to `deletions`, and decrementing `remaining_to_remove -= take`: `O(n)`.
- **Time:** `O(n)`, **Space:** `O(n)`.

### Q3. How would you solve this if the follow-up asks you to actually *return the resulting string* (not just the count) while preserving relative order?
- After finding the `k` most frequent characters to keep (using a frequency map + sort/heap), mark those `k` characters in a boolean `keep` set/array.
- Do one final pass over `s` and append every character present in `keep` to the result string.
- **Time:** `O(n + u * log(u))`, **Space:** `O(n)` for the output string.

### Q4. What if deleting each character `'a'..'z'` had a custom cost `cost[c]` instead of `1` per occurrence?
- Total cost to eliminate character `c` would be `freq[c] * cost[c]`.
- Instead of sorting by `freq[c]`, compute `elimCost[c] = freq[c] * cost[c]` for each present character, sort `elimCost` ascending, and sum the smallest `distinct - k` values.

### Q5. Prove why the greedy choice (removing the `d` least frequent characters) is optimal.
- **Exchange Argument:** Suppose an optimal solution removes some set `R` of `d` distinct characters, and there exists a character `x` in `R` and a character `y` NOT in `R` such that `freq(x) > freq(y)`. Swapping `x` out of `R` and `y` into `R` keeps the number of removed distinct characters equal to `d`, while changing total deletions by `freq(y) - freq(x) < 0`—contradicting optimality. Therefore, an optimal solution must remove the `d` characters with the smallest frequencies.
