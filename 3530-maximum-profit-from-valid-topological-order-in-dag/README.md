<h2><a href="https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag">3826. Maximum Profit from Valid Topological Order in DAG</a></h2><h3>Hard</h3><hr><p>You are given a <strong>Directed Acyclic Graph (DAG)</strong> with <code>n</code> nodes labeled from <code>0</code> to <code>n - 1</code>, represented by a 2D array <code>edges</code>, where <code>edges[i] = [u<sub>i</sub>, v<sub>i</sub>]</code> indicates a directed edge from node <code>u<sub>i</sub></code> to <code>v<sub>i</sub></code>. Each node has an associated <strong>score</strong> given in an array <code>score</code>, where <code>score[i]</code> represents the score of node <code>i</code>.</p>

<p>You must process the nodes in a <strong>valid topological order</strong>. Each node is assigned a <strong>1-based position</strong> in the processing order.</p>

<p>The <strong>profit</strong> is calculated by summing up the product of each node&#39;s score and its position in the ordering.</p>

<p>Return the <strong>maximum </strong>possible profit achievable with an optimal topological order.</p>

<p>A <strong>topological order</strong> of a DAG is a linear ordering of its nodes such that for every directed edge <code>u &rarr; v</code>, node <code>u</code> comes before <code>v</code> in the ordering.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">n = 2, edges = [[0,1]], score = [2,3]</span></p>

<p><strong>Output:</strong> <span class="example-io">8</span></p>

<p><strong>Explanation:</strong></p>

<p><img src="https://assets.leetcode.com/uploads/2025/03/10/screenshot-2025-03-11-at-021131.png" style="width: 200px; height: 89px;" /></p>

<p>Node 1 depends on node 0, so a valid order is <code>[0, 1]</code>.</p>

<table style="border: 1px solid black;">
	<thead>
		<tr>
			<th style="border: 1px solid black;">Node</th>
			<th style="border: 1px solid black;">Processing Order</th>
			<th style="border: 1px solid black;">Score</th>
			<th style="border: 1px solid black;">Multiplier</th>
			<th style="border: 1px solid black;">Profit Calculation</th>
		</tr>
	</thead>
	<tbody>
		<tr>
			<td style="border: 1px solid black;">0</td>
			<td style="border: 1px solid black;">1st</td>
			<td style="border: 1px solid black;">2</td>
			<td style="border: 1px solid black;">1</td>
			<td style="border: 1px solid black;">2 &times; 1 = 2</td>
		</tr>
		<tr>
			<td style="border: 1px solid black;">1</td>
			<td style="border: 1px solid black;">2nd</td>
			<td style="border: 1px solid black;">3</td>
			<td style="border: 1px solid black;">2</td>
			<td style="border: 1px solid black;">3 &times; 2 = 6</td>
		</tr>
	</tbody>
</table>

<p>The maximum total profit achievable over all valid topological orders is <code>2 + 6 = 8</code>.</p>
</div>

<p><strong class="example">Example 2:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">n = 3, edges = [[0,1],[0,2]], score = [1,6,3]</span></p>

<p><strong>Output:</strong> <span class="example-io">25</span></p>

<p><strong>Explanation:</strong></p>

<p><img alt="" src="https://assets.leetcode.com/uploads/2025/03/10/screenshot-2025-03-11-at-023558.png" style="width: 200px; height: 124px;" /></p>

<p>Nodes 1 and 2 depend on node 0, so the most optimal valid order is <code>[0, 2, 1]</code>.</p>

<table data-end="1197" data-start="851" node="[object Object]" style="border: 1px solid black;">
	<thead data-end="920" data-start="851">
		<tr data-end="920" data-start="851">
			<th data-end="858" data-start="851" style="border: 1px solid black;">Node</th>
			<th data-end="877" data-start="858" style="border: 1px solid black;">Processing Order</th>
			<th data-end="885" data-start="877" style="border: 1px solid black;">Score</th>
			<th data-end="898" data-start="885" style="border: 1px solid black;">Multiplier</th>
			<th data-end="920" data-start="898" style="border: 1px solid black;">Profit Calculation</th>
		</tr>
	</thead>
	<tbody data-end="1197" data-start="991">
		<tr data-end="1059" data-start="991">
			<td style="border: 1px solid black;">0</td>
			<td style="border: 1px solid black;">1st</td>
			<td style="border: 1px solid black;">1</td>
			<td style="border: 1px solid black;">1</td>
			<td style="border: 1px solid black;">1 &times; 1 = 1</td>
		</tr>
		<tr data-end="1128" data-start="1060">
			<td style="border: 1px solid black;">2</td>
			<td style="border: 1px solid black;">2nd</td>
			<td style="border: 1px solid black;">3</td>
			<td style="border: 1px solid black;">2</td>
			<td style="border: 1px solid black;">3 &times; 2 = 6</td>
		</tr>
		<tr data-end="1197" data-start="1129">
			<td style="border: 1px solid black;">1</td>
			<td style="border: 1px solid black;">3rd</td>
			<td style="border: 1px solid black;">6</td>
			<td style="border: 1px solid black;">3</td>
			<td style="border: 1px solid black;">6 &times; 3 = 18</td>
		</tr>
	</tbody>
</table>

<p>The maximum total profit achievable over all valid topological orders is <code>1 + 6 + 18 = 25</code>.</p>
</div>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= n == score.length &lt;= 22</code></li>
	<li><code>1 &lt;= score[i] &lt;= 10<sup>5</sup></code></li>
	<li><code>0 &lt;= edges.length &lt;= n * (n - 1) / 2</code></li>
	<li><code>edges[i] == [u<sub>i</sub>, v<sub>i</sub>]</code> denotes a directed edge from <code>u<sub>i</sub></code> to <code>v<sub>i</sub></code>.</li>
	<li><code>0 &lt;= u<sub>i</sub>, v<sub>i</sub> &lt; n</code></li>
	<li><code>u<sub>i</sub> != v<sub>i</sub></code></li>
	<li>The input graph is <strong>guaranteed</strong> to be a <strong>DAG</strong>.</li>
	<li>There are no duplicate edges.</li>
</ul>
# 3530. Maximum Profit from Valid Topological Order in DAG

**Difficulty:** Hard  
**Topics:** Array, Dynamic Programming, Bit Manipulation, Graph Theory, Topological Sort, Bitmask  
**LeetCode Link:** [3530. Maximum Profit from Valid Topological Order in DAG](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/)

---

## 1. Problem Description

You are given a **Directed Acyclic Graph (DAG)** with `n` nodes labeled from `0` to `n - 1`, represented by a 2D array `edges`, where `edges[i] = [u_i, v_i]` indicates a directed edge from node `u_i` to `v_i`. Each node has an associated **score** given in an array `score`, where `score[i]` represents the score of node `i`.

You must process the nodes in a **valid topological order**. Each node is assigned a **1-based position** in the processing order.

The **profit** is calculated by summing up the product of each node's score and its position in the ordering:
`Total Profit = sum(score[node] * position)`

Return the **maximum** possible profit achievable with an optimal topological order.

> **Definition:** A **topological order** of a DAG is a linear ordering of its nodes such that for every directed edge `u -> v`, node `u` comes strictly before node `v` in the ordering.

### Examples

#### Example 1
- **Input:** `n = 2`, `edges = [[0, 1]]`, `score = [2, 3]`
- **Output:** `8`
- **Explanation:** Node `1` depends on node `0`, so the only valid order is `[0, 1]`.

| Node | Processing Order | Score | Multiplier | Profit Calculation |
| :--- | :--- | :--- | :--- | :--- |
| 0 | 1st | 2 | 1 | `2 * 1 = 2` |
| 1 | 2nd | 3 | 2 | `3 * 2 = 6` |

Total Profit: `2 + 6 = 8`.

#### Example 2
- **Input:** `n = 3`, `edges = [[0, 1], [0, 2]]`, `score = [1, 6, 3]`
- **Output:** `25`
- **Explanation:** Nodes `1` and `2` depend on node `0`. Placing node `2` (smaller score) before node `1` (larger score) maximizes profit: `[0, 2, 1]`.

| Node | Processing Order | Score | Multiplier | Profit Calculation |
| :--- | :--- | :--- | :--- | :--- |
| 0 | 1st | 1 | 1 | `1 * 1 = 1` |
| 2 | 2nd | 3 | 2 | `3 * 2 = 6` |
| 1 | 3rd | 6 | 3 | `6 * 3 = 18` |

Total Profit: `1 + 6 + 18 = 25`.

---

## 2. DAG Constraints & Property Analysis

- `1 <= n == score.length <= 22`
- `1 <= score[i] <= 10^5`
- `0 <= edges.length <= n * (n - 1) / 2`
- `edges[i] == [u_i, v_i]` denotes a directed edge from `u_i` to `v_i`.
- `0 <= u_i, v_i < n`
- `u_i != v_i` (no self-loops)
- The input graph is **guaranteed to be a DAG** (no cycles).
- There are **no duplicate edges**.

### Key Takeaways from the Constraints
1. **Why `n <= 22`?** It is a strong signal for **Bitmask DP**. `2^22 = 4,194,304` states, which fits in memory (~16 MB for an `int` array) and runs within time limits in compiled languages like C++/Java.
2. **Acyclic guarantee:** At least one valid topological ordering always exists, so we never need to perform cycle detection.
3. **Disconnected graphs allowed:** `edges.length` can be `0`. If there are no edges, sorting `score` in ascending order and multiplying by `1, 2, ..., n` yields the maximum profit.
4. **No duplicate / antiparallel edges:** Between any two distinct nodes `u` and `v`, there can be at most one directed edge (having both `u -> v` and `v -> u` would form a cycle). Hence max edges = `n * (n - 1) / 2`.
5. **Overflow check:** Even if `n = 22` and all `score[i] = 10^5`, the maximum possible sum is `10^5 * (1 + 2 + ... + 22) = 10^5 * 253 = 2.53 * 10^7`, which safely fits inside a standard 32-bit signed `int` (max ~`2.14 * 10^9`).

---

## 3. Approach: Bitmask Dynamic Programming (Iterative Push DP)

### State Definition
Let `dp[mask]` represent the **maximum profit** achievable by ordering the exact subset of nodes whose corresponding bits are set to `1` in `mask`.
- Bit `i` is `1` -> node `i` has already been processed/placed.
- Bit `i` is `0` -> node `i` has not been placed yet.
- Position of the next node placed after `mask` -> `pos = popcount(mask) + 1` (1-based).

### Prerequisite Bitmask Representation
For each node `v`, store a bitmask `prereq[v]` where bit `u` is set to `1` if there is a directed edge `u -> v`:
```cpp
prereq[v] |= (1 << u);
```
A node `v` is **eligible** to be placed next from state `mask` if and only if:
1. `v` is not yet placed: `((mask >> v) & 1) == 0`
2. All prerequisites of `v` are already placed: `(mask & prereq[v]) == prereq[v]`

### Transition & Base Case
- **Base Case:** `dp[0] = 0` (0 nodes placed, 0 profit). All other states initialized to `-1` (unreachable).
- **Transition:** Iterate `mask` from `0` to `(1 << n) - 1`. Since `nextMask = mask | (1 << v)` is strictly greater than `mask`, iterating in increasing order ensures `dp[mask]` is finalized before pushing updates forward:
  ```text
  dp[nextMask] = max(dp[nextMask], dp[mask] + score[v] * (popcount(mask) + 1))
  ```
- **Answer:** `dp[(1 << n) - 1]` (all `n` nodes placed).

### C++ Implementation

```cpp
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] stores a bitmask of all nodes u that must come before v
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            prereq[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            // Next node placed will be at 1-based position: popcount(mask) + 1
            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; ++v) {
                // If v is unplaced AND all prerequisites of v are in mask
                if (((mask >> v) & 1) == 0 && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | (1 << v);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[v] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};
```

---

## 4. Complexity & Analysis (With Framed Questions)

| Metric | Value | Explanation |
| :--- | :--- | :--- |
| **Time Complexity** | `O(n * 2^n)` | There are `2^n` possible subsets (`mask`), and for each reachable mask we check up to `n` nodes. For `n = 22`, max operations ≈ `22 * 4.19 * 10^6 ≈ 9.2 * 10^7` simple bitwise checks. |
| **Space Complexity** | `O(2^n)` | The `dp` array holds `2^n` integers (`4,194,304 * 4 bytes ≈ 16 MB`). The `prereq` array takes only `O(n)` space. |

### Complexity Questions You Should Be Able to Answer
1. **Why is the time complexity `O(n * 2^n)` and not `O(n^2 * 2^n)`?**
   Because we precompute `prereq[v]` as a bitmask before the DP loop. Checking whether all prerequisites of `v` are satisfied takes `O(1)` time using `(mask & prereq[v]) == prereq[v]` instead of scanning an adjacency list in `O(n)`.
2. **What is the worst-case number of states when `n = 22`?**
   When there are no edges (`edges.length = 0`), every single one of the `2^22 = 4,194,304` masks is reachable.
3. **Why do we check `if (dp[mask] == -1) continue;`?**
   Because many masks represent invalid prefixes of a topological sort (e.g., a child node is placed without its parent). Skipping unreachable states saves significant time in dense DAGs.

---

## 5. Alternate Methods Comparison

| Approach | Methodology | Time Complexity | Space Complexity | Correct? |
| :--- | :--- | :--- | :--- | :--- |
| **Iterative Bitmask DP (Push)** | Iterate `mask` from `0` to `2^n - 1`; push valid next nodes using `prereq[v]`. | `O(n * 2^n)` | `O(2^n)` | Yes (Optimal) |
| **Top-Down Memoization (DFS + Bitmask)** | Recursively try placing every unvisited node with `indegree == 0` and decrement neighbors' in-degrees. | `O(n * 2^n)` | `O(2^n)` + recursion stack `O(n)` | Yes |
| **Greedy (Kahn's Algorithm + Min-Heap)** | Always pick the currently available node (`indegree == 0`) with the smallest `score`. | `O((V + E) log V)` | `O(V + E)` | **No** (Fails on lookahead dependencies) |
| **Brute Force Backtracking** | Generate all valid topological orderings and evaluate total profit. | `O(n!)` worst-case | `O(n)` | Yes, but **TLE** for `n > 12` |

### Why Greedy (Kahn's + Min-Heap) Fails — Counterexample
- `edges = [[1, 2], [0, 3], [1, 4], [2, 3], [1, 3]]`
- `score = [50913, 47946, 97391, 27488, 69147]`
- **Greedy order:** `[1, 0, 4, 2, 3]` -> delays node `2` (high score `97391`), which traps node `3` (tiny score `27488`) at the very end!
- **Optimal order:** `[1, 0, 2, 3, 4]` -> puts node `2` slightly earlier just to unlock node `3` so node `3` gets a smaller multiplier and node `4` (`69147`) gets the largest multiplier.

---

## 6. Frequently Asked Doubts & Answers

**Q1: Why doesn't the standard "sort by smallest score first" greedy strategy work here?**  
**A:** Because placing a node with a slightly higher score earlier can unlock a downstream node with a much *smaller* score. Greedy only optimizes the immediate next position and cannot look ahead to see which node is blocking low-score nodes from being placed earlier.

**Q2: What if a node has no incoming edges (in-degree 0)?**  
**A:** Its `prereq[v]` mask is `0`. Since `(mask & 0) == 0` is always true, node `v` is eligible from the very beginning (`mask = 0`) until it is placed.

**Q3: Why do we iterate `mask` in ascending order (`0` to `2^n - 1`)?**  
**A:** Setting a previously `0` bit to `1` (`mask | (1 << v)`) always produces a strictly larger integer (`nextMask > mask`). Therefore, when we process `mask`, every possible previous state that could transition into `mask` has already been processed.

**Q4: How can I speed up the inner loop in C++ if I hit a tight TLE?**  
**A:** Instead of looping `v` from `0` to `n - 1`, only iterate over unvisited nodes using bit manipulation:
```cpp
int unvisited = ((1 << n) - 1) ^ mask;
while (unvisited) {
    int v = __builtin_ctz(unvisited);   // index of lowest set bit
    unvisited &= (unvisited - 1);       // clear lowest set bit
    if ((mask & prereq[v]) == prereq[v]) {
        int nextMask = mask | (1 << v);
        dp[nextMask] = max(dp[nextMask], dp[mask] + score[v] * pos);
    }
}
```

---

## 7. Interview-Type Questions & Answers

**Q1: How would you identify in an interview that this is a Bitmask DP problem?**  
**A:** Two clues immediately stand out:
1. The constraint `n <= 22` is the classic threshold for `O(n * 2^n)` exponential DP.
2. The optimal choice of the next node depends on the exact *set* of nodes already placed (to know which prerequisites are satisfied and what the current 1-based position is), not on the order in which those previous nodes were placed.

**Q2: What changes if we want to reconstruct the actual optimal topological ordering, not just the max profit?**  
**A:** Maintain a `parent[mask]` array storing which node `v` was placed last to reach the optimal value of `dp[mask]`. Once `dp[(1 << n) - 1]` is computed, backtrack from `fullMask = (1 << n) - 1` by recording `v = parent[curr]` and removing bit `v` (`curr ^= (1 << v)`) until `curr == 0`, then reverse the recorded list.

**Q3: How would you handle the same problem if `n` were up to `10^5` and the graph were guaranteed to be a tree (or a forest of chains)?**  
**A:** Bitmask DP would be impossible. For general trees/chains, you can use a **merging-components / exchange argument** greedy with a priority queue ordered by average score per node in a merged block (similar to the classic "Job Scheduling with Tree Dependencies" problem).

**Q4: Why is `dp` initialized to `-1` instead of `0`?**  
**A:** Although all `score[i]` values are positive (`>= 1`), using `-1` explicitly distinguishes **unreachable/invalid topological prefixes** from valid states. Without this check, invalid prefixes could illegally push transitions into valid masks and corrupt the final answer.
