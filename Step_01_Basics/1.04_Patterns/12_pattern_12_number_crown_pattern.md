# Pattern 12: Number Crown Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-12?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01: Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `symmetric-patterns`, `number-crown`, `space-calculation`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a symmetric number crown pattern consisting of `n` rows.

- **Left group:** Row `i` (`1 <= i <= n`) prints numbers from `1` up to `i` in increasing order without spaces.
- **Middle gap:** Separates the left and right number groups. It starts wide at the top and narrows by `2` spaces per row until both groups meet with `0` spaces on the last row.
- **Right group:** Row `i` prints numbers from `i` down to `1` in decreasing order without spaces.
- Each row ends with a newline.

### Constraints
- Typically `1 <= n <= 20` (for single-digit visual symmetry, `1 <= n <= 9`).
- Space between adjacent numbers in the same group is `0` (print digits consecutively).

### Sample I/O

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
1      1
12    21
123  321
12344321
```
- **Explanation:** The pattern has 4 rows. Left side grows `1 -> 12 -> 123 -> 1234`, right side grows `1 -> 21 -> 321 -> 4321`, and middle spaces shrink as `6, 4, 2, 0`. On the final row, `1234` and `4321` touch directly.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
1  1
1221
```
- **Explanation:** Row 1 has `1`, `2` spaces, and `1`. Row 2 has `12`, `0` spaces, and `21`, forming `1221`.

---

## 2. Intuition & Pattern Recognition

Every row in this pattern has a fixed total width of `2 * n` characters (assuming single-digit numbers) and is composed of **three distinct horizontal segments**:

1. **Increasing Prefix (`1` to `i`):** `i` characters.
2. **Central Space Gap:** `2 * (n - i)` spaces.
3. **Decreasing Suffix (`i` to `1`):** `i` characters.

Notice the invariant across every row `i`:
```text
Left_Count + Middle_Spaces + Right_Count = i + 2*(n - i) + i = 2*n
```

Because the left and right groups each gain `1` digit per row, the central gap must lose `2` spaces per row to keep the right edge aligned. On row `1`, there is `1` digit on each side, leaving `n - 1` empty slots on the left and `n - 1` empty slots on the right, so the initial gap is `2 * (n - 1)`. On row `n`, `2 * (n - n) = 0` spaces remain, so the two groups meet seamlessly.

This naturally maps to **1 outer loop** (rows `i = 1..n`) and **3 sequential inner loops** (prefix, spaces, suffix).

---

## 3. Approaches

### Approach 1: Brute Force (2D Character Grid Buffer)

#### Thought Process
Instead of computing exact spacing on the fly during printing, we can allocate a `n x (2 * n)` grid initialized with spaces `' '`, fill the left `i` columns with `'1'..'i'` and the right `i` columns with `'i'..'1'` from the right edge inward, and finally print the entire grid row by row.

#### Step-by-Step Dry Run (`n = 3`)
```text
Grid dimensions: 3 rows x 6 columns (initialized to ' ')

Row i = 1: fill col 0 = '1', col 5 = '1'          -> [1 _ _ _ _ 1]
Row i = 2: fill cols 0..1 = '12', cols 4..5 = '21' -> [1 2 _ _ 2 1]
Row i = 3: fill cols 0..2 = '123', cols 3..5 = '321' -> [1 2 3 3 2 1]
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    void pattern12Brute(int n) {
        if (n <= 0) return;

        // Allocate an n x (2*n) grid filled with spaces
        vector<string> grid(n, string(2 * n, ' '));

        for (int i = 1; i <= n; i++) {
            // Fill left increasing numbers
            for (int j = 1; j <= i; j++) {
                grid[i - 1][j - 1] = char('0' + j);
            }
            // Fill right decreasing numbers anchored to the right edge
            for (int j = 1; j <= i; j++) {
                grid[i - 1][2 * n - j] = char('0' + j);
            }
        }

        // Print the constructed grid
        for (const string& row : grid) {
            cout << row << "\n";
        }
    }
};
```

#### Complexity
- **Time Complexity:** `O(N^2)` — Filling and printing `N` rows of length `2 * N` takes `O(N^2)` operations.
- **Space Complexity:** `O(N^2)` — Storing the `N x (2 * N)` character grid in memory.

---

### Approach 2: Optimal (Direct 3-Inner-Loop Streaming)

#### Thought Process
We do not need to store the pattern in memory because each row depends only on the current row index `i` and the remaining middle spaces `spaces`.
1. Initialize `spaces = 2 * (n - 1)`.
2. Loop `i` from `1` to `n`:
   - **Inner Loop 1:** Print `j` from `1` to `i`.
   - **Inner Loop 2:** Print `' '` for `spaces` iterations.
   - **Inner Loop 3:** Print `j` from `i` down to `1`.
   - Print a newline and update `spaces -= 2`.

#### Step-by-Step Dry Run (`n = 4`)
```text
Initial: spaces = 2 * (4 - 1) = 6

i | Left (1..i) | Middle Spaces (spaces) | Right (i..1) | Output Row | Next spaces
--+-------------+------------------------+--------------+------------+------------
1 | 1           | 6 spaces (