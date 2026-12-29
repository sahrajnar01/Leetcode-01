<h2><a href="https://leetcode.com/problems/set-matrix-zeroes">73. Set Matrix Zeroes</a></h2><h3>Medium</h3><hr><p>Given an <code>m x n</code> integer matrix <code>matrix</code>, if an element is <code>0</code>, set its entire row and column to <code>0</code>&#39;s.</p>

- **LeetCode:** [Set Matrix Zeroes](https://leetcode.com/problems/set-matrix-zeroes/)
- **takeUforward:** [34. Set Matrix Zeroes](https://takeuforward.org/practice/dsa/set-matrix-zeroes)
<p>You must do it <a href="https://en.wikipedia.org/wiki/In-place_algorithm" target="_blank">in place</a>.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>
<img alt="" src="https://assets.leetcode.com/uploads/2020/08/17/mat1.jpg" style="width: 450px; height: 169px;" />
<pre>
<strong>Input:</strong> matrix = [[1,1,1],[1,0,1],[1,1,1]]
<strong>Output:</strong> [[1,0,1],[0,0,0],[1,0,1]]
</pre>

<p><strong class="example">Example 2:</strong></p>
<img alt="" src="https://assets.leetcode.com/uploads/2020/08/17/mat2.jpg" style="width: 450px; height: 137px;" />
<pre>
<strong>Input:</strong> matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]
<strong>Output:</strong> [[0,0,0,0],[0,4,5,0],[0,3,1,0]]
</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>m == matrix.length</code></li>
	<li><code>n == matrix[0].length</code></li>
	<li><code>1 &lt;= m, n &lt;= 200</code></li>
	<li><code>-2<sup>31</sup> &lt;= matrix[i][j] &lt;= 2<sup>31</sup> - 1</code></li>
</ul>

<p>&nbsp;</p>
<p><strong>Follow up:</strong></p>

<ul>
	<li>A straightforward solution using <code>O(mn)</code> space is probably a bad idea.</li>
	<li>A simple improvement uses <code>O(m + n)</code> space, but still not the best solution.</li>
	<li>Could you devise a constant space solution?</li>
</ul>
---

## Approaches, Methodology, and Complexity Analysis

### 1. Optimal Approach: O(1) Extra Space (First Row & First Column Markers)

#### Methodology
1. Check whether column `0` (`firstColZero`) and row `0` (`firstRowZero`) originally contain any `0`.
2. Scan inner cells `(i = 1..m-1, j = 1..n-1)`. Whenever `matrix[i][j] == 0`, set `matrix[i][0] = 0` and `matrix[0][j] = 0`.
3. Scan inner cells `(i = 1..m-1, j = 1..n-1)` again. If `matrix[i][0] == 0 || matrix[0][j] == 0`, set `matrix[i][j] = 0`.
4. Finally, if `firstRowZero` is true, zero out row `0`; if `firstColZero` is true, zero out column `0`.

#### Complexity Questions & Answers
- **What is the time complexity?** `O(m * n)` — we traverse the matrix a constant number of times.
- **What is the auxiliary space complexity?** `O(1)` — only two boolean flags (`firstRowZero`, `firstColZero`) and loop variables are allocated; markers reuse row `0` and column `0`.
- **Does it handle `1 x n` and `n x 1` matrices?** Yes, because `m` and `n` are tracked separately and the final row/column passes run across all `n` and `m` elements.


### 2. Alternate Method A: Row & Column Marker Arrays (O(m + n) Space)

#### Methodology
1. Allocate `rowZero(m, false)` and `colZero(n, false)`.
2. Scan the entire matrix and mark `rowZero[i] = true` and `colZero[j] = true` whenever `matrix[i][j] == 0`.
3. Scan again and set `matrix[i][j] = 0` if `rowZero[i] || colZero[j]`.

#### Complexity
- **Time Complexity:** `O(m * n)`
- **Space Complexity:** `O(m + n)`

### 3. Alternate Method B: Full Copy Matrix (O(m * n) Space)

#### Methodology
1. Copy `matrix` into `copy`.
2. Iterate over `copy`; whenever `copy[i][j] == 0`, zero out row `i` and column `j` in `matrix`.

#### Complexity
- **Time Complexity:** `O(m * n)` (or `O(m * n * (m + n))` if naively looping across full rows/cols on every zero)
- **Space Complexity:** `O(m * n)`

---

## Frequently Asked Doubts & Answers (takeUforward)

- **Why can't we just set rows and columns to zero as we find a zero?**
  If you zero out a row or column while still scanning, newly placed `0`s look like original zeros and corrupt the remaining cells, causing a chain reaction that zeroes more of the matrix than intended.
- **What do we do with the `(0, 0)` cell, since it's shared by the first row and first column?**
  Use separate boolean flags (`firstRowZero` and `firstColZero` — or a single `col0` variable if `matrix[0][0]` represents row `0`) so the overlap at `(0, 0)` cannot cause ambiguity.

---

## Interview Follow-Up Questions & Answers (takeUforward)

- **Can this solution be adapted to allow modifying the matrix with `O(m + n)` extra space instead of `O(1)`?**
  Yes. Replace the in-place first-row/first-column markers with two boolean arrays (`rows[m]` and `cols[n]`), record zeros in pass 1, and apply them in pass 2. That avoids mutating row `0` and column `0` during tracking at the cost of `O(m + n)` extra memory.
- **Is this approach specific to this problem or a general strategy for similar problems?**
  It is a general in-place state-encoding pattern (using header rows/columns or boundary cells as metadata) applicable to grid problems where you must separate detection from mutation under strict `O(1)` auxiliary space constraints (for example, certain cellular-automata or board-marking tasks).
