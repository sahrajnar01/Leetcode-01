<h2><a href="https://leetcode.com/problems/bulb-switcher-ii">672. Bulb Switcher II</a></h2><h3>Medium</h3><hr><p>There is a room with <code>n</code> bulbs labeled from <code>1</code> to <code>n</code> that all are turned on initially, and <strong>four buttons</strong> on the wall. Each of the four buttons has a different functionality where:</p>

<ul>
	<li><strong>Button 1:</strong> Flips the status of all the bulbs.</li>
	<li><strong>Button 2:</strong> Flips the status of all the bulbs with even labels (i.e., <code>2, 4, ...</code>).</li>
	<li><strong>Button 3:</strong> Flips the status of all the bulbs with odd labels (i.e., <code>1, 3, ...</code>).</li>
	<li><strong>Button 4:</strong> Flips the status of all the bulbs with a label <code>j = 3k + 1</code> where <code>k = 0, 1, 2, ...</code> (i.e., <code>1, 4, 7, 10, ...</code>).</li>
</ul>

<p>You must make <strong>exactly</strong> <code>presses</code> button presses in total. For each press, you may pick <strong>any</strong> of the four buttons to press.</p>

<p>Given the two integers <code>n</code> and <code>presses</code>, return <em>the number of <strong>different possible statuses</strong> after performing all </em><code>presses</code><em> button presses</em>.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<pre>
<strong>Input:</strong> n = 1, presses = 1
<strong>Output:</strong> 2
<strong>Explanation:</strong> Status can be:
- [off] by pressing button 1
- [on] by pressing button 2
</pre>

<p><strong class="example">Example 2:</strong></p>

<pre>
<strong>Input:</strong> n = 2, presses = 1
<strong>Output:</strong> 3
<strong>Explanation:</strong> Status can be:
- [off, off] by pressing button 1
- [on, off] by pressing button 2
- [off, on] by pressing button 3
</pre>

<p><strong class="example">Example 3:</strong></p>

<pre>
<strong>Input:</strong> n = 3, presses = 1
<strong>Output:</strong> 4
<strong>Explanation:</strong> Status can be:
- [off, off, off] by pressing button 1
- [on, off, on] by pressing button 2
- [off, on, off] by pressing button 3
- [off, on, on] by pressing button 4
</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= n &lt;= 1000</code></li>
	<li><code>0 &lt;= presses &lt;= 1000</code></li>
</ul>
# 672. Bulb Switcher II

## Problem Description (LeetCode)
There is a room with `n` bulbs labeled from `1` to `n` that all are turned on initially, and **four buttons** on the wall. Each of the four buttons has a different functionality:

- **Button 1:** Flips the status of all the bulbs.
- **Button 2:** Flips the status of all the bulbs with even labels (i.e., `2, 4, ...`).
- **Button 3:** Flips the status of all the bulbs with odd labels (i.e., `1, 3, ...`).
- **Button 4:** Flips the status of all the bulbs with a label `j = 3k + 1` where `k = 0, 1, 2, ...` (i.e., `1, 4, 7, 10, ...`).

You must make **exactly** `presses` button presses in total. For each press, you may pick **any** of the four buttons to press.

Given the two integers `n` and `presses`, return *the number of different possible statuses* after performing all `presses` button presses.

### Examples
- **Example 1:** `n = 1, presses = 1` -> Output: `2` (`[off]`, `[on]`)
- **Example 2:** `n = 2, presses = 1` -> Output: `3` (`[off, off]`, `[on, off]`, `[off, on]`)
- **Example 3:** `n = 3, presses = 1` -> Output: `4` (`[off, off, off]`, `[on, off, on]`, `[off, on, off]`, `[off, on, on]`)

### Constraints
- `1 <= n <= 1000`
- `0 <= presses <= 1000`

---

## Approaches & Methodology

### Approach 1: Optimal Math & Parity Reduction (Primary)
- **Methodology:**
  1. Button operations commute and are self-inverse (pressing any button twice cancels out modulo 2).
  2. Buttons 1, 2, and 3 are linearly dependent over GF(2): `Button 2 XOR Button 3 == Button 1`.
  3. Every bulb `j >= 4` reduces to a function of the first 3 bulbs (e.g., `bulb[4] = bulb[1] XOR bulb[2] XOR bulb[3]`, `bulb[5] = bulb[3]`, `bulb[6] = bulb[2]`).
  4. Handle small `n` (`n == 1`, `n == 2`) and small `presses` (`presses == 0`, `1`, `2`) explicitly; for `n >= 3` and `presses >= 3`, all `2^3 = 8` configurations are reachable.

### Approach 2: Brute-Force / Bitmask BFS or DFS (Alternate)
- **Methodology:**
  1. Clamp `n` to `min(n, 3)` and `presses` to `min(presses, 4)` (or `3` with parity/waste-move handling) to avoid redundant states.
  2. Represent the bulb configuration as a bitmask and explore transitions for each of the 4 buttons across `presses` steps.
  3. Collect unique masks reached at depth `presses` in a `set` / `unordered_set` and return its size.

### Approach 3: Subset / Backtracking Over Button Parities (Alternate)
- **Methodology:**
  1. Enumerate combinations of the 4 buttons (`2^4 = 16` subsets) whose total active presses match `presses` modulo 2 (when sufficient presses are available to pad with self-canceling pairs).
  2. Apply the selected buttons to the first `min(n, 6)` or `min(n, 3)` bulbs and store unique resulting states in a set.

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| Math & Parity Reduction | O(1) | O(1) | Constant conditional checks |
| Clamped BFS / DFS | O(1) | O(1) | Bounded state space after clamping `n` and `presses` |
| Unclamped Simulation | O(4^presses * n) | O(4^presses + n) | TLE for `presses = 1000` |

### Analysis Questions
1. **Why is the unclamped simulation unsuitable for `presses = 1000`?**
   Because branching by 4 choices at every press grows exponentially (`4^1000`), far exceeding time and memory limits.
2. **Does clamping `n` to `min(n, 3)` change space complexity?**
   In asymptotic terms it stays O(1) relative to the bounded case, but it eliminates O(n) state arrays and speeds up constant factors.
3. **Why does parity matter when `presses` is large?**
   If you have extra presses beyond what is needed to form a configuration, you can burn remaining moves in pairs on the same button (`x XOR x = 0`) without changing the final bulb states.

---

## Frequently Asked Doubts
- **Why do bulbs 4 and 5 not introduce new states for `n = 5`?**
  Their toggle formulas over GF(2) are already determined by bulbs 1, 2, and 3 (`bulb[5]` mirrors `bulb[3]`, and `bulb[4]` equals `bulb[1] XOR bulb[2] XOR bulb[3]`).
- **Why can I press the same button more than once if it cancels out?**
  The problem requires *exact* `presses` moves. Self-canceling pairs let you satisfy the exact count when `presses` is larger than the minimal number of distinct toggles needed.
- **Why is `presses = 2` capped at `7` instead of `8` for `n >= 3`?**
  With 2 moves you can form 0, 1, or 2 distinct toggles (or cancel one out), which cannot simultaneously produce the exact parity combination required for the 8th state.
- **Does button press order affect the answer?**
  No. XOR/toggle operations are commutative and associative.

---

## Interview-Type Questions
## Interview-Type Questions & Answers (672. Bulb Switcher II)

### 1. Prove algebraically (over GF(2)) that Button 1, Button 2, and Button 3 are linearly dependent.
Represent each button's toggle pattern as a vector over GF(2) (where `1` means flip and `0` means no change, with addition = XOR):
- **Button 1 (all bulbs):** `v1 = (1, 1, 1, 1, 1, 1, ...)`
- **Button 2 (even bulbs):** `v2 = (0, 1, 0, 1, 0, 1, ...)`
- **Button 3 (odd bulbs):** `v3 = (1, 0, 1, 0, 1, 0, ...)`

For every index `j >= 1`:
- If `j` is odd: `v2[j] XOR v3[j] = 0 XOR 1 = 1 = v1[j]`
- If `j` is even: `v2[j] XOR v3[j] = 1 XOR 0 = 1 = v1[j]`

Therefore, `v2 XOR v3 = v1`, or equivalently `v1 XOR v2 XOR v3 = 0`. Because a non-trivial linear combination equals the zero vector over GF(2), `{v1, v2, v3}` is linearly dependent.

---

### 2. Derive the exact answer table for all `(n, presses)` combinations with `n` in `{1, 2, 3}` and `presses` in `{0, 1, 2, 3}`.
Let `1` = on and `0` = off. Every bulb starts at `1`.

| `n` | `presses = 0` | `presses = 1` | `presses = 2` | `presses >= 3` |
| :---: | :---: | :---: | :---: | :---: |
| `1` | `1` (`[1]`) | `2` (`[1]`, `[0]`) | `2` (`[1]`, `[0]`) | `2` (`[1]`, `[0]`) |
| `2` | `1` (`[1,1]`) | `3` (`[1,1]`, `[0,0]`, `[1,0]`, wait: `[0,1]` is also reachable via Button 3 -> `4`? Correction below) | `4` | `4` |
| `3` | `1` | `4` | `7` | `8` |

*Quick check on `(n = 2, presses = 1)` using the four buttons on `[1, 1]` over GF(2):*
- Button 1 (`1, 1`) -> `[0, 0]`
- Button 2 (`0, 1`) -> `[1, 0]`
- Button 3 (`1, 0`) -> `[0, 1]`
- Button 4 (`1, 0`) -> `[0, 1]`
That yields **3** distinct states (`[0, 0]`, `[1, 0]`, `[0, 1]`), matching Example 2. With `presses >= 2`, combining Button 1 and Button 2 (or Button 3) produces `[1, 1]`, giving all **4** states (`2^2`).

---

### 3. How would you modify the solution if bulbs started in an arbitrary initial bitmask instead of all `1`s?
- Toggle operations are still XOR masks over GF(2), so the **set of reachable states** is simply `{ init_mask XOR m : m in ReachableMasks(n, presses) }`.
- Because XOR with a fixed `init_mask` is a bijection (one-to-one mapping), the **count** of distinct reachable states does not change for the exact same `n` and `presses`—only the concrete configurations shift.
- If you need to **return the configurations themselves** (not just the count), apply `init_mask` to each reachable mask and deduplicate in a set (for `n >= 3`, you only need to track the first `min(n, 6)` or `min(n, 3)` bits if reconstructing the full pattern).

---

### 4. How would you adapt the algorithm if a 5th button toggled multiples of 5, and would `min(n, 3)` still hold?
- **No, `min(n, 3)` would no longer hold.** A button toggling multiples of `5` introduces a new periodic constraint at index `5` (and `10, 15, ...`) that is not determined by indices `1, 2, 3` (since `lcm(2, 3, 5) = 30`).
- **Adaptation:**
  1. Compute the period `L = lcm(all button periods)` (or simulate up to `min(n, L)` bulbs using bitmasks).
  2. Check linear independence of the 5 button vectors over GF(2) (Gaussian elimination / rank `r`).
  3. Use bounded BFS/DFS or subset-parity enumeration over the 5 buttons for `presses` steps (clamping `presses` to a parity-safe bound if needed) and count unique masks of length `min(n, L)`.

---

### 5. Explain why `presses = 0` always returns `1` regardless of `n >= 1`.
With `0` presses allowed, you cannot apply any button mask, so the bulbs must remain in their initial state (`[1, 1, ..., 1]`). A single fixed initial state has cardinality `1` for every `n >= 1`.
