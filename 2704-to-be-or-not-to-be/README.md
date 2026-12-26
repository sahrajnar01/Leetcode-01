<h2><a href="https://leetcode.com/problems/to-be-or-not-to-be">2813. To Be Or Not To Be</a></h2><h3>Easy</h3><hr><p>Write a function&nbsp;<code>expect</code> that helps developers test their code. It should take in any value&nbsp;<code>val</code>&nbsp;and return an object with the following two functions.</p>

<ul>
	<li><code>toBe(val)</code>&nbsp;accepts another value and returns&nbsp;<code>true</code>&nbsp;if the two values&nbsp;<code>===</code>&nbsp;each other. If they are not equal, it should throw an error&nbsp;<code>&quot;Not Equal&quot;</code>.</li>
	<li><code>notToBe(val)</code>&nbsp;accepts another value and returns&nbsp;<code>true</code>&nbsp;if the two values&nbsp;<code>!==</code>&nbsp;each other. If they are equal, it should throw an error&nbsp;<code>&quot;Equal&quot;</code>.</li>
</ul>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<pre>
<strong>Input:</strong> func = () =&gt; expect(5).toBe(5)
<strong>Output:</strong> {&quot;value&quot;: true}
<strong>Explanation:</strong> 5 === 5 so this expression returns true.
</pre>

<p><strong class="example">Example 2:</strong></p>

<pre>
<strong>Input:</strong> func = () =&gt; expect(5).toBe(null)
<strong>Output:</strong> {&quot;error&quot;: &quot;Not Equal&quot;}
<strong>Explanation:</strong> 5 !== null so this expression throw the error &quot;Not Equal&quot;.
</pre>

<p><strong class="example">Example 3:</strong></p>

<pre>
<strong>Input:</strong> func = () =&gt; expect(5).notToBe(null)
<strong>Output:</strong> {&quot;value&quot;: true}
<strong>Explanation:</strong> 5 !== null so this expression returns true.
</pre>

# 2704. To Be Or Not To Be — Study Notes & Reference

LeetCode **30 Days of JavaScript** — Closures, strict equality (`===` / `!==`), `Object.is`, and reference identity.

> **GitHub Rendering Note:** This `README.md` intentionally avoids `$` LaTeX math delimiters so equations and comparisons render reliably on GitHub.

---

## 1. Solution Reference

```javascript
/**
 * @param {string} val
 * @return {Object}
 */
var expect = function(val) {
    return {
        toBe: function(otherVal) {
            if (val === otherVal) return true;
            throw new Error("Not Equal");
        },
        notToBe: function(otherVal) {
            if (val !== otherVal) return true;
            throw new Error("Equal");
        }
    };
};
```

---

## 2. `expect(val)` Anatomy & Roles

| Part | Code Pattern | Role & Runtime Behavior |
| :--- | :--- | :--- |
| JSDoc Comment | `/** @param {string} val ... */` | Documentation and IDE hints only; ignored at runtime. |
| Outer Factory | `var expect = function(val) { ... }` | Runs once per `expect(val)` call; captures `val` in a closure. |
| Returned Object | `return { toBe: ..., notToBe: ... }` | Exposes two assertion methods that both close over `val`. |
| `toBe(otherVal)` | `if (val === otherVal) return true; throw new Error("Not Equal");` | Strict equality check; throws `"Not Equal"` on mismatch. |
| `notToBe(otherVal)` | `if (val !== otherVal) return true; throw new Error("Equal");` | Strict inequality check; throws `"Equal"` when strictly equal. |

---

## 3. Test Harness Output Mapping

| Method Outcome | What Your Code Does | LeetCode Harness Output |
| :--- | :--- | :--- |
| Pass (`true`) | Returns `true` | `{"value": true}` |
| Fail in `toBe` | Throws `new Error("Not Equal")` | `{"error": "Not Equal"}` |
| Fail in `notToBe` | Throws `new Error("Equal")` | `{"error": "Equal"}` |

---

## 4. Strict Equality (`===` / `!==`) vs `Object.is` & References

| Case / Value Pair | `===` | `!==` | `Object.is(a, b)` | `expect(a).toBe(b)` | `expect(a).notToBe(b)` | Takeaway |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `5` and `5` | `true` | `false` | `true` | `true` | Throws `"Equal"` | Primitives compare by value, not storage slot. |
| `5` and `null` | `false` | `true` | `false` | Throws `"Not Equal"` | `true` | No type coercion under `===`. |
| `NaN` and `NaN` | `false` | `true` | `true` | Throws `"Not Equal"` | `true` | `===` is not `Object.is`; `NaN` is never `===` to itself. |
| `-0` and `+0` | `true` | `false` | `false` | `true` | Throws `"Equal"` | `===` treats signed zeros as equal; `Object.is` separates them. |
| `{}` and `{}` | `false` | `true` | `false` | Throws `"Not Equal"` | `true` | Separate object allocations have different references. |
| `obj` and `obj` (same ref) | `true` | `false` | `true` | `true` | Throws `"Equal"` | Same memory identity passes `toBe`. |
| `a` and `b` where `b = a` (array) | `true` | `false` | `true` | `true` | Throws `"Equal"` | Aliased references point to the same underlying array. |

---

## 5. Common Pitfalls & Fixes

| Mistake | Why It Fails | Fix |
| :--- | :--- | :--- |
| Returning a function instead of an object | `expect(5).toBe` is `undefined` (TypeError). | Return `{ toBe: ..., notToBe: ... }`. |
| Returning `"Not Equal"` instead of throwing | Harness expects an exception to record `{"error": ...}`. | Use `throw new Error("Not Equal")` / `throw new Error("Equal")`. |
| Assuming `{}` deep-compares keys | Object literals create distinct heap identities. | Compare same reference or use a dedicated deep-equal helper outside this spec. |
