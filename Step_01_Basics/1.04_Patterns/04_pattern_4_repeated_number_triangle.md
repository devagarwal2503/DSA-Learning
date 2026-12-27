# Pattern 4: Repeated Number Right-Angled Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-4?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `triangular-numbers`, `control-flow`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a left-aligned right-angled number triangle containing `n` rows.

- Row `1` contains `1` printed `1` time (`1`).
- Row `2` contains `2` printed `2` times (`22`).
- Row `3` contains `3` printed `3` times (`333`).
- In general, row `i` contains the integer `i` repeated `i` times, with **no spaces** between the numbers.
- Each row must be printed on a new line.

### Constraints
- `1 <= n <= 1000` (typical competitive programming constraint; if `n <= 0`, nothing is printed).
- Output must be streamed directly or printed cleanly without trailing spaces.

### Sample I/O

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
1
22
333
4444
```
- **Explanation:** Row 1 has one `1`, row 2 has two `2`s, row 3 has three `3`s, and row 4 has four `4`s.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
1
22
```
- **Explanation:** Row 1 has one `1`, and row 2 has two `2`s.

**Example 3 (Minimum Valid Input):**
- **Input:** `n = 1`
- **Output:**
```text
1
```
- **Explanation:** Only the first row is printed, containing the number `1` once.

---

## 2. Intuition & Pattern Recognition

When solving any 2D grid or triangle pattern problem, break the problem down into two independent questions:
1. **How many rows are there?** -> `n` rows (controlled by outer loop `i` from `1` to `n`).
2. **What happens inside row `i`?** -> Both the **value to print** and the **number of repetitions** depend solely on the current row number `i`.

### Key Insight: Pattern 3 vs. Pattern 4
- In **Pattern 3**, each row prints the **column counter `j`** (`1`, `12`, `123`, `1234`). The value changes across columns.
- In **Pattern 4**, each row prints the **row counter `i`** (`1`, `22`, `333`, `4444`). The value stays **constant** across the entire row, while `j` only acts as a repetition counter.

```mermaid
flowchart TD
    O["Outer Loop (i = 1 to n): Sets Row Value i & Copy Count i"] --> I["Inner Loop (j = 1 to i): Counts Repetitions 1..i"]
    I --> P["Print i (NOT j)"]
    P --> I
    I -- "j > i" --> NL["Print endl / '\\n'"]
    NL --> O
```

> [!IMPORTANT]
> The nested loop structure is 100% identical to Pattern 3 (`i = 1..n`, `j = 1..i`). Only the printed expression changes—from `cout << j` to `cout << i`.

```text
Row (i) | Repetitions (j = 1..i) | Value Printed | Output
--------+------------------------+---------------+-------
  i = 1 | j = 1                  | i (1)         | 1
  i = 2 | j = 1, 2               | i (2)         | 22
  i = 3 | j = 1, 2, 3            | i (3)         | 333
  i = 4 | j = 1, 2, 3, 4         | i (4)         | 4444
```

---

## 3. Approaches

### Approach 1: Row-String Buffering (Alternative)

#### Thought Process
Instead of streaming one number at a time inside an inner loop, we can build each row's string in memory by converting `i` to a string (`token = to_string(i)`), appending `token` `i` times into `row`, and printing `row` at once. While this reduces the number of `cout` calls, it allocates extra memory for the row buffer.

#### Step-by-Step Dry Run (`n = 3`)
1. `i = 1`: `token = "1"`, appended `1` time -> `row = "1"` -> prints `1`.
2. `i = 2`: `token = "2"`, appended `2` times -> `row = "22"` -> prints `22`.
3. `i = 3`: `token = "3"`, appended `3` times -> `row = "333"` -> prints `333`.

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    static void pattern4(int n) {
        for (int i = 1; i <= n; i++) {
            string token = to_string(i);
            string row;
            for (int j = 1; j <= i; j++) {
                row += token; // Repeat string token i times
            }
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern4(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` operations (`N * (N + 1) / 2` repetitions; `O(N^2 log N)` total characters written when `N` has `O(log N)` digits).
- **Space Complexity:** `O(N)` (or `O(N log N)` characters when `N >= 10`) — stores the current row string `row` in memory.

---

### Approach 2: Optimal — Direct Nested Loops (`O(1)` Space)

#### Thought Process
We do not need to store the row in memory. Stream `i` directly to standard output inside two 1-based nested loops:
1. **Outer loop (`i` from `1` to `n`):** Selects the row value `i` and determines how many copies to print.
2. **Inner loop (`j` from `1` to `i`):** Loops `i` times, printing `i` without spaces on every step.
3. **Newline:** After the inner loop finishes, emit `endl` (or `'\n'`) before advancing to row `i + 1`.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 4 dry run showing repeated row value i across columns j = 1..i](./assets/04_pattern_4_repeated_rows.svg)

**Trace Table (`n = 3`):**

| `i` (Outer) | `j` (Inner) | Condition `j <= i` | Output | Action After Inner Loop |
| :---: | :---: | :--- | :---: | :--- |
| `1` | `1` | `1 <= 1` (True) | `1` | — |
| `1` | `2` | `2 <= 1` (False) | — | Print newline |
| `2` | `1` | `1 <= 2` (True) | `2` | — |
| `2` | `2` | `2 <= 2` (True) | `2` | — |
| `2` | `3` | `3 <= 2` (False) | — | Print newline |
| `3` | `1..3` | `j <= 3` (True x3) | `333` | — |
| `3` | `4` | `4 <= 3` (False) | — | Print newline |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the repeated-number triangle.
    static void pattern4(int n) {
        // Process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Repeat the current row number once for each column.
            for (int j = 1; j <= i; j++) {
                cout << i;
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }
};

// Driver code
int main() {
    int N = 5;
    // Create an instance of the Solution class.
    Solution sol;
    sol.pattern4(N);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Rows perform `1 + 2 + ... + N = N * (N + 1) / 2` print operations.
- **Space Complexity:** `O(1)` — Only loop counters `i` and `j` are used; output streams directly without storing the triangle.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **1. Row-String Buffering** | `O(N^2)` | `O(N)` (`O(N log N)` for multi-digit `N`) | Fewer `cout` calls, but allocates heap memory for each row string. |
| **2. Direct Nested Loops (Optimal)** | `O(N^2)` | `O(1)` | Zero extra memory; cleanest and most idiomatic streaming solution. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Printing `j` instead of `i`:**
   - Printing the column index `j` produces Pattern 3 (`1`, `12`, `123`) instead of Pattern 4 (`1`, `22`, `333`).

> [!WARNING]
> **Row vs. Column Variable Fix:**
> ```diff
>   for (int i = 1; i <= n; i++) {
>       for (int j = 1; j <= i; j++) {
> -         cout << j; // BUG: outputs Pattern 3 (1, 12, 123)
> +         cout << i; // FIX: repeats row value i (1, 22, 333)
>       }
>       cout << endl;
>   }
> ```

2. **Starting `i` at `0` without adjustment:**
   - Running `for (int i = 0; i < n; i++)` with `cout << i;` prints `0`, `11`, `222` (starting from `0` instead of `1`). Keep both loops `1`-based (`1..n`, `1..i`), or print `i + 1` if using `0`-based indexing.
3. **Off-by-one loop bounds (`<` vs `<=`):**
   - Using `i < n` stops at row `n - 1`; using `j < i` prints `i - 1` copies instead of `i` copies (and leaves row `1` blank).
4. **Edge inputs (`n <= 0` and `n = 1`):**
   - `n <= 0`: `i <= n` is immediately false, cleanly printing nothing.
   - `n = 1`: prints a single `1` followed by a newline.
5. **Multi-digit `n` (`n >= 10`):**
   - Row `10` prints ten copies of `10` with no spaces (`10101010101010101010`) using `cout << i;` unless the judge specifies space separation (`cout << i << " ";`).

---

## 6. Quick Revision Summary

- **Outer loop (`i`):** Runs `1` to `n` — controls row count, copy count, **and** the printed value `i`.
- **Inner loop (`j`):** Runs `1` to `i` — acts purely as a repetition counter (`cout << i;`).
- **Pattern 3 vs Pattern 4:** Identical loop bounds (`1..n`, `1..i`); swap `cout << j;` (Pattern 3) for `cout << i;` (Pattern 4).
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.
