# 213. Maximum Consecutive Ones

Given a binary array `nums`, return the maximum number of consecutive `1`s in the array. A binary array is an array that contains only `0`s and `1`s.

 IN tuf: ' ./tuf0213-maximum-consecutive-ones.cpp'
 
## Solutions & Variants
- **Base Optimal Linear Scan (C++):** [`./0485-maximum-consecutive-ones.cpp`](./0485-maximum-consecutive-ones.cpp) — Returns the maximum length of consecutive `1`s in `O(n)` time and `O(1)` space *(update the filename if your `.cpp` file uses a different name)*.
- **Follow-up 1 — Segment Indices Variant (C++):** [`./0485-max-consecutive-ones/Start-and-endIndices-of-ConsecutiveOnes.cpp`](./0485-max-consecutive-ones/Start-and-endIndices-of-ConsecutiveOnes.cpp) — Returns `pair<int, int>` (`{startIndex, endIndex}`) of the longest consecutive `1`s segment (or `{-1, -1}` if no `1` exists) in `O(n)` time and `O(1)` space.
- **Follow-up 2 — Streaming Input Variant (C++):** [`./0485-max-consecutive-ones/StreamingInputs-BitsArrivingOneAt-a-Time-Count-Counsecutive-Ones.cpp`](./0485-max-consecutive-ones/StreamingInputs-BitsArrivingOneAt-a-Time-Count-Counsecutive-Ones.cpp) — Processes bits one at a time via `nextBit(bit)` and queries the running maximum via `getMaxConsecutiveOnes()` in `O(1)` time per bit and `O(1)` total space without storing the stream.

## Examples

### Example 1
- **Input:** `nums = [1, 1, 0, 0, 1, 1, 1, 0]`
- **Output:** `3`
- **Explanation:** The maximum consecutive `1`s are present from index `4` to index `6`, amounting to `3` `1`s.

### Example 2
- **Input:** `nums = [0, 0, 0, 0, 0, 0, 0, 0]`
- **Output:** `0`
- **Explanation:** No `1`s are present in `nums`, thus we return `0`.

### Quick Check
- **Input:** `nums = [1, 0, 1, 1, 1, 0, 1, 1, 1]`
- **Answer:** `3` (two separate streaks of length `3`, so the maximum is `3`)

## Constraints
- `1 <= nums.length <= 10^5`
- `nums[i]` is either `0` or `1`.

## Key Takeaways & Complexity
- **Single-Pass Streak Tracking:** Maintain `count` (current consecutive `1`s) and `maxCount` (best streak seen so far). Increment `count` and update `maxCount` on every `1`; reset `count = 0` on every `0`.
- **Update `maxCount` Immediately on `1`s:** Updating `maxCount` inside the `nums[i] == 1` branch ensures trailing `1`s at the end of the array (where no trailing `0` follows) are never missed.
- **Time Complexity:** `O(n)`, where `n` is the length of `nums`, since each element is inspected once.
- **Space Complexity:** `O(1)` auxiliary space, using only two integer counters (`count` and `maxCount`).
- **Signed vs. Unsigned Loop Index:** Using `size_t` for `i` matches `nums.size()` and avoids signed/unsigned comparison warnings.

## Revision Notes
1. **Why `if (nums[i] == 1)` needs no extra `count` condition:** Do not restrict the `if` condition with `&& count == 1`, because `count` starts at `0` (when `nums[0] == 0`) and grows past `1` (`2, 3, ...`), which would stop counting streaks longer than `2`.
2. **Strict vs. Non-Strict Comparison (`maxCount < count` vs. `maxCount <= count`):**
   - For the **length-only** base problem, `<` and `<=` return the exact same integer length.
   - For the **indices follow-up**, `<` keeps the **first** longest segment (e.g., indices `(2, 4)` in `[1, 0, 1, 1, 1, 0, 1, 1, 1]`), whereas `<=` updates to the **last** longest segment (indices `(6, 8)`).
3. **All-Zeros Edge Case:** Starting `maxCount = 0` naturally returns `0` when `nums` has only `0`s; for the indices variant, initialize `bestStart = -1` and `bestEnd = -1` so `{-1, -1}` clearly signals that no `1`s were found.

## Frequently Occurring Doubts

### What is the time complexity, and can it be optimized further?
The time complexity of the solution is `O(n)`, where `n` is the length of the array. This is optimal because each element must be inspected at least once to determine the number of consecutive `1`s, so it cannot be optimized further without additional assumptions about the input.

### How does the algorithm handle arrays with alternating `1`s and `0`s?
The algorithm resets `count = 0` on every `0` and tracks the length of each segment of consecutive `1`s, updating `maxCount` whenever a longer streak appears. Alternating `1`s and `0`s do not affect correctness.
- **Example:** `nums = [1, 0, 1, 0, 1]` -> Output: `1`

## Interview Follow-up Questions

### How would you modify the algorithm to return the indices of the maximum segment of consecutive `1`s?
Track the starting index (`currentStart`) whenever a new streak begins (`count == 0` when seeing `1`), and update `bestStart = currentStart` and `bestEnd = i` whenever `count` exceeds `maxCount`. Return `{-1, -1}` if no `1` exists in the array.
- **Example:** `nums = [1, 1, 0, 1, 1, 1, 0]` -> Output: Indices `(3, 5)`

### How would you handle a streaming input (data arriving one bit at a time)?
Maintain two integer variables—`currentStreak` and `maxStreak`—and update them dynamically as each bit arrives (`++currentStreak` and update `maxStreak` on `1`; reset `currentStreak = 0` on `0`) without storing the full array in memory.
- **Example:** Stream: `[1, 1, 0, 1, 1, 1, 0]` -> Output after processing: `3`
