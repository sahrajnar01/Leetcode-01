<h2><a href="https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays">3765. Minimum Cost to Divide Array Into Subarrays</a></h2><h3>Hard</h3><hr><p>You are given two integer arrays, <code>nums</code> and <code>cost</code>, of the same size, and an integer <code>k</code>.</p>

<p>You can divide <code>nums</code> into <span data-keyword="subarray-nonempty">subarrays</span>. The cost of the <code>i<sup>th</sup></code> subarray consisting of elements <code>nums[l..r]</code> is:</p>

<ul>
	<li><code>(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])</code>.</li>
</ul>

<p><strong>Note</strong> that <code>i</code> represents the order of the subarray: 1 for the first subarray, 2 for the second, and so on.</p>

<p>Return the <strong>minimum</strong> total cost possible from any valid division.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">nums = [3,1,4], cost = [4,6,6], k = 1</span></p>

<p><strong>Output:</strong> <span class="example-io">110</span></p>

<p><strong>Explanation:</strong></p>
The minimum total cost possible can be achieved by dividing <code>nums</code> into subarrays <code>[3, 1]</code> and <code>[4]</code>.

<ul>
	<li>The cost of the first subarray <code>[3,1]</code> is <code>(3 + 1 + 1 * 1) * (4 + 6) = 50</code>.</li>
	<li>The cost of the second subarray <code>[4]</code> is <code>(3 + 1 + 4 + 1 * 2) * 6 = 60</code>.</li>
</ul>
</div>

<p><strong class="example">Example 2:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">nums = [4,8,5,1,14,2,2,12,1], cost = [7,2,8,4,2,2,1,1,2], k = 7</span></p>

<p><strong>Output:</strong> 985</p>

<p><strong>Explanation:</strong></p>
The minimum total cost possible can be achieved by dividing <code>nums</code> into subarrays <code>[4, 8, 5, 1]</code>, <code>[14, 2, 2]</code>, and <code>[12, 1]</code>.

<ul>
	<li>The cost of the first subarray <code>[4, 8, 5, 1]</code> is <code>(4 + 8 + 5 + 1 + 7 * 1) * (7 + 2 + 8 + 4) = 525</code>.</li>
	<li>The cost of the second subarray <code>[14, 2, 2]</code> is <code>(4 + 8 + 5 + 1 + 14 + 2 + 2 + 7 * 2) * (2 + 2 + 1) = 250</code>.</li>
	<li>The cost of the third subarray <code>[12, 1]</code> is <code>(4 + 8 + 5 + 1 + 14 + 2 + 2 + 12 + 1 + 7 * 3) * (1 + 2) = 210</code>.</li>
</ul>
</div>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 1000</code></li>
	<li><code>cost.length == nums.length</code></li>
	<li><code>1 &lt;= nums[i], cost[i] &lt;= 1000</code></li>
	<li><code>1 &lt;= k &lt;= 1000</code></li>
</ul>

| Metric / Aspect | Approach 1: Suffix DP | Approach 2: DP + Li Chao Tree |
| :--- | :--- | :--- |
| **Core Idea** | Iterate over all split points j for each i | Rewrite the DP transition as y = m * x + c and query minimum with Li Chao Tree |
| **Time Complexity** | O(n^2) | O(n log n) |
| **Space Complexity** | O(n) | O(n) |
| **Coordinate Compression** | Not needed | Required (prefCost values can exceed n) |
| **Implementation Effort** | Low, quick to write in interviews | High, requires segment tree boilerplate |
| **Best Use Case** | When n <= 1000 (sufficient to pass) | When n scales up to 10^5 or 10^6 |


## Detailed Approach & Algorithm

### 1. Problem Formulation & State Reduction
We want to partition `nums` into contiguous subarrays so that the `i`-th subarray `nums[l..r]` contributes:

`(prefNums[r + 1] + k * i) * (prefCost[r + 1] - prefCost[l])`

A naive DP needs `(index, subarray_count)` and transitions over all previous splits, which is too slow. Working **right-to-left (suffix DP)** removes the subarray count from the state:

- Let `dp[i]` be the minimum cost to partition the suffix `nums[i..n - 1]` given the current shift offset already baked into future subarrays.
- Base case: `dp[n] = 0`.
- For a suffix starting at `i`, let `suffixCost = prefCost[n] - prefCost[i]`. Prepending a subarray `nums[i..j]` shifts every subarray in `nums[i..n - 1]` forward by `1`, contributing `k * suffixCost` to the suffix penalty while the first subarray itself contributes `prefNums[j + 1] * (prefCost[j + 1] - prefCost[i])`.

### 2. Prefix Sum Preprocessing
1. Allocate `prefNums` and `prefCost` of size `n + 1`, initialized to `0`.
2. For `idx` from `0` to `n - 1`:
   - `prefNums[idx + 1] = prefNums[idx] + nums[idx]`
   - `prefCost[idx + 1] = prefCost[idx] + cost[idx]`

### 3. Approach 1: Suffix DP — O(n^2)
1. Initialize `dp` of size `n + 1` with `INF` (`4e18`), and set `dp[n] = 0`.
2. Loop `i` from `n - 1` down to `0`:
   - Compute `suffixCost = prefCost[n] - prefCost[i]` and `splitPenalty = k * suffixCost`.
   - Loop `j` from `i` to `n - 1`:
     - Compute `firstCost = prefNums[j + 1] * (prefCost[j + 1] - prefCost[i])`.
     - Update `dp[i] = min(dp[i], firstCost + splitPenalty + dp[j + 1])`.
3. Return `dp[0]`.

### 4. Approach 2: Suffix DP + Li Chao Tree — O(n log n)
Rewrite the inner minimization over `j` by separating terms that depend on `i` from terms that depend on `j`:

`dp[i] = k * suffixCost + min_{i <= j < n} ( (-prefNums[j + 1]) * prefCost[i] + (prefNums[j + 1] * prefCost[j + 1] + dp[j + 1]) )`

Each candidate split `j` defines a line `y = m * x + c`:
- Slope `m = -prefNums[j + 1]`
- Intercept `c = prefNums[j + 1] * prefCost[j + 1] + dp[j + 1]`
- Query coordinate `x = prefCost[i]`

#### Algorithm Steps
1. **Coordinate Compression:** Copy `prefCost` into `coords`, sort it, and remove duplicates. Map any `x` to its compressed index via `lower_bound`.
2. **Initialize Structure:** Build a min-Li Chao Tree over `coords` with segment tree nodes initialized to line `(0, INF)`.
3. **Backward Transition:** Loop `i` from `n - 1` down to `0`:
   - Compute `suffixCost = prefCost[n] - prefCost[i]`.
   - Insert the line for index `i` (acting as a future split boundary `j = i`): `m = -prefNums[i + 1]`, `c = prefNums[i + 1] * prefCost[i + 1] + dp[i + 1]`.
   - Query the minimum line value at compressed index `getIdx(prefCost[i])`.
   - Set `dp[i] = query_min + k * suffixCost`.
4. Return `dp[0]`.

### 5. Correctness & Overflow Notes
- **Line insertion order:** Inserting the line using `dp[i + 1]` before querying `prefCost[i]` ensures `j = i` is included in the candidate set while keeping all inserted lines valid for earlier `i`.
- **64-bit arithmetic:** Use `long long` for prefix sums, products, and `INF` (`4e18`) to avoid overflow during additions and evaluations.
