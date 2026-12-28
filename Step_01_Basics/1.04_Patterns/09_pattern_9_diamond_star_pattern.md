# Pattern 9: Diamond Star Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-9?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `symmetry`, `pattern-printing`, `modular-decomposition`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a centered diamond-shaped star (`*`) pattern consisting of **`2 * n` rows**.

- The first and last rows contain a single star (`*`).
- The two middle rows are identical and form the widest part of the diamond (`2 * n - 1` stars each).
- Use **leading spaces** to center-align every row, with **no spaces between stars** and **no trailing spaces** required.
- Each row must end with a newline.

### Constraints
- `1 <= n <= 100` (typical competitive/interview constraint; works for `n = 0` by printing nothing)

### Sample Input & Output

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
   *
  ***
 *****
*******
*******
 *****
  ***
   *
```
- **Explanation:** The upper 4 rows have `1, 3, 5, 7` stars. The lower 4 rows have `7, 5, 3, 1` stars. Leading spaces (`3, 2, 1, 0` and `0, 1, 2, 3`) keep every row centered.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
 *
***
***
 *
```
- **Explanation:** Upper half prints `1` then `3` stars; lower half prints `3` then `1` stars, totaling `4` rows.

---

## 2. Intuition & Pattern Recognition

When a pattern looks complex, the fastest way to solve it is **vertical decomposition**: split the shape along its horizontal line of symmetry.

Pattern 9 is literally two previously solved patterns stacked together:
1. **Upper Half (`n` rows):** An **Erect Star Pyramid** ([Pattern 7](07_pattern_7_centered_star_pyramid.md)), where stars grow from `1` up to `2 * n - 1`.
2. **Lower Half (`n` rows):** An **Inverted Star Pyramid** ([Pattern 8](08_pattern_8_inverted_star_pyramid.md)), where stars shrink from `2 * n - 1` down to `1`.

### Why does the widest row appear twice?
- The last row (`i = n - 1`) of the erect pyramid prints `0` spaces and `2 * n - 1` stars.
- The first row (`i = 0`) of the inverted pyramid also prints `0` spaces and `2 * n - 1` stars.
- Together, they naturally form the `2 * n` rows required by the problem.

```mermaid
flowchart TD
    D["pattern9(n): Print 2*n Rows"] --> U["Upper Half: erect_pyramid(n) [Pattern 7, 1..2n-1 stars]"]
    U --> S["Seam: Identical (2*n - 1)-Star Center Row Repeats Twice"]
    S --> L["Lower Half: inverted_pyramid(n) [Pattern 8, 2n-1..1 stars]"]
```

![Pattern 9 diamond composition combining Pattern 7 erect and Pattern 8 inverted pyramids](./assets/09_pattern_9_diamond_composition.svg)

> [!IMPORTANT]
> **Vertical Composition:** Because the bottom row of Pattern 7 and top row of Pattern 8 are identical (`0` leading spaces, `2 * n - 1` stars), stacking both helper functions creates the exact `2 * n`-row diamond with zero middle-row index adjustments.

```text
Row Index | Visual (n = 4)  | Leading Spaces | Stars
----------+-----------------+----------------+------
  i = 0   |    *            |       3        |   1     \
  i = 1   |   ***           |       2        |   3      |-- Erect Pyramid (Pattern 7)
  i = 2   |  *****          |       1        |   5      |
  i = 3   | *******         |       0        |   7     /
----------+-----------------+----------------+------
  i = 0   | *******         |       0        |   7     \
  i = 1   |  *****          |       1        |   5      |-- Inverted Pyramid (Pattern 8)
  i = 2   |   ***           |       2        |   3      |
  i = 3   |    *            |       3        |   1     /
```

---

## 3. Approaches

### Approach 1: Unified Single-Loop with Mirror Index (Compact)

#### Thought Process
Instead of writing two separate outer loops, we can run a single outer loop for `row` from `0` to `2 * n - 1`.
- For the upper half (`row < n`), the effective pyramid index is `i = row`.
- For the lower half (`row >= n`), we mirror the index back down: `i = 2 * n - 1 - row`.

Using this single mirrored index `i` (which goes `0, 1, ..., n - 1, n - 1, ..., 1, 0`), **one** formula handles both halves:
- Leading spaces: `n - i - 1`
- Stars: `2 * i + 1`

#### Step-by-Step Dry Run (`n = 3`)

| `row` (`0..5`) | Condition (`row < 3`) | Mirrored `i` | Spaces (`3 - i - 1`) | Stars (`2 * i + 1`) | Printed Row |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `0` | True | `0` | `2` | `1` | `  *` |
| `1` | True | `1` | `1` | `3` | ` ***` |
| `2` | True | `2` | `0` | `5` | `*****` |
| `3` | False | `6 - 1 - 3 = 2` | `0` | `5` | `*****` |
| `4` | False | `6 - 1 - 4 = 1` | `1` | `3` | ` ***` |
| `5` | False | `6 - 1 - 5 = 0` | `2` | `1` | `  *` |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void pattern9(int n) {
        // Single loop covering all 2 * n rows
        for (int row = 0; row < 2 * n; row++) {
            // Mirror row index around the horizontal center
            int i = (row < n) ? row : (2 * n - 1 - row);

            // Print leading spaces: n - i - 1
            for (int j = 0; j < n - i - 1; j++) {
                cout << " ";
            }

            // Print stars: 2 * i + 1
            for (int j = 0; j < 2 * i + 1; j++) {
                cout << "*";
            }

            // Move to the next line
            cout << "\n";
        }
    }
};
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Prints `2 * N^2` stars and `N * (N - 1)` spaces across `2 * N` rows.
- **Space Complexity:** `O(1)` — Uses only loop counters and prints directly to standard output.

---

### Approach 2: Modular Decomposition — Erect + Inverted Pyramids (Optimal Readability)

#### Thought Process
In software engineering and interviews, breaking a problem into reusable helper functions (`erect_pyramid(n)` and `inverted_pyramid(n)`) makes the intent immediately obvious and avoids tricky index-mirroring arithmetic.

1. **`erect_pyramid(n)` (Upper `n` rows, `i` from `0` to `n - 1`):**
   - **Leading spaces:** Top row needs `n - 1` spaces; bottom row needs `0`. Moving down `i` rows removes `i` spaces -> `(n - 1) - i = n - i - 1`.
   - **Stars:** Top row has `1` star; each subsequent row adds `2` stars (one on each side) -> `2 * i + 1`.
2. **`inverted_pyramid(n)` (Lower `n` rows, `i` from `0` to `n - 1`):**
   - **Leading spaces:** Top row of the lower half is the widest row (`0` spaces); each row down adds `1` space -> `i`.
   - **Stars:** Starts at the widest count `2 * n - 1` and loses `2` stars per row -> `(2 * n - 1) - 2 * i = 2 * n - (2 * i + 1)`.

#### Step-by-Step Dry Run (`n = 4`)

**Phase 1: `erect_pyramid(4)`**

| `i` | Spaces (`4 - i - 1`) | Stars (`2 * i + 1`) | Output Line |
| :--- | :--- | :--- | :--- |
| `0` | `3` | `1` | `   *` |
| `1` | `2` | `3` | `  ***` |
| `2` | `1` | `5` | ` *****` |
| `3` | `0` | `7` | `*******` |

**Phase 2: `inverted_pyramid(4)`**

| `i` | Spaces (`i`) | Stars (`8 - (2 * i + 1)`) | Output Line |
| :--- | :--- | :--- | :--- |
| `0` | `0` | `7` | `*******` |
| `1` | `1` | `5` | ` *****` |
| `2` | `2` | `3` | `  ***` |
| `3` | `3` | `1` | `   *` |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the diamond by combining two pyramids.
    void pattern9(int n) {
        // Print the upper half.
        erect_pyramid(n);
        // Print the lower half.
        inverted_pyramid(n);
    }

private:
    // Print the erect pyramid (Pattern 7).
    void erect_pyramid(int n) {
        // Process rows using indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Print n - i - 1 leading spaces.
            for (int j = 0; j < n - i - 1; j++) {
                cout << " ";
            }
            // Print 2 * i + 1 stars in the current row.
            for (int j = 0; j < 2 * i + 1; j++) {
                cout << "*";
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }

    // Print the inverted pyramid (Pattern 8).
    void inverted_pyramid(int n) {
        // Process rows using indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Print i leading spaces.
            for (int j = 0; j < i; j++) {
                cout << " ";
            }
            // Print 2 * n - (2 * i + 1) stars in the current row.
            for (int j = 0; j < 2 * n - (2 * i + 1); j++) {
                cout << "*";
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
    sol.pattern9(N);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Both pyramids combined print `2 * (1 + 3 + ... + (2 * N - 1)) = 2 * N^2` stars and `2 * (0 + 1 + ... + (N - 1)) = N * (N - 1)` leading spaces. Total operations scale quadratically with `N`.
- **Space Complexity:** `O(1)` — Only a fixed number of integer loop variables are allocated; output is streamed directly.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Unified Single-Loop (Mirror Index)** | `O(N^2)` | `O(1)` | Fewer lines of code, avoids duplicate inner loops, but mirror index expression `2 * n - 1 - row` is slightly less intuitive to read at a glance. |
| **Modular Two-Pyramid Decomposition** | `O(N^2)` | `O(1)` | Best clarity and modularity; directly reuses Pattern 7 and Pattern 8 logic, making debugging and maintenance effortless. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Valid Input (`n = 1`):**
   - Upper pyramid prints 1 row (`*`), lower pyramid prints 1 row (`*`). Total output is two rows of `*` (not a single `*`).
2. **Zero Input (`n = 0`):**
   - Both `for (int i = 0; i < 0; i++)` loops fail immediately, safely printing nothing without crashing.
3. **Accidentally Printing Trailing Spaces:**
   - Online judges often do strict string comparison per line. Only print **leading** spaces (`n - i - 1` or `i`), never trailing spaces after the stars.
4. **Off-by-One in Inverted Star Count:**
   - A common mistake is writing `2 * n - 2 * i + 1` instead of `2 * n - (2 * i + 1)` (missing parentheses). Without parentheses, `i = 0` prints `2 * n + 1` stars instead of `2 * n - 1`, misaligning the entire lower half.

> [!WARNING]
> **Parentheses Fix in Lower Half:**
> ```diff
> - for (int j = 0; j < 2 * n - 2 * i + 1; j++) {   // BUG: prints 2*n + 1 stars at i = 0!
> + for (int j = 0; j < 2 * n - (2 * i + 1); j++) { // FIX: prints 2*n - 1 stars at i = 0
>       cout << "*";
>   }
> ```
5. **Merging the Middle Row Mistake:**
   - Some variants ask for `2 * n - 1` total rows (single middle peak). Always verify whether the prompt asks for **`2 * n` rows** (duplicate middle row, as in Pattern 9) or **`2 * n - 1` rows** (where `inverted_pyramid` starts at `i = 1`).

---

## 6. Quick Revision Summary

- **Core Trick:** Diamond (`2 * n` rows) = **Erect Pyramid** (`n` rows) + **Inverted Pyramid** (`n` rows).
- **Upper Half (`i = 0 .. n - 1`):** Spaces = `n - i - 1`, Stars = `2 * i + 1`.
- **Lower Half (`i = 0 .. n - 1`):** Spaces = `i`, Stars = `2 * n - (2 * i + 1)`.
- **Middle Rows:** Both middle rows have `0` spaces and `2 * n - 1` stars.
- **Complexity:** `O(N^2)` time (`2 * N^2` stars + `N * (N - 1)` spaces), `O(1)` auxiliary space.