<h2><a href="https://leetcode.com/problems/remove-duplicates-from-sorted-array/">26. Remove Duplicates from Sorted Array</a></h2><h3>Easy</h3><hr><p>You are given an integer array <code>nums</code> sorted in <strong>non-decreasing order</strong>. Let <code>k</code> be the number of distinct elements in <code>nums</code>.</p>

<p>Your task is to:</p>

<ul>
	<li>Modify <code>nums</code> <a href="https://en.wikipedia.org/wiki/In-place_algorithm" target="_blank"><strong>in-place</strong></a> so that its first <code>k</code> elements contain each distinct value exactly once, in sorted order.</li>
	<li>Return <code>k</code>.</li>
</ul>

<p>Only the first <code>k</code> elements of <code>nums</code> are checked. The remaining elements can have any value, and you do not need to change the length of the array.</p>

<p><strong>Custom Judge:</strong></p>

<p>The judge will test your solution with the following code:</p>

<pre>
int[] nums = [...]; // Input array
int[] expectedNums = [...]; // The expected answer with correct length

int k = removeDuplicates(nums); // Calls your implementation

assert k == expectedNums.length;
for (int i = 0; i &lt; k; i++) {
    assert nums[i] == expectedNums[i];
}
</pre>

<p>If all assertions pass, then your solution will be <strong>accepted</strong>.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<pre>
<strong>Input:</strong> nums = [1,1,2]
<strong>Output:</strong> 2, nums = [1,2,_]
<strong>Explanation:</strong> Your function should return k = 2, with the first two elements of nums being 1 and 2 respectively.
It does not matter what you leave beyond the returned k (hence they are underscores).
</pre>

<p><strong class="example">Example 2:</strong></p>

<pre>
<strong>Input:</strong> nums = [0,0,1,1,1,2,2,3,3,4]
<strong>Output:</strong> 5, nums = [0,1,2,3,4,_,_,_,_,_]
<strong>Explanation:</strong> Your function should return k = 5, with the first five elements of nums being 0, 1, 2, 3, and 4 respectively.
It does not matter what you leave beyond the returned k (hence they are underscores).
</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 3 * 10<sup>4</sup></code></li>
	<li><code>-100 &lt;= nums[i] &lt;= 100</code></li>
	<li><code>nums</code> is sorted in <strong>non-decreasing</strong> order.</li>
</ul>
a Hash Set ($\mathcal{O}(n)$ expected time, $\mathcal{O}(n)$ auxiliary space):**
   Maintain an `unordered_set<int> seen` while scanning with a `write` pointer. Whenever `nums[read]` is not in `seen`, insert it into `seen`, copy `nums[read]` to `nums[write]`, and increment `write`. This runs in linear expected time and preserves original order, at the cost of $\mathcal{O}(n)$ extra memory.
"""
readme_content = """# 26. Remove Duplicates from Sorted Array

## Complexity & Edge Cases

* **Time Complexity:** `O(n)`, where `n` is `nums.size()`, because the `read` pointer visits each element once in a single linear pass.
* **Space Complexity:** `O(1)` auxiliary space, since the array `nums` is modified in place without allocating extra data structures.
* **Key Edge Cases:**
  * **Single-element array** (e.g., `[5]`): The loop starts at index `1` and does not execute, immediately returning `1`.
  * **All identical elements** (e.g., `[2, 2, 2]`): No subsequent elements differ from `nums[0]`, returning `1` with `nums[0] == 2`.
  * **Already strictly increasing array** (e.g., `[1, 2, 3, 4]`): Every element is written in place, returning `n`.
  * **Negative numbers and zeros** (within `-100 <= nums[i] <= 100`): Handled identically because comparisons rely only on inequality (`!=`) between adjacent sorted elements.

---

## Frequently Occurring Doubts

### What happens to the remaining elements after placing the unique elements?
The problem specifies that the elements after the first `k` unique values (where `k` is the number of unique elements) are **irrelevant**. They do not need to be in any particular order or have specific values—nor does the vector need to be resized—because the custom judge only validates the slice `nums[0 ... k - 1]`.

---

## Interview Follow-up Questions

### How would the solution change if the array was not sorted?
If the array was unsorted, the sorted property could not be used to identify duplicates in a single `O(1)`-space pass. Instead, there are two primary trade-offs:

1. **Sort first (`O(n log n)` time, `O(1)` or `O(log n)` auxiliary space):**
   Sort the array in place (e.g., `std::sort(nums.begin(), nums.end())`), then apply the exact same two-pointer technique. Note that this does **not** preserve the original relative order of elements.
2. **Use a Hash Set (`O(n)` expected time, `O(n)` auxiliary space):**
   Maintain an `unordered_set<int> seen` while scanning with a `write` pointer. Whenever `nums[read]` is not in `seen`, insert it into `seen`, copy `nums[read]` to `nums[write]`, and increment `write`. This runs in linear expected time and preserves original order, at the cost of `O(n)` extra memory.
"""
