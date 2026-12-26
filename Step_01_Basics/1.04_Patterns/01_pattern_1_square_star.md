# Pattern 1: Square Star Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-1?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `patterns`, `2d-iteration`, `cpp-basics`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a solid square pattern of stars (`*`) such that:

- There are **exactly `n` rows**.
- Each row contains **exactly `n` stars**.
- Stars within a row are printed **without spaces** between them.
- Each row is printed on a **new line**.

### Constraints
- `1 <= n <= 100` (typical competitive programming / interview constraint; also consider `n = 0` as a defensive edge case).

### Sample Inputs & Outputs

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
****
****
****
****
```
- **Explanation:** The pattern has `4` rows, and each row contains `4` stars, forming a `4 x 4` square.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
**
**
```
- **Explanation:** The pattern has `2` rows, and each row contains `2` stars.

**Example 3 (Minimum Positive Case):**
- **Input:** `n = 1`
- **Output:**
```text
*
```
- **Explanation:** The pattern prints a single row containing a single star.

---

## 2. Intuition & Pattern Recognition

Every 2D grid or pattern problem in programming boils down to **two independent responsibilities**:
1. **Vertical Control (Rows):** Deciding *how many lines* to print (`n` rows).
2. **Horizontal Control (Columns):** Deciding *what to print* on each individual line (`n` stars).

### Key Insight
Think of printing a single row first: printing `*` `n` times on the same line creates one complete row. Because we need `n` identical rows stacked vertically, we wrap that row-printing loop inside another loop.

- **Outer Loop (`i`):** Controls the **row index** from `0` to `n - 1` (`n` iterations).
- **Inner Loop (`j`):** Controls the **column index** from `0` to `n - 1` (`n` iterations per row).
- **Newline Placement:** A newline (`endl`) must be printed **after** the inner loop finishes and **inside** the outer loop, so all `n` stars of a row stay on the same line before moving down to the next row.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Rows (Vertical)"] --> I["Inner Loop (j = 0 to n - 1): Columns (Horizontal)"]
    I --> P["Print '*' without spaces"]
    P --> I
    I -- "Row complete" --> NL["Print endl (advance to next row)"]
    NL --> O
```

> [!IMPORTANT]
> Always separate row control (`i`), column printing (`j`), and line breaking (`endl` **after** the inner loop completes).

---

## 3. Approaches

> [!NOTE]
> **Optimality:** Because the problem requires outputting `n * n = n^2` characters, any valid algorithm has a theoretical lower bound of `O(N^2)` time. The approaches below differ in **space usage** and **I/O efficiency**.

### Approach 1: Nested Loops (Character-by-Character Printing — Optimal Space)

#### Thought Process
Use two standard `for` loops:
1. Start outer loop `i = 0` while `i < n`.
2. For each `i`, start inner loop `j = 0` while `j < n`, printing `"*"` on every step.
3. Once the inner loop terminates, print `endl` to advance to the next line.

This uses only two integer loop counters, achieving `O(1)` auxiliary space.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 1 4x4 dry run showing outer row loop and inner column loop](./assets/01_pattern_1_dry_run.svg)

| Outer `i` | Condition `i < 4` | Inner `j` Range | Printed by Inner Loop | After Inner Loop | Cumulative Output |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `0` | `0 < 4` (True) | `0, 1, 2, 3` | `****` | `endl` | `****` |
| `1` | `1 < 4` (True) | `0, 1, 2, 3` | `****` | `endl` | `****` (line 2) |
| `2` | `2 < 4` (True) | `0, 1, 2, 3` | `****` | `endl` | `****` (line 3) |
| `3` | `3 < 4` (True) | `0, 1, 2, 3` | `****` | `endl` | `****` (line 4) |
| `4` | `4 < 4` (False) | Loop ends | — | — | Done |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Prints n rows with n stars in each row.
    void pattern1(int n) {
        // Outer loop controls the rows (0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop prints n stars on the current row
            for (int j = 0; j < n; j++) {
                cout << "*";
            }
            // Move to the next line after completing the current row
            cout << endl;
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern1(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — The outer loop runs `N` times, and for each iteration, the inner loop runs `N` times, printing `N * N = N^2` stars in total.
- **Space Complexity:** `O(1)` — Only fixed loop variables (`i`, `j`) are used; no extra data structures are allocated.

---

### Approach 2: Pre-built Row String (I/O-Optimized)

#### Thought Process
Every row in Pattern 1 is identical: a string of `n` consecutive `'*'` characters. Instead of invoking `cout << "*"` `N^2` separate times, we can construct a single `string` of length `n` filled with `'*'` once, and then print that entire string `n` times.

#### Step-by-Step Dry Run (`n = 4`)
1. If `n <= 0`, return immediately.
2. Construct `row = string(4, '*')` -> `"****"`.
3. Loop `i` from `0` to `3`:
   - `i = 0`: print `"****"` + newline.
   - `i = 1`: print `"****"` + newline.
   - `i = 2`: print `"****"` + newline.
   - `i = 3`: print `"****"` + newline.

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    // Constructs one row string of n stars and prints it n times.
    void pattern1(int n) {
        if (n <= 0) return;

        string row(n, '*'); // O(N) time and O(N) space
        for (int i = 0; i < n; i++) {
            cout << row << endl;
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern1(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Building `row` takes `O(N)` time, and printing a string of length `N` across `N` iterations still writes `N^2` characters.
- **Space Complexity:** `O(N)` — Stores the `row` string of length `N` in memory.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **1. Nested Loops (Char-by-Char)** | `O(N^2)` | `O(1)` | Minimal memory; directly teaches 2D loop mechanics needed for harder patterns. |
| **2. Pre-built Row String** | `O(N^2)` | `O(N)` | Fewer `cout` calls (cleaner for uniform rows), but uses `O(N)` extra memory and does not generalize to row-dependent patterns. |

---

## 5. Edge Cases & Interview Pitfalls

1. **`n = 1` (Smallest valid square):**
   - Prints a single `*` followed by a newline. Both `0`-based (`0` to `n - 1`) and `1`-based (`1` to `n`) loops handle this cleanly.
2. **`n <= 0` (Zero or negative input):**
   - In Approach 1, `i < n` is immediately `false` when `n <= 0`, so nothing is printed. In Approach 2, always guard `string(n, '*')` with `if (n <= 0) return;` because passing a negative size to `std::string` causes `length_error` / undefined conversion to `size_t`.
3. **Misplaced `endl` inside the inner loop:**
   - Putting `cout << endl;` inside the `j` loop prints `N^2` stars vertically in a single column instead of an `N x N` square.

> [!WARNING]
> **Newline Placement Fix:**
> ```diff
>   for (int i = 0; i < n; i++) {
>       for (int j = 0; j < n; j++) {
>           cout << "*";
> -         cout << endl; // BUG: prints a vertical column of N^2 stars
>       }
> +     cout << endl;     // FIX: emit newline once per row
>   }
> ```
4. **Forgetting `endl` after the inner loop:**
   - Omitting the newline after the `j` loop prints all `N^2` stars on one giant horizontal line.
5. **Accidental extra spaces:**
   - Printing `"* "` instead of `"*"` will fail strict online judge output comparisons unless spaces are explicitly requested.
6. **Off-by-one errors (`i <= n` with `i = 0`):**
   - Starting at `0` and using `i <= n` prints `n + 1` rows instead of `n`. Match `0` with `< n`, or `1` with `<= n`.

---

## 6. Quick Revision Summary

- **Core Rule:** Outer loop = **rows** (`i` from `0` to `n - 1`), Inner loop = **columns** (`j` from `0` to `n - 1`).
- **Newline Rule:** Always place `cout << endl;` **after** the inner loop finishes, still **inside** the outer loop.
- **Complexity:** `O(N^2)` time (must output `N^2` stars) and `O(1)` auxiliary space with standard nested loops.
- **Safety Check:** Verify loop bounds (`0` to `n - 1` gives `n` iterations) and ensure no trailing spaces are printed.