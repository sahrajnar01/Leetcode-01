# 54. Spiral Matrix (Print the Matrix in Spiral Manner)

## Problem Description (LeetCode)
Given an `m x n` matrix, return all elements of the `matrix` in **clockwise spiral order**.

### Examples
**Example 1:**
- **Input:** `matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]`
- **Output:** `[1, 2, 3, 6, 9, 8, 7, 4, 5]`

**Example 2:**
- **Input:** `matrix = [[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]]`
- **Output:** `[1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7]`

### Constraints
- `m == matrix.length`
- `n == matrix[i].length`
- `1 <= m, n <= 10` (on LeetCode) / `1 <= m, n <= 100` (on takeUforward)
- `-100 <= matrix[i][j] <= 100`

---

## Optimal Solution (Boundary Simulation)
We maintain four pointers representing the shrinking boundaries of the unvisited matrix:
- `top` (initially `0`)
- `bottom` (initially `m - 1`)
- `left` (initially `0`)
- `right` (initially `n - 1`)

In each iteration while `top <= bottom && left <= right`:
1. Traverse **Left -> Right** along `top` row, then `top++`.
2. Traverse **Top -> Bottom** along `right` column, then `right--`.
3. If `top <= bottom`, traverse **Right -> Left** along `bottom` row, then `bottom--`.
4. If `left <= right`, traverse **Bottom -> Top** along `left` column, then `left++`.

## Complexity & Analysis
- **Time Complexity:** `O(m * n)` — Every element in the `m x n` matrix is visited and added to the result array exactly once.
- **Space Complexity:**
  - **Auxiliary Space:** `O(1)` — Only four integer boundary pointers (`top`, `bottom`, `left`, `right`) and loop indices are used.
  - **Output Space:** `O(m * n)` — Required solely to store the returned vector.

### Analysis Questions Framed
1. **Why do we check `if (top <= bottom)` before traversing Right -> Left?**
   - Because `top` was incremented after the first loop (Left -> Right). If the remaining submatrix is a single horizontal row (e.g., `1 x 4`), `top` becomes greater than `bottom`. Without this check, the same row would be traversed backwards and duplicated.
2. **Why do we check `if (left <= right)` before traversing Bottom -> Top?**
   - Because `right` was decremented after the second loop (Top -> Bottom). If the remaining submatrix is a single vertical column (e.g., `4 x 1`), `left` becomes greater than `right`. Without this check, the same column would be traversed upwards and duplicated.
3. **Can we optimize the time complexity below `O(m * n)`?**
   - No. Since we must return every single element in the matrix, any valid algorithm must touch all `m * n` elements at least once, making `O(m * n)` the theoretical lower bound.

## Frequently Occurring Doubts (from takeUforward)
1. **How does the algorithm avoid revisiting elements?**
   - It uses four shrinking boundary pointers (`top`, `bottom`, `left`, `right`). As soon as a row or column is completely traversed, its corresponding boundary moves inward by `1` (`top++`, `right--`, `bottom--`, `left++`). Because subsequent loops strictly stay within `[top, bottom]` and `[left, right]` (with extra boundary guards before the 3rd and 4th passes), previously visited cells are permanently excluded from future iterations.
2. **How do I handle the center element in an odd-dimensional matrix?**
   - In an odd-dimensional square matrix (e.g., `3 x 3`), the pointers eventually converge so that `top == bottom` and `left == right`, pointing directly at the center element.
     - The loop enters because `top <= bottom && left <= right` is true.
     - The Left -> Right pass reads `matrix[top][left]` (the center element) and increments `top++`.
     - Now `top > bottom`, so the remaining three loops (Top -> Bottom, Right -> Left, Bottom -> Top) are completely skipped. The center element is added exactly once.

## Interview Follow-up Questions (from takeUforward)
1. **How would you handle a sparse matrix?**
   - A sparse matrix contains mostly zeros (or empty values).
     - If the goal is still to return the full `m * n` spiral array, boundary simulation still runs in `O(m * n)` time.
     - If the goal is to store/traverse only non-zero elements efficiently without scanning empty space:
       - Store only non-zero entries as `(row, col, val)` tuples.
       - Compute each entry's spiral layer using `layer = min(row, col, m - 1 - row, n - 1 - col)`.
       - Compute its relative position along the perimeter of that layer based on which of the four edges it lies on (top, right, bottom, or left).
       - Sort the non-zero entries by `(layer, perimeter_order)`.
     - **Complexity:** `O(k log k)` time and `O(k)` space, where `k` is the number of non-zero elements (`k << m * n`).
2. **How would you modify the algorithm for counterclockwise spiral traversal?**
   - Reverse the traversal order of the four sides inside the `while (top <= bottom && left <= right)` loop:
     - Top -> Bottom along `left` column, then `left++`.
     - Left -> Right along `bottom` row, then `bottom--`.
     - If `left <= right`: Bottom -> Top along `right` column, then `right--`.
     - If `top <= bottom`: Right -> Left along `top` row, then `top++`.
   - Time complexity remains `O(m * n)` and auxiliary space remains `O(1)`.

## Alternate Methods Comparison
| Approach | Methodology | Time Complexity | Auxiliary Space | Pros / Cons |
| :--- | :--- | :--- | :--- | :--- |
| **1. Boundary Simulation (Optimal)** | Shrink 4 boundary pointers (`top`, `bottom`, `left`, `right`) after each edge traversal with inline bound checks. | `O(m * n)` | `O(1)` | Cleanest, zero extra memory, easiest to implement in interviews. |
| **2. Direction Vectors + Visited Matrix** | Maintain direction arrays `dr = [0, 1, 0, -1]`, `dc = [1, 0, -1, 0]` and a `m x n` boolean `visited` matrix. Turn clockwise `(dir + 1) % 4` when hitting a wall or a visited cell. | `O(m * n)` | `O(m * n)` | Intuitive simulation, but wastes `O(m * n)` extra space for `visited`. |
| **3. Recursive Layer Peeling** | Process the outer ring `(top, bottom, left, right)` and recursively call the function for `(top + 1, bottom - 1, left + 1, right - 1)` until boundaries cross. | `O(m * n)` | `O(min(m, n))` (call stack) | Conceptually neat, but uses recursion stack space unnecessarily compared to iteration. |
