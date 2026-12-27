# Pattern 3: Right-Angled Number Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-3?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `number-pattern`, `triangle-pattern`, `loop-bounds`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a left-aligned right-angled number triangle containing `n` rows.

- Row `1` prints `1`
- Row `2` prints `12`
- Row `3` prints `123`
- ...
- Row `n` prints all integers from `1` to `n` in increasing order.

**Formatting Rules:**
- All rows must be left-aligned.
- There must be **no spaces** between numbers on the same row.
- Each row must end with a newline.

**Constraints:**
- `1 <= n <= 10^3` (typical constraint for console output; if `n == 0`, nothing is printed).

**Sample Input & Output:**

```text
Example 1:
Input: n = 4
Output:
1
12
123
1234

Example 2:
Input: n = 2
Output:
1
12
```

---

## 2. Intuition & Pattern Recognition

When solving any 2D pattern problem, break it down into **rows (outer loop)** and **columns/elements per row (inner loop)**:

1. **How many rows?** There are `n` rows in total, indexed naturally from `1` to `n`.
2. **What is in each row?** Every row starts at `1` and ends at its own row number `i`. For example, row `3` contains `1`, `2`, `3` (3 elements total).
3. **What changes between rows?** Each subsequent row extends the sequence by one number, always resetting the count back to `1`.

**Key Insight:**
Unlike Pattern 2 (where every column printed the same `*` character), Pattern 3 prints the **column index `j`** itself. Starting both the outer loop (`i`) and inner loop (`j`) at `1` aligns the loop variables directly with the row number and the printed digits, eliminating any `+ 1` offset arithmetic.

```mermaid
flowchart TD
    O["Outer Loop (i = 1 to n): Row Number & Row Limit"] --> I["Inner Loop (j = 1 to i): Resets to 1 Each Row"]
    I --> P["Print j (no spaces)"]
    P --> I
    I -- "j > i" --> NL["Print newline (endl / '\\n')"]
    NL --> O
```

> [!IMPORTANT]
> Starting both loops at `1` makes `i` play two roles at once: it counts rows (`1..n`) and sets the exact ending value for `j` (`1..i`).

---

## 3. Approaches

### Approach 1: Incremental String Building (Suboptimal Space)

#### Thought Process
Since row `i` is simply row `i - 1` with the number `i` appended to it, we can maintain a `string` accumulator `row`, append `to_string(i)` on each iteration, and print `row`.

#### Step-by-Step Dry Run (`n = 4`)

| Iteration (`i`) | Action | `row` State | Output Printed |
| :--- | :--- | :--- | :--- |
| `i = 1` | Append `"1"` | `"1"` | `1` |
| `i = 2` | Append `"2"` | `"12"` | `12` |
| `i = 3` | Append `"3"` | `"123"` | `123` |
| `i = 4` | Append `"4"` | `"1234"` | `1234` |

#### Clean Commented C++ Code

```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    static void pattern3(int n) {
        string row = "";
        for (int i = 1; i <= n; i++) {
            // Append the current row number to the previous row's string
            row += to_string(i);
            cout << row << "\n";
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern3(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — Appending and printing strings of lengths `1, 2, ..., N` takes `1 + 2 + ... + N = N * (N + 1) / 2` character operations.
- **Space Complexity:** `O(N)` (or `O(N log N)` for multi-digit `N`) — The `row` string stores up to `N` numbers in memory simultaneously.

---

### Approach 2: Direct Nested Loops (Optimal)

#### Thought Process
We do not need to store any previous row in memory. Instead, we stream each character directly to standard output:
1. **Outer loop (`i` from `1` to `n`):** Controls the current row number and sets the upper bound for that row.
2. **Inner loop (`j` from `1` to `i`):** Resets to `1` for every new row and prints `j` without spaces until `j == i`.
3. **Newline:** After the inner loop finishes, print a newline (`endl` or `'\n'`) so the next row begins on a fresh line.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 3 dry run showing 1-based row and column values](./assets/03_pattern_3_number_grid.svg)

```text
i = 1:  j = 1                  -> prints "1"    + newline
i = 2:  j = 1, 2               -> prints "12"   + newline
i = 3:  j = 1, 2, 3            -> prints "123"  + newline
i = 4:  j = 1, 2, 3, 4         -> prints "1234" + newline
```

**Detailed Trace Table (`n = 3`):**

| `i` (Outer) | `j` (Inner) | Condition `j <= i` | Output | Action After Inner Loop |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `1` | `1 <= 1` (True) | `1` | - |
| `1` | `2` | `2 <= 1` (False) | - | Print newline |
| `2` | `1` | `1 <= 2` (True) | `1` | - |
| `2` | `2` | `2 <= 2` (True) | `2` | - |
| `2` | `3` | `3 <= 2` (False) | - | Print newline |
| `3` | `1` | `1 <= 3` (True) | `1` | - |
| `3` | `2` | `2 <= 3` (True) | `2` | - |
| `3` | `3` | `3 <= 3` (True) | `3` | - |
| `3` | `4` | `4 <= 3` (False) | - | Print newline |

#### Clean Commented C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the right-angled number triangle.
    static void pattern3(int n) {
        // Outer loop: process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Inner loop: print numbers from 1 to the current row number.
            for (int j = 1; j <= i; j++) {
                cout << j;
            }
            // Move to the next line after completing the row.
            cout << endl;
        }
    }
};

int main() {
    int N = 5;
    Solution sol;
    sol.pattern3(N);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — Row `1` performs `1` print, row `2` performs `2` prints, ..., row `N` performs `N` prints. Total print operations = `1 + 2 + ... + N = N * (N + 1) / 2`, which simplifies to `O(N^2)`.
- **Space Complexity:** `O(1)` — Only two integer loop counters (`i` and `j`) are allocated; output is streamed directly without storing the pattern.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Incremental String Building** | `O(N^2)` | `O(N)` | Avoids an inner loop, but uses extra heap memory for `string` and `to_string` conversions. |
| **Direct Nested Loops (Optimal)** | `O(N^2)` | `O(1)` | Zero extra memory; cleanest and most standard approach for streaming pattern output. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Why start loops at `1` instead of `0`?**
   - Starting `i = 0` and `j = 0` would require printing `j + 1` and checking `j <= i` (or `j < i + 1`). Starting both loops at `1` directly matches "row 1 starts at 1", making the code less error-prone.
2. **Off-by-one loop condition (`<` vs `<=`):**
   - Using `i < n` instead of `i <= n` prints only `n - 1` rows. Similarly, `j < i` omits the row number `i` at the end of every row.

> [!WARNING]
> **1-Based Upper Bound Fix (`<=`, not `<`):**
> ```diff
> - for (int i = 1; i < n; i++) {     // BUG: stops at row n - 1
> -     for (int j = 1; j < i; j++) { // BUG: drops the final digit i
> + for (int i = 1; i <= n; i++) {    // FIX: includes row n
> +     for (int j = 1; j <= i; j++) {// FIX: includes digit i
>           cout << j;
>       }
>       cout << endl;
>   }
> ```
3. **`n = 0` or negative `n`:**
   - With `for (int i = 1; i <= n; i++)`, if `n <= 0`, the outer loop condition fails immediately and nothing is printed safely.
4. **Accidental spaces between numbers:**
   - Printing `cout << j << " ";` violates the problem's no-space formatting requirement (`123`, not `1 2 3`).
5. **Forgetting the newline after the inner loop:**
   - Omitting `cout << endl;` (or `cout << '\n';`) prints the entire triangle on a single line (`1121231234`).
6. **Performance with `endl` vs `'\n'`:**
   - `endl` flushes the output buffer on every row. For very large `n`, `'\n'` is faster while producing identical output.

---

## 6. Quick Revision Summary

- **Outer loop (`i`):** Runs `1` to `n` (controls row count and upper limit of each row).
- **Inner loop (`j`):** Runs `1` to `i` (resets to `1` on every row and prints `j`).
- **Newline:** Printed once right after the inner loop finishes.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.