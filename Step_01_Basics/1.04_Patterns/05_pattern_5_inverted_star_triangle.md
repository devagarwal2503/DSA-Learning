# Pattern 5: Inverted Right-Angled Star Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-5?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `patterns`, `loop-bounds`, `c++`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print an inverted right-angled triangle of stars (`*`) containing `n` rows.

- The **first row** contains `n` stars.
- Each **subsequent row** contains **one fewer star** than the previous row.
- The **last row** contains a single star (`1` star).
- All rows are left-aligned with **no leading spaces**.

### Constraints
- `1 <= n <= 100` (typical competitive programming constraint for `O(N^2)` pattern printing)
- Input: A single integer `n`.
- Output: `n` lines of `*` characters forming an inverted triangle.

### Sample I/O

**Example 1:**
```text
Input: n = 4
Output:
****
***
**
*
```
*Explanation:* The 4 rows contain `4`, `3`, `2`, and `1` stars respectively, all starting from column `0`.

**Example 2:**
```text
Input: n = 2
Output:
**
*
```
*Explanation:* Row 0 has `2` stars, Row 1 has `1` star.

---

## 2. Intuition & Pattern Recognition

Every 2D grid pattern problem can be broken down into two independent questions:
1. **Outer Loop (Rows):** How many rows are there?
   - There are `n` rows, so the outer loop runs `n` times (e.g., `i` from `0` to `n - 1`).
2. **Inner Loop (Columns):** For a given row `i`, how many characters are printed and what are they?
   - Every character is `*`, and there are no leading spaces.
   - Notice how the star count changes per row:
     - Row `0` -> `n` stars (`n - 0`)
     - Row `1` -> `n - 1` stars
     - Row `2` -> `n - 2` stars
     - ...
     - Row `i` -> `n - i` stars
     - Row `n - 1` -> `1` star (`n - (n - 1)`)

### Key Insight
The number of stars in any row equals `n` **minus the number of rows already completed**. Using `0`-based row indexing (`i` starts at `0`), `i` directly represents the number of completed rows, giving the exact formula: `stars = n - i`.

Because every row starts at the left margin, we get a **straight left edge** and a **shrinking right edge**.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Completed Rows Count"] --> I["Inner Loop (j = 0 to n - i - 1): Shrinking Columns"]
    I --> P["Print '*'"]
    P --> I
    I -- "j == n - i" --> NL["Print newline ('\\n' / endl)"]
    NL --> O
```

> [!IMPORTANT]
> **Row-Index Coupling:** Pattern 2 grows forward (`j <= i` -> `i + 1` stars); Pattern 5 shrinks backward from `n` (`j < n - i` -> `n - i` stars).

---

## 3. Approaches

### Approach 1: Nested Loops with `0`-Based Row Index (`n - i` Formula)

#### Thought Process
- Use an outer `for` loop with `i` from `0` to `n - 1` to process each of the `n` rows.
- Inside, use an inner `for` loop with `j` from `0` to `n - i - 1` (condition `j < n - i`) to print `n - i` stars on the current line.
- After the inner loop completes, print a newline (`'\n'` or `endl`) to move to the next row.

#### Step-by-Step Dry Run (`n = 5`)

![Pattern 5 inverted triangle dry run for n = 5](./assets/05_pattern_5_inverted_sweep.svg)

```text
Row (i) | Condition (j < 5 - i) | Stars Printed | Output Line
--------+-----------------------+---------------+------------
i = 0   | j = 0, 1, 2, 3, 4     | 5             | *****
i = 1   | j = 0, 1, 2, 3        | 4             | ****
i = 2   | j = 0, 1, 2           | 3             | ***
i = 3   | j = 0, 1              | 2             | **
i = 4   | j = 0                 | 1             | *
i = 5   | Loop terminates (5 < 5 is false)
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the inverted star triangle using 0-based indexing.
    static void pattern5(int n) {
        // Outer loop: processes n rows (i from 0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop: prints (n - i) stars in row i
            for (int j = 0; j < n - i; j++) {
                cout << "*";
            }
            // Move to the next line after finishing the row
            cout << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution::pattern5(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The inner loop executes `N + (N - 1) + (N - 2) + ... + 1 = N * (N + 1) / 2` times.
- **Space Complexity:** `O(1)`. Only constant extra memory is used for loop counters (`i` and `j`), and characters are streamed directly to output.

---

### Approach 2: Decrementing Outer Loop (`i` from `n` down to `1`)

#### Thought Process
Instead of computing `n - i` on every inner loop check, let the outer loop variable `i` directly represent the **number of stars to print** in the current row. Start `i` at `n` and decrement down to `1`.

#### Step-by-Step Dry Run (`n = 4`)

```text
Stars (i) | Inner Loop (j = 0 to i - 1) | Output Line
----------+-----------------------------+------------
i = 4     | j = 0, 1, 2, 3              | ****
i = 3     | j = 0, 1, 2                 | ***
i = 2     | j = 0, 1                    | **
i = 1     | j = 0                       | *
i = 0     | Loop terminates (0 >= 1 is false)
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the inverted star triangle using a decrementing outer loop.
    static void pattern5(int n) {
        // i directly tracks how many stars to print in the current row
        for (int i = n; i >= 1; i--) {
            for (int j = 0; j < i; j++) {
                cout << "*";
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern5(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`, for the exact same `N * (N + 1) / 2` total character prints.
- **Space Complexity:** `O(1)`, using only loop variables.

---

### Approach 3: C++ `std::string` Fill Constructor (Idiomatic Single Loop)

#### Thought Process
In C++, `string(count, '*')` constructs a string of `count` asterisks in a single expression. While this removes the explicit inner loop from your code, internally it still allocates and fills `n - i` characters per row.

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    // Concise C++ approach using string(count, char) constructor.
    static void pattern5(int n) {
        for (int i = n; i >= 1; i--) {
            cout << string(i, '*') << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern5(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` because constructing and printing strings of length `N, N-1, ..., 1` takes `N * (N + 1) / 2` operations.
- **Space Complexity:** `O(N)` auxiliary space for the temporary `std::string` of maximum length `N` created in the first iteration.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **1. `0`-Based Nested Loop (`n - i`)** | `O(N^2)` | `O(1)` | Standard Striver template; aligns cleanly with other grid patterns. |
| **2. Decrementing Outer Loop (`i = n` to `1`)** | `O(N^2)` | `O(1)` | Very readable; `i` directly equals star count without subtraction. |
| **3. `std::string(i, '*')` Single Loop** | `O(N^2)` | `O(N)` | Shortest code, but allocates a temporary string of size up to `N` each row. |

---

## 5. Edge Cases & Interview Pitfalls

1. **`n = 1` (Minimum Positive Input):**
   - Outer loop runs once (`i = 0`), inner loop prints `1 - 0 = 1` star (`*`), followed by a newline. Output is a single `*`.
2. **`n <= 0` (Invalid / Zero Input):**
   - With `i < n` (or `i >= 1` when `i = n`), the outer loop condition is immediately `false` and nothing is printed—no infinite loop or crash.
3. **Off-by-One Errors in `1`-Based Indexing:**
   - If an interviewer or your own habit uses `1`-based indexing (`for (int i = 1; i <= n; i++)`), the formula `j < n - i` would be **wrong** because row `1` would only print `n - 1` stars and row `n` would print `0` stars! With `1`-based indexing, the inner bound must be `j <= n - i + 1` (or `j < n - i + 1` if `j` starts at `0`).

> [!WARNING]
> **1-Based Inverted Formula Fix (`+ 1` Offset):**
> ```diff
>   for (int i = 1; i <= n; i++) {
> -     for (int j = 1; j <= n - i; j++) {     // BUG: row 1 prints n - 1, row n prints 0!
> +     for (int j = 1; j <= n - i + 1; j++) { // FIX: row 1 prints n, row n prints 1
>           cout << "*";
>       }
>       cout << '\n';
>   }
> ```
4. **Using `endl` vs `'\n'`:**
   - `endl` flushes the output buffer on every row. For large `n` in competitive programming, prefer `'\n'` to avoid unnecessary I/O overhead.
5. **Trailing Spaces:**
   - Do **not** print spaces after stars unless the problem explicitly asks for space-separated stars (`* * *`). Pattern 5 expects contiguous stars (`***`).

---

## 6. Quick Revision Summary

- **Pattern Shape:** Inverted right-angled triangle, left-aligned, `n` rows.
- **Row-to-Star Mapping:** Row `i` (`0`-indexed) has `n - i` stars.
- **Core Loop Structure:** `for (int i = 0; i < n; i++)` -> `for (int j = 0; j < n - i; j++)`.
- **Complexity:** `O(N^2)` time (sum of first `N` natural numbers), `O(1)` auxiliary space.
- **Sanity Check:** Verify `i = 0` prints `n` stars and `i = n - 1` prints `1` star.