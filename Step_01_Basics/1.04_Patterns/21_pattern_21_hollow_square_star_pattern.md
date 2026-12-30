# Pattern 21: Hollow Square Star Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-21?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `boundary-condition`, `2d-grid-indexing`, `hollow-pattern`

---

## 1. Problem Statement & Constraints

Given a positive integer `n`, print a **hollow square star pattern** with `n` rows and `n` columns.

- The stars (`*`) must form the **outline (border)** of the square.
- The **interior** of the square must be left empty using space characters (` `) so that the left and right edges stay aligned.
- Print each row of the pattern on a new line.

**Input:**
- A single positive integer `n`.

**Output:**
- `n` lines, each containing `n` characters (stars `*` and spaces ` `), forming a hollow square outline.

**Constraints:**
- `n >= 1` (positive integer).
- No extra space between consecutive stars on the top or bottom border.

### Sample Inputs & Outputs

**Example 1:** `n = 4`
```text
****
*  *
*  *
****
```
**Explanation:** There are 4 rows. The first and last rows each have 4 stars. Each of the 2 middle rows has 1 star, 2 spaces, and 1 star, forming a square with an empty interior.

**Example 2:** `n = 2`
```text
**
**
```
**Explanation:** There are 2 rows with 2 stars in each row. Every single position lies on the border of the square, so there are no interior positions to leave empty.

**Example 3 (Minimum Edge Case):** `n = 1`
```text
*
```
**Explanation:** With only 1 row and 1 column, the single position belongs to every side (top, bottom, left, and right) simultaneously, so exactly one star is printed.

---

## 2. Intuition & Pattern Recognition

Think of a hollow square like a **picture frame**: its four outer edges are solid (`*`), while the entire region enclosed inside is empty (` `).

Viewing the output as a **0-indexed `n x n` coordinate grid** where:
- `i` represents the **row index** moving from top to bottom (`0` to `n - 1`), and
- `j` represents the **column index** moving from left to right (`0` to `n - 1`),

every cell `(i, j)` falls into one of two categories:

![Pattern 21 hollow square star pattern for n = 5 showing border OR predicate and edge cases](./assets/21_pattern_21_hollow_square.svg)

> [!IMPORTANT]
> **Core Pattern Rule:** A cell `(i, j)` gets `*` if and only if it touches **at least one** of the four edges (`||`), never `&&`. Using `||` ensures touching any single edge prints `*`; all four failing means the cell is strictly inside (`" "`).

### Core Pattern Rule
A position `(i, j)` gets a `*` if and only if it lies on **at least one** of the four borders:
1. **Top edge:** `i == 0`
2. **Bottom edge:** `i == n - 1`
3. **Left edge:** `j == 0`
4. **Right edge:** `j == n - 1`

Combined with logical **OR** (`||`):
```text
if (i == 0 || j == 0 || i == n - 1 || j == n - 1) -> print "*"
else                                               -> print " "
```

**Why spaces are mandatory for the interior:**
When `n = 4`, each middle row contains `1` star, `2` spaces, and `1` star. In general, a middle row has `n - 2` interior spaces. Without printing those spaces, the left and right stars would print directly adjacent to each other (`**`), collapsing the right edge inward.

---

## 3. Approaches

### Approach 1: Row-by-Row Structural Decomposition

#### Thought Process
Instead of checking every coordinate `(i, j)` against four border conditions, split the rows by their shape:
- **First row (`i == 0`)** and **last row (`i == n - 1`)**: print `n` stars consecutively.
- **Middle rows (`0 < i < n - 1`)**: print `1` star, then `n - 2` spaces, then `1` star.

Note that this naturally requires care when `n == 1`: the outer loop runs once for `i == 0`, which hits the top-row condition and prints a single `*` without ever entering the middle-row branch.

#### Step-by-Step Dry Run (`n = 4`)
| Row `i` | Branch Taken | Output Built |
| :--- | :--- | :--- |
| `0` | Top/Bottom (`i == 0`) | `****` (4 stars) |
| `1` | Middle | `*` + `  ` (2 spaces) + `*` = `*  *` |
| `2` | Middle | `*` + `  ` (2 spaces) + `*` = `*  *` |
| `3` | Top/Bottom (`i == n - 1`) | `****` (4 stars) |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Approach 1: Handle border rows and middle rows separately
    void pattern21(int n) {
        for (int i = 0; i < n; i++) {
            if (i == 0 || i == n - 1) {
                // Top and bottom borders contain n stars
                for (int j = 0; j < n; j++) {
                    cout << "*";
                }
            } else {
                // Middle rows: left border, (n - 2) spaces, right border
                cout << "*";
                for (int j = 0; j < n - 2; j++) {
                    cout << " ";
                }
                cout << "*";
            }
            cout << "\n";
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern21(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — there are `N` rows and each row prints exactly `N` characters.
- **Space Complexity:** `O(1)` — only loop counters are used; no extra memory scales with `N`.

---

### Approach 2: Coordinate Boundary Check (Optimal / Striver's Approach)

#### Thought Process
Treat the entire pattern uniformly as an `n x n` grid visited row by row (`i` from `0` to `n - 1`) and column by column (`j` from `0` to `n - 1`). At each position `(i, j)`, test whether it sits on any of the four edges using `||`:
- Using `||` ensures touching **any single edge** is enough to print `*`.
- When all four conditions are false, the position is strictly inside the square, so print a single space `" "`.
- After the inner loop finishes all `n` columns, print a newline to start the next row.

This is the cleanest and most generalizable approach—the same coordinate-predicate mindset directly powers matrix border traversal, flood fill, and other 2D grid problems.

```mermaid
flowchart TD
    A["Start: Read n"] --> B["Outer loop: i = 0 .. n - 1"]
    B --> C["Inner loop: j = 0 .. n - 1"]
    C --> D{"i==0 || j==0 || i==n-1 || j==n-1?"}
    D -- Yes --> E["Print '*' (border cell)"]
    D -- No --> F["Print ' ' (interior cell)"]
    E --> G{"j + 1 < n?"}
    F --> G
    G -- Yes --> C
    G -- No --> H["Print newline '\\n'"]
    H --> I{"i + 1 < n?"}
    I -- Yes --> B
    I -- No --> J["Done: n * n cells printed"]
```

#### Step-by-Step Dry Run (`n = 3`)

| `i` | `j` | `i == 0` | `j == 0` | `i == n-1 (2)` | `j == n-1 (2)` | Result of `||` | Printed |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `0` | `0` | `T` | `T` | `F` | `F` | `T` | `*` |
| `0` | `1` | `T` | `F` | `F` | `F` | `T` | `*` |
| `0` | `2` | `T` | `F` | `F` | `T` | `T` | `*` |
| `1` | `0` | `F` | `T` | `F` | `F` | `T` | `*` |
| `1` | `1` | `F` | `F` | `F` | `F` | `F` | ` ` (space) |
| `1` | `2` | `F` | `F` | `F` | `T` | `T` | `*` |
| `2` | `0` | `F` | `T` | `T` | `F` | `T` | `*` |
| `2` | `1` | `F` | `F` | `T` | `F` | `T` | `*` |
| `2` | `2` | `F` | `F` | `T` | `T` | `T` | `*` |

**Final Output for `n = 3`:**
```text
***
* *
***
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the hollow square star pattern.
    void pattern21(int n) {
        // Visit each row from top to bottom.
        for (int i = 0; i < n; i++) {
            // Visit each position from left to right.
            for (int j = 0; j < n; j++) {
                // Print a star if this position is on any border.
                if (i == 0 || j == 0 || i == n - 1 || j == n - 1) {
                    cout << "*";
                }
                // Leave the inside of the square empty.
                else {
                    cout << " ";
                }
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }
};

// Driver code
int main() {
    int N = 5;
    Solution sol;
    sol.pattern21(N);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — there are `N` rows with `N` positions in each row. Every cell `(i, j)` is checked once in `O(1)` time, giving `N * N` operations overall.
- **Space Complexity:** `O(1)` — only a fixed number of variables (`i`, `j`, `n`) are used. Characters are printed directly without storing the grid.

---

### Approach 3: Prebuilt Row Strings (I/O-Optimized Variant)

#### Thought Process
Since the output itself contains `N^2` characters, no algorithm can beat `O(N^2)` time asymptotically. However, for very large `N`, we can reduce constant-factor overhead (eliminating `N^2` branch checks and `N^2` individual `cout` calls) by constructing the two unique row templates once:
- `borderRow`: `n` stars (`string(n, '*')`)
- `middleRow`: `*` + `(n - 2)` spaces + `*` (only constructed/used when `n > 2`)

Then print each full row string in a single `cout` call.

#### Step-by-Step Dry Run (`n = 4`)
- `borderRow` = `"****"`
- `middleRow` = `"*" + "  " + "*"` = `"*  *"`
- Print `borderRow` -> `****`
- Loop `n - 2 = 2` times: print `middleRow` -> `*  *`, `*  *`
- Print `borderRow` -> `****`

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    // I/O-optimized variant using reusable row strings
    void pattern21(int n) {
        if (n <= 0) return;

        string borderRow(n, '*');
        cout << borderRow << "\n";

        if (n == 1) return;

        if (n > 2) {
            string middleRow = "*" + string(n - 2, ' ') + "*";
            for (int i = 0; i < n - 2; i++) {
                cout << middleRow << "\n";
            }
        }

        cout << borderRow << "\n";
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern21(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — writing `N` rows of length `N` still takes `O(N^2)` total output operations, though with much lower per-character overhead.
- **Space Complexity:** `O(N)` — storing `borderRow` and `middleRow` requires space proportional to the width `N`.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| Row-by-Row Decomposition | `O(N^2)` | `O(1)` | Intuitive row structure, avoids 4-way `if` inside inner loop, slightly more code |
| Coordinate Boundary Check (Optimal) | `O(N^2)` | `O(1)` | Shortest, cleanest, generalizes directly to 2D grid/matrix problems |
| Prebuilt Row Strings | `O(N^2)` | `O(N)` | Fewer `cout` calls and branches for large `N`, but uses `O(N)` auxiliary space |

---

## 5. Edge Cases & Interview Pitfalls

1. **`n = 1` (Single Star):**
   - Only one position `(0, 0)` exists, and it satisfies all four conditions (`i == 0`, `j == 0`, `i == n - 1`, `j == n - 1`) simultaneously.
   - Because all four checks share one `if` body, `(0, 0)` is visited once and prints exactly one `*`.
   - *Pitfall in Approach 3:* Forgetting `if (n == 1) return;` causes two lines of `*` to be printed instead of one.

2. **`n = 2` (No Hollow Interior):**
   - Every cell `(0,0)`, `(0,1)`, `(1,0)`, `(1,1)` lies on the border, so `n - 2 = 0` spaces are printed. Output is a solid `2 x 2` block of stars.

3. **Using `&&` instead of `||`:**
   - Writing `if (i == 0 && j == 0 && ...)` is always false for `n >= 2` and prints only spaces. Even pairing them incorrectly (`(i == 0 || i == n - 1) && (j == 0 || j == n - 1)`) prints **only the 4 corners**, not the full border.

> [!WARNING]
> **Common predicate bugs on the border check:**
> ```diff
> - if ((i == 0 || i == n - 1) && (j == 0 || j == n - 1)) // Bug: prints 4 corners only
> - if (i == 0 || j == 0 || i == n || j == n)             // Bug: off-by-one (0-indexed!)
> + if (i == 0 || j == 0 || i == n - 1 || j == n - 1)     // Fix: full n x n frame
> ```

4. **Off-by-One Border Index:**
   - Using 0-based indexing (`0` to `n - 1`), the last row and column are `n - 1`, **not** `n`. Checking `i == n` or `j == n` leaves the bottom and right edges completely blank.

5. **Forgetting Interior Spaces:**
   - Omitting the `else { cout << " "; }` branch prints `**` for every middle row instead of keeping the right edge aligned beneath the top and bottom edges.

6. **Using `endl` vs `"\n"`:**
   - `endl` flushes the output buffer on every line. For small patterns this makes no visible difference, while `"\n"` is faster when printing thousands of rows.

---

## 6. Quick Revision Summary

- **Mental Model:** Hollow square = `n x n` picture frame (solid outline, empty interior).
- **Golden Condition (0-indexed):** `i == 0 || j == 0 || i == n - 1 || j == n - 1` prints `*`; otherwise print `" "`.
- **Interior Width:** Every middle row holds `1` star, `n - 2` spaces, and `1` star.
- **Key Edge Cases:** `n = 1` prints a single `*`; `n = 2` has zero interior cells (prints solid `2 x 2`).
- **Complexity:** `O(N^2)` time (every cell in the `N x N` grid is output), `O(1)` auxiliary space.