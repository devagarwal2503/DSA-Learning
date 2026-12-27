# Pattern 6: Inverted Number Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-6?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `inverted-triangle`, `iteration`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print an **inverted right-angled number triangle** containing `n` rows.

- The **first row** contains the numbers from `1` to `n` in strictly increasing order.
- Each **subsequent row** resets back to `1` and contains **one fewer number** than the previous row.
- The **last row** contains only `1`.
- All rows are left-aligned with **no leading spaces** and **no spaces between the numbers**.

### Constraints
- `1 <= n <= 10^3` (typical competitive programming constraint for `O(N^2)` output size)

### Sample Inputs & Outputs

**Example 1:**
```text
Input: n = 4
Output:
1234
123
12
1
```
*Explanation:* Row 0 prints `1` to `4`, Row 1 prints `1` to `3`, Row 2 prints `1` to `2`, and Row 3 prints `1`.

**Example 2:**
```text
Input: n = 2
Output:
12
1
```
*Explanation:* Row 0 prints `1` followed by `2`. Row 1 resets to `1` and prints only `1`.

---

## 2. Intuition & Pattern Recognition

Every 2D pattern problem can be decomposed by answering two questions:
1. **How many rows are there?** (Controls the **outer loop**)
2. **What is printed in each row, and how many items?** (Controls the **inner loop**)

### Key Observations
- **Total Rows:** There are exactly `n` rows. Using 0-based indexing, `i` runs from `0` to `n - 1`.
- **Row Length Shrinks Linearly:** Before any row is completed (`i = 0`), we need `n` numbers. After `i` rows have been completed, we leave out the `i` largest numbers from the end, leaving `n - i` numbers in the current row.
- **Column Values Reset Per Row:** Every row starts at `1` and increments by `1` up to `n - i`. If our inner loop index `j` runs from `0` to `n - i - 1`, then printing `j + 1` produces the exact sequence `1, 2, ..., n - i`.

```text
Row Index (i) | Count (n - i) | Printed Values (j + 1 for j in [0, n - i - 1])
--------------+---------------+------------------------------------------------
i = 0         | 5 - 0 = 5     | 1 2 3 4 5
i = 1         | 5 - 1 = 4     | 1 2 3 4
i = 2         | 5 - 2 = 3     | 1 2 3
i = 3         | 5 - 3 = 2     | 1 2
i = 4         | 5 - 4 = 1     | 1
```

Notice how Pattern 6 is structurally identical to **Pattern 5 (Inverted Star Triangle)**—the only difference is replacing the constant character `*` with the column-dependent value `j + 1`.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Completed Rows Count"] --> I["Inner Loop (j = 0 to n - i - 1): Resets to 0"]
    I --> P["Print j + 1 (1 to n - i)"]
    P --> I
    I -- "j == n - i" --> NL["Print newline (endl / '\\n')"]
    NL --> O
```

> [!IMPORTANT]
> **Pattern 5 + Pattern 3 Hybrid:** Keep Pattern 5's shrinking loop bounds (`j < n - i`) so each row drops the largest number, and print `j + 1` so each row resets cleanly to `1`.

---

## 3. Approaches

### Approach 1: Buffering Rows in Memory (Naive / Extra Space)

#### Thought Process
Instead of printing characters directly to standard output, one might construct each row as a `string` (or store the entire triangle in a `vector<string>`) and print it afterward. While this works and is useful if a problem asks you to *return* the pattern rather than *print* it, storing the rows consumes `O(N^2)` auxiliary memory unnecessarily when only stdout printing is required.

#### Step-by-Step Dry Run (`n = 3`)
1. Create `vector<string> rows`.
2. `i = 0`: build string `"123"`, push to `rows`.
3. `i = 1`: build string `"12"`, push to `rows`.
4. `i = 2`: build string `"1"`, push to `rows`.
5. Iterate through `rows` and print each string.

#### C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    static void pattern6Buffered(int n) {
        vector<string> rows;
        rows.reserve(n);

        for (int i = 0; i < n; i++) {
            string currentRow;
            for (int j = 0; j < n - i; j++) {
                currentRow += to_string(j + 1);
            }
            rows.push_back(currentRow);
        }

        for (const string& row : rows) {
            cout << row << '\n';
        }
    }
};
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — Total characters/numbers appended across all rows is `N * (N + 1) / 2`.
- **Space Complexity:** `O(N^2)` — Storing `N` strings of lengths `N, N - 1, ..., 1` requires `O(N^2)` memory.

---

### Approach 2: Direct Streaming with Nested Loops (Optimal)

#### Thought Process
Since we only need to display the pattern on the console, there is no reason to store any row in memory. We can stream each number directly to `cout` as we compute `j + 1` inside the inner loop, and emit a newline (`endl` or `'\n'`) as soon as the inner loop finishes.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 6 inverted number triangle dry run for n = 4](./assets/06_pattern_6_inverted_numbers.svg)

```text
Initial: n = 4

Outer i = 0 (condition 0 < 4 is true):
  Inner j = 0 (0 < 4): print 0 + 1 = 1
  Inner j = 1 (1 < 4): print 1 + 1 = 2
  Inner j = 2 (2 < 4): print 2 + 1 = 3
  Inner j = 3 (3 < 4): print 3 + 1 = 4
  Inner j = 4 (4 < 4 is false) -> exit inner loop
  Print newline -> Output so far: "1234\n"

Outer i = 1 (condition 1 < 4 is true):
  Inner j = 0 (0 < 3): print 1
  Inner j = 1 (1 < 3): print 2
  Inner j = 2 (2 < 3): print 3
  Inner j = 3 (3 < 3 is false) -> exit inner loop
  Print newline -> Output so far: "1234\n123\n"

Outer i = 2 (condition 2 < 4 is true):
  Inner j = 0 (0 < 2): print 1
  Inner j = 1 (1 < 2): print 2
  Inner j = 2 (2 < 2 is false) -> exit inner loop
  Print newline -> Output so far: "1234\n123\n12\n"

Outer i = 3 (condition 3 < 4 is true):
  Inner j = 0 (0 < 1): print 1
  Inner j = 1 (1 < 1 is false) -> exit inner loop
  Print newline -> Output so far: "1234\n123\n12\n1\n"

Outer i = 4 (4 < 4 is false) -> terminate.
```

#### C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the inverted number triangle.
    static void pattern6(int n) {
        // Process rows using indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Print numbers from 1 to n - i in the current row.
            for (int j = 0; j < n - i; j++) {
                cout << j + 1;
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }
};

int main() {
    int N = 5;
    Solution sol;
    sol.pattern6(N);
    return 0;
}
```

*(Alternative 1-based indexing: `for (int i = 1; i <= n; i++)` with `for (int j = 1; j <= n - i + 1; j++) cout << j;` produces the exact same output.)*

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — The inner loop executes `N + (N - 1) + ... + 1 = N * (N + 1) / 2` times. Treating each `cout` of an integer as `O(1)`, total time is `O(N^2)`.
- **Space Complexity:** `O(1)` — Only loop counters `i` and `j` are allocated; output is streamed directly without intermediate storage.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Buffered (`vector<string>`)** | `O(N^2)` | `O(N^2)` | Useful only if an API requires returning the grid; wastes memory for console printing. |
| **Direct Streaming (Optimal)** | `O(N^2)` | `O(1)` | Minimal memory footprint; standard interview & competitive programming approach. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Input (`n = 1`):**
   - Outer loop runs once (`i = 0`), inner loop runs once (`j = 0 < 1 - 0`), printing a single row containing `1`.
2. **Zero or Negative Input (`n <= 0`):**
   - The condition `i < n` evaluates to `false` immediately on the first check, safely printing nothing without crashing or entering an infinite loop.
3. **Off-by-One Errors in Inner Loop Bound:**
   - Writing `j <= n - i` with `j` starting at `0` will print `1` through `n - i + 1` (one extra number per row). Always match `0`-based `j` with strict inequality `j < n - i` and print `j + 1`.

> [!WARNING]
> **0-Based Inverted Upper Bound Fix (`<`, not `<=`):**
> ```diff
>   for (int i = 0; i < n; i++) {
> -     for (int j = 0; j <= n - i; j++) { // BUG: prints 1..5 on row 0 when n = 4
> +     for (int j = 0; j < n - i; j++) {  // FIX: prints 1..4 on row 0 when n = 4
>           cout << j + 1;
>       }
>       cout << endl;
>   }
> ```
4. **Accidental Spaces:**
   - The problem explicitly specifies **no spaces between numbers** (`1234`, not `1 2 3 4`). Adding `" "` in `cout` will fail strict judge output matching.
5. **`endl` vs `'\n'` Performance:**
   - For very large `n` (e.g., `n = 1000`), `endl` flushes the output buffer on every row, which can add I/O overhead. Using `'\n'` is faster in competitive programming while keeping identical output.

---

## 6. Quick Revision Summary

- **Outer Loop (`i`):** `0` to `n - 1` -> handles the `n` rows.
- **Inner Loop (`j`):** `0` to `n - i - 1` -> shrinks row length by `1` after each completed row.
- **Printed Value:** `j + 1` -> resets to `1` at the start of every row and increments by `1`.
- **Newline:** Printed once after the inner loop finishes.
- **Complexity:** `O(N^2)` time (triangular sum `N * (N + 1) / 2`), `O(1)` auxiliary space.