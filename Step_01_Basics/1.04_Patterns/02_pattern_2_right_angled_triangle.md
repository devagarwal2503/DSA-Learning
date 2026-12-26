# Pattern 2: Right-Angled Triangle of Stars

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-2?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01: Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `triangular-iteration`, `time-complexity`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a left-aligned right-angled triangle of stars (`*`) containing `n` rows.

- The **1st row** contains `1` star.
- The **2nd row** contains `2` stars.
- Each subsequent row contains **one more star** than the previous row.
- The **nth row** contains `n` stars.
- All rows must start at the same left margin (no leading spaces).

### Input & Output Format
- **Input:** A single integer `n` representing the number of rows.
- **Output:** `n` lines of `*` characters forming a left-aligned triangle.

### Constraints
- Typically `1 <= n <= 100` (or `0 <= n <= 1000` in general coding platforms).

### Sample I/O

**Example 1:**
```text
Input: n = 4
Output:
*
**
***
****
```
*Explanation:* The 4 rows contain `1`, `2`, `3`, and `4` stars respectively.

**Example 2:**
```text
Input: n = 2
Output:
*
**
```

---

## 2. Intuition & Pattern Recognition

### Underlying Pattern: Dependent Nested Loops
Every 2D grid or pattern problem requires two dimensions of control:
1. **Outer Loop (`i`)** — Controls the **rows** (vertical axis, top to bottom).
2. **Inner Loop (`j`)** — Controls the **columns** (horizontal axis, left to right) for the current row `i`.

### Key Insight
In **Pattern 1 (Square)**, every row had a fixed count of `n` stars, so the inner loop always ran `n` times regardless of `i`.  
In **Pattern 2 (Right-Angled Triangle)**, the number of stars in a row **depends directly on the current row index `i`**:
- Using **0-based indexing** (`i = 0` to `n - 1`): Row `i` needs `i + 1` stars.
- Using **1-based indexing** (`i = 1` to `n`): Row `i` needs `i` stars.

### Why `j <= i` Works (0-Based Indexing)
When the outer loop starts at `i = 0` and the inner loop runs `for (int j = 0; j <= i; j++)`:
- The `<=` operator **includes** `j == i`.
- On the first row (`i = 0`), `j` takes the value `0` -> **1 star**.
- On the second row (`i = 1`), `j` takes values `0, 1` -> **2 stars**.
- In general, `j` iterates over `[0, i]`, which has `(i - 0 + 1) = i + 1` elements.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Row Index"] --> I["Inner Loop (j = 0 to i inclusive): (i + 1) Stars"]
    I --> P["Print '*'"]
    P --> I
    I -- "j > i" --> NL["Print newline (endl / '\\n')"]
    NL --> O
```

> [!IMPORTANT]
> Pattern 1 fixed the inner loop at `j < n`; Pattern 2 couples the inner limit directly to the row index via `j <= i`, cutting the printed grid cleanly along the main diagonal.

```text
Row Index (i) | Inner Loop Range (j) | Stars Printed | Count (i + 1)
--------------+------------------------+---------------+--------------
     i = 0    | j = 0                  | *             | 1
     i = 1    | j = 0, 1               | **            | 2
     i = 2    | j = 0, 1, 2            | ***           | 3
     i = 3    | j = 0, 1, 2, 3         | ****          | 4
```

---

## 3. Approaches

### Approach 1: Incremental Row String Building (Extra Space)

#### Thought Process
Instead of running an inner loop to print `*` one character at a time, we can maintain a `string row` initialized as empty `""`. In each iteration of the outer loop, we append one `'*'` to `row` and print the entire `row` string. While clean and readable, it allocates and grows a string in memory.

#### Step-by-Step Dry Run (`n = 4`)
```text
Initial: row = ""

i = 0: row += '*' -> row = "*"    -> prints "*"
i = 1: row += '*' -> row = "**"   -> prints "**"
i = 2: row += '*' -> row = "***"  -> prints "***"
i = 3: row += '*' -> row = "****" -> prints "****"
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    static void pattern2(int n) {
        string row = "";
        for (int i = 0; i < n; i++) {
            row.push_back('*'); // Add one star for the current row
            cout << row << '\n'; // Print the accumulated row
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern2(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Even though there is only one explicit loop, printing a string of length `1, 2, ..., N` across `N` iterations writes `1 + 2 + ... + N = N * (N + 1) / 2` characters to the output stream.
- **Space Complexity:** `O(N)` — The `row` string grows up to length `N` in memory.

---

### Approach 2: Optimal — Direct Nested Loops (`O(1)` Space)

#### Thought Process
We do not need to store any characters in memory. We can stream each `*` directly to standard output (`cout`) using two nested loops:
1. **Outer loop:** `i` from `0` to `n - 1` (controls the `n` rows).
2. **Inner loop:** `j` from `0` to `i` inclusive (prints `i + 1` stars for row `i`).
3. After the inner loop finishes, print a newline (`endl` or `'\n'`) to move the cursor to the start of the next row.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 2 dry run showing triangular loop condition j <= i](./assets/02_pattern_2_triangle_sweep.svg)

```text
+-----+-----+------------+---------------------------+
|  i  |  j  | Condition  | Action / Output           |
+-----+-----+------------+---------------------------+
|  0  |  0  | 0 <= 0 (T) | print '*'                 |
|  0  |  1  | 1 <= 0 (F) | exit inner, print newline |
+-----+-----+------------+---------------------------+
|  1  |  0  | 0 <= 1 (T) | print '*'                 |
|  1  |  1  | 1 <= 1 (T) | print '*'                 |
|  1  |  2  | 2 <= 1 (F) | exit inner, print newline |
+-----+-----+------------+---------------------------+
|  2  |  0  | 0 <= 2 (T) | print '*'                 |
|  2  |  1  | 1 <= 2 (T) | print '*'                 |
|  2  |  2  | 2 <= 2 (T) | print '*'                 |
|  2  |  3  | 3 <= 2 (F) | exit inner, print newline |
+-----+-----+------------+---------------------------+
|  3  |  0  | 0 <= 3 (T) | print '*'                 |
|  3  |  1  | 1 <= 3 (T) | print '*'                 |
|  3  |  2  | 2 <= 3 (T) | print '*'                 |
|  3  |  3  | 3 <= 3 (T) | print '*'                 |
|  3  |  4  | 4 <= 3 (F) | exit inner, print newline |
+-----+-----+------------+---------------------------+
|  4  |  -  | 4 < 4 (F)  | exit outer loop (Done)    |
+-----+-----+------------+---------------------------+
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Function to print Pattern 2
    static void pattern2(int n) {
        // Outer loop controls the number of rows (0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop prints (i + 1) stars for the current row
            for (int j = 0; j <= i; j++) {
                cout << "*";
            }
            // Move to the next line after all stars in the current row are printed
            cout << endl;
        }
    }
};

// Driver code
int main() {
    int N = 5;
    Solution sol;
    sol.pattern2(N);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)`  
  The rows contain `1, 2, 3, ..., N` stars. The total number of inner-loop iterations (stars printed) is the sum of the first `N` natural numbers:  
  `1 + 2 + 3 + ... + N = N * (N + 1) / 2 = (N^2 + N) / 2`.  
  Dropping constants and lower-order terms gives `O(N^2)`.
- **Space Complexity:** `O(1)`  
  Only two loop counter variables (`i` and `j`) are allocated. Stars are streamed directly to output without storing the pattern.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Approach 1: String Accumulation** | `O(N^2)` | `O(N)` | Single explicit loop, but allocates and mutates an `O(N)` string in memory. |
| **Approach 2: Direct Nested Loops (Optimal)** | `O(N^2)` | `O(1)` | Zero extra memory; teaches the core nested-loop pattern needed for all 2D/triangular problems. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Off-by-One Error (`j < i` vs `j <= i`):**  
   If you start at `i = 0` and `j = 0`, writing `j < i` will print **0 stars** on the first row (`i = 0`), resulting in only `n - 1` visible rows. Always use `j <= i` with 0-based indexing (or `i = 1; i <= n` and `j = 1; j <= i` with 1-based indexing).

> [!WARNING]
> **0-Based Inner Bound Fix (`<=`, not `<`):**
> ```diff
>   for (int i = 0; i < n; i++) {
> -     for (int j = 0; j < i; j++) {   // BUG: i = 0 prints 0 stars!
> +     for (int j = 0; j <= i; j++) {  // FIX: i = 0 prints 1 star
>           cout << "*";
>       }
>       cout << endl;
>   }
> ```
2. **Forgetting the Newline After the Inner Loop:**  
   If `cout << endl;` is omitted or accidentally placed *inside* the inner loop, all stars will either appear on a single line or one star per line.
3. **Edge Inputs (`n <= 0` and `n = 1`):**  
   - For `n = 0` or `n < 0`: The condition `i < n` is immediately false, so the function cleanly prints nothing.
   - For `n = 1`: Prints a single `*` followed by a newline.
4. **Performance Note (`'\n'` vs `endl`):**  
   `endl` flushes the output buffer on every row. For very large `N` in competitive programming, replacing `cout << endl;` with `cout << '\n';` avoids `N` unnecessary buffer flushes while producing identical output.

---

## 6. Quick Revision Summary

- **Outer loop (`i`):** Runs `n` times (`0` to `n - 1`) — represents **rows**.
- **Inner loop (`j`):** Runs `i + 1` times (`0` to `i` inclusive) — represents **stars in row `i`**.
- **Line break:** Always place `cout << '\n';` (or `endl`) *outside* the inner loop, *inside* the outer loop.
- **Complexity:** `1 + 2 + ... + N = N * (N + 1) / 2` -> **`O(N^2)` Time**, **`O(1)` Space**.