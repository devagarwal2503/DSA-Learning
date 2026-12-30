# Pattern 22: Nested Number Square Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-22?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `distance-transform`, `concentric-rings`, `coordinate-geometry`, `chebyshev-distance`

---

## 1. Problem Statement & Constraints

Given a positive integer `n`, print a **nested (concentric) number square pattern** containing `2 * n - 1` rows and `2 * n - 1` columns.

- The numbers form concentric square layers (rings).
- The **outermost layer** contains `n`.
- Each layer moving inward decreases the number by `1`, until the **center** contains `1`.
- **Formatting requirement:** Print **one space after every number**, including the last number in each row, and start a new line after each completed row.

### Constraints
- `1 <= n` (positive integer; typical judge constraints keep `n` small enough to fit output size, e.g., `1 <= n <= 50`).
- **Expected Time Complexity:** `O(N^2)`
- **Expected Space Complexity:** `O(1)`

### Sample Input / Output

**Example 1**
- **Input:** `n = 4`
- **Output:** (`7` rows, `7` numbers per row, trailing space after each number)
```text
4 4 4 4 4 4 4 
4 3 3 3 3 3 4 
4 3 2 2 2 3 4 
4 3 2 1 2 3 4 
4 3 2 2 2 3 4 
4 3 3 3 3 3 4 
4 4 4 4 4 4 4 
```
- **Explanation:** The outermost border consists of `4`s. Inside it are square rings of `3`s and `2`s, surrounding a single `1` at the exact center `(3, 3)`.

**Example 2**
- **Input:** `n = 2`
- **Output:** (`3` rows, `3` numbers per row, trailing space after each number)
```text
2 2 2 
2 1 2 
2 2 2 
```
- **Explanation:** Eight `2`s form the outer border, and the single interior cell `(1, 1)` contains `1`.

---

## 2. Intuition & Pattern Recognition

### Why the Grid Size is `2 * n - 1`
Think of building the square outward from its center:
- `n = 1`: A single `1` forms a `1 x 1` square.
- `n = 2`: Wrapping a ring of `2`s around it adds `1` row above, `1` row below, `1` column left, and `1` column right -> `3 x 3` square.
- `n = 3`: Wrapping a ring of `3`s adds another `2` rows and `2` columns -> `5 x 5` square.

To reach layer `n` from the central `1`, we wrap `n - 1` additional layers:
- `size = 1 + 2 * (n - 1) = 2 * n - 1`

Another way to see this is looking across the middle row for `n = 4`:
`4 3 2 1 2 3 4` -> `n` values going down (`4, 3, 2, 1`) plus `n - 1` values going back up (`2, 3, 4`), which equals `n + (n - 1) = 2 * n - 1`.

### The Key Insight: Coordinate-to-Value Mapping
Most beginners try to track left/right/top/bottom boundaries and split the pattern into upper/lower triangles. That gets messy quickly.

Instead, ask a single local question for any cell `(i, j)`:
> **Which concentric layer does cell `(i, j)` belong to?**

Think of an **onion** or a **target board**. A cell's layer is simply **how many steps inward it lies from the nearest outer border** (`top`, `bottom`, `left`, or `right`).

```text
          top = i
             ^
             |
left = j <--(i,j)--> right = (size - 1) - j
             |
             v
    bottom = (size - 1) - i
```

- Why take the **minimum** of the four border distances?  
  Because a cell on the very top row belongs to the outermost layer (`n`), even if it sits in the middle horizontally. Its `top` distance is `0`, so it is still touching a border. A cell only graduates to an inner layer once it is at least `k` steps away from **every** border.
- Once we have `nearest = min(top, bottom, left, right)`:
  - `nearest = 0` -> outermost ring -> print `n - 0 = n`
  - `nearest = 1` -> one ring inward -> print `n - 1`
  - `nearest = n - 1` -> center cell -> print `n - (n - 1) = 1`

So the entire pattern collapses into a single closed-form formula:
```text
value(i, j) = n - min(i, j, size - 1 - i, size - 1 - j)
```

```mermaid
flowchart TD
    A["Start: Read n, set size = 2 * n - 1"] --> B["Outer loop: i = 0 .. size - 1"]
    B --> C["Inner loop: j = 0 .. size - 1"]
    C --> D["top=i, bot=size-1-i, left=j, right=size-1-j"]
    D --> E["nearest = min(top, bot, left, right)"]
    E --> F["Print (n - nearest) + ' '"]
    F --> G{"j + 1 < size?"}
    G -- Yes --> C
    G -- No --> H["Print newline '\\n'"]
    H --> I{"i + 1 < size?"}
    I -- Yes --> B
    I -- No --> J["Done: (2n - 1)^2 cells printed"]
```

> [!IMPORTANT]
> **Why `min` for borders vs `max` for center?** Touching *any* single outer border puts `(i, j)` in ring `n` (`min = 0`). Equivalently, being far from the center along *either* axis puts it in an outer ring (`max(|i - c|, |j - c|)`).

---

## 3. Approaches

### Approach 1: Brute Force (2D Matrix Layer Filling)

#### Thought Process
Simulate the exact visual description of the problem: allocate a `size x size` 2D vector, then peel layers from outside to inside (`layer = 0` to `n - 1`). For each layer, fill its top row, bottom row, left column, and right column with `n - layer`. Finally, print the matrix row by row.

This is easy to picture, but it allocates unnecessary `O(N^2)` memory when every cell's value can actually be computed on the fly.

#### Step-by-Step Dry Run (`n = 3`, `size = 5`)
- `layer = 0` (`start = 0, end = 4`, fill value = `3`):
  Fills the outer border of the `5 x 5` matrix with `3`.
- `layer = 1` (`start = 1, end = 3`, fill value = `2`):
  Fills the inner `3 x 3` border with `2`.
- `layer = 2` (`start = 2, end = 2`, fill value = `1`):
  Fills the center cell `(2, 2)` with `1`.

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    void pattern22(int n) {
        if (n <= 0) return;

        int size = 2 * n - 1;
        vector<vector<int>> grid(size, vector<int>(size, 0));

        // Fill concentric rings from outermost (layer = 0) to center (layer = n - 1).
        for (int layer = 0; layer < n; layer++) {
            int start = layer;
            int end = size - 1 - layer;
            int value = n - layer;

            // Fill top and bottom edges of the current ring.
            for (int col = start; col <= end; col++) {
                grid[start][col] = value;
                grid[end][col] = value;
            }

            // Fill left and right edges of the current ring.
            for (int row = start + 1; row < end; row++) {
                grid[row][start] = value;
                grid[row][end] = value;
            }
        }

        // Print the completed grid.
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << grid[i][j] << " ";
            }
            cout << endl;
        }
    }
};
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — each cell in the `(2 * N - 1) x (2 * N - 1)` matrix is written once and printed once.
- **Space Complexity:** `O(N^2)` — stores the entire 2D grid in memory before printing.

---

### Approach 2: Optimal (Four-Border Distance Transform — Striver's Approach)

#### Thought Process
Because output is printed sequentially from top-to-bottom and left-to-right, we never need to store the grid in memory. Inside a nested loop visiting every `(i, j)` for `0 <= i, j < size`:
1. Compute the distance to each of the four borders:
   - `top = i`
   - `bottom = size - 1 - i`
   - `left = j`
   - `right = size - 1 - j`
2. Find the smallest distance: `nearest = min(min(top, bottom), min(left, right))`.
3. Subtract it from `n` to get the cell's ring value: `value = n - nearest`.
4. Print `value` followed by a single space, and print a newline after each row.

#### Step-by-Step Dry Run (`n = 4`, `size = 7`, `size - 1 = 6`)

| Cell `(i, j)` | `top` (`i`) | `bottom` (`6 - i`) | `left` (`j`) | `right` (`6 - j`) | `nearest` | Printed (`4 - nearest`) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `(0, 3)` | `0` | `6` | `3` | `3` | `0` | `4` |
| `(1, 2)` | `1` | `5` | `2` | `4` | `1` | `3` |
| `(2, 4)` | `2` | `4` | `4` | `2` | `2` | `2` |
| `(3, 3)` | `3` | `3` | `3` | `3` | `3` | `1` |
| `(6, 6)` | `6` | `0` | `6` | `0` | `0` | `4` |

![Pattern 22 concentric number square heatmap for n = 4 showing border distance and Chebyshev formulas](./assets/22_pattern_22_concentric_rings.svg)

#### Clean Commented C++ Code
```cpp
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    // Print the nested number square pattern.
    void pattern22(int n) {
        // The square has (2 * n - 1) rows and columns.
        int size = 2 * n - 1;

        // Visit each row from top to bottom.
        for (int i = 0; i < size; i++) {
            // Visit each column from left to right.
            for (int j = 0; j < size; j++) {
                // Count steps from cell (i, j) to each outer border.
                int top = i;
                int bottom = size - 1 - i;
                int left = j;
                int right = size - 1 - j;

                // Smallest distance identifies how many layers inward we are.
                int nearest = min(min(top, bottom), min(left, right));

                // Each inward layer reduces the number by 1.
                int value = n - nearest;

                // Print the value followed by one space (including last column).
                cout << value << " ";
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }
};

// Driver code
int main() {
    int N = 4;
    Solution sol;
    sol.pattern22(N);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — there are `(2 * N - 1) * (2 * N - 1) = 4N^2 - 4N + 1` cells, and each cell takes `O(1)` work (four subtractions, three comparisons, one subtraction, one print).
- **Space Complexity:** `O(1)` — only a constant number of integer variables are used.

---

### Approach 3: Alternative Optimal (Chebyshev Distance from Center)

#### Thought Process
Notice that measuring distance **inward from the borders** is the exact mirror of measuring **Chebyshev (chessboard king) distance outward from the center**.

- Center coordinates: `center = n - 1`
- Distance from center: `d = max(abs(i - center), abs(j - center))`
  - At center `(n - 1, n - 1)`: `d = 0` -> print `1 + 0 = 1`.
  - One ring out: `d = 1` -> print `1 + 1 = 2`.
  - On the outer border: `d = n - 1` -> print `1 + (n - 1) = n`.

This is mathematically identical to Approach 2 and is a very handy trick in grid/matrix problems (like spiral rings, king moves, or concentric DP states).

#### Step-by-Step Dry Run (`n = 3`, `size = 5`, `center = 2`)
- `(0, 0)`: `max(|0 - 2|, |0 - 2|) = 2` -> `1 + 2 = 3`
- `(1, 2)`: `max(|1 - 2|, |2 - 2|) = 1` -> `1 + 1 = 2`
- `(2, 2)`: `max(|2 - 2|, |2 - 2|) = 0` -> `1 + 0 = 1`
- `(4, 1)`: `max(|4 - 2|, |1 - 2|) = 2` -> `1 + 2 = 3`

#### Clean Commented C++ Code
```cpp
#include <algorithm>
#include <cstdlib>
#include <iostream>

using namespace std;

class Solution {
public:
    void pattern22(int n) {
        int size = 2 * n - 1;
        int center = n - 1;

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                // Chebyshev distance from the center cell (n - 1, n - 1).
                int distFromCenter = max(abs(i - center), abs(j - center));
                cout << (1 + distFromCenter) << " ";
            }
            cout << endl;
        }
    }
};
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — iterates over all `(2 * N - 1)^2` cells with `O(1)` math per cell.
- **Space Complexity:** `O(1)` — constant extra memory.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :---: | :---: | :--- |
| **Brute Force (2D Matrix Layer Filling)** | `O(N^2)` | `O(N^2)` | Mirrors the ring intuition directly, but wastes quadratic memory storing the grid. |
| **Optimal (Four-Border Distance Transform)** | `O(N^2)` | `O(1)` | Striver's approach; most intuitive `O(1)`-space method and avoids `abs()`. |
| **Alternative Optimal (Chebyshev Distance)** | `O(N^2)` | `O(1)` | Shortest formula (`1 + max(|i - c|, |j - c|)`); great reusable trick for center-based grids. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Smallest valid input (`n = 1`):**
   - `size = 2 * 1 - 1 = 1`.
   - Only cell `(0, 0)` is visited; all four border distances are `0`, so `value = 1 - 0 = 1`.
   - Output is `1 ` (with a single trailing space) followed by a newline.
2. **Off-by-one error on `bottom` and `right`:**
   - Using `size - i` instead of `size - 1 - i` is a classic bug. In 0-based indexing, the last valid index is `size - 1`.

> [!WARNING]
> **Three classic bugs in the distance formula:**
> ```diff
> - int bottom = size - i, right = size - j;           // Off-by-one: last index is size - 1
> + int bottom = size - 1 - i, right = size - 1 - j;   // Correct 0-indexed border distance
> - int nearest = max(max(top, bottom), max(left, right)); // Bug: max inverts ring depth
> + int nearest = min(min(top, bottom), min(left, right)); // Fix: min finds closest border
> - cout << value;                                     // Bug: missing required trailing space
> + cout << value << " ";                              // Fix: space after every number
> ```
3. **Confusing `min` with `max`:**
   - Border distance uses `min(top, bottom, left, right)` because touching *any* edge puts you in the outer ring.
   - Center distance (Chebyshev) uses `max(|i - c|, |j - c|)` because being far from the center along *either* axis puts you in an outer ring.
4. **Loop bound set to `n` instead of `2 * n - 1`:**
   - A `n x n` loop only prints a quadrant (plus one cell). Always compute `size = 2 * n - 1`.
5. **Strict trailing-space formatting:**
   - The problem explicitly requires **one space after every number, including the last number in each row**. Do not skip the space on `j == size - 1` or automated judges may mark the output wrong.

---

## 6. Quick Revision Summary

- **Grid dimensions:** `size = 2 * n - 1` (center `1` wrapped by `n - 1` rings on all four sides).
- **Primary formula (border distance):**
  `nearest = min(min(i, size - 1 - i), min(j, size - 1 - j))` -> print `n - nearest`.
- **Dual formula (center distance):**
  `dist = max(abs(i - (n - 1)), abs(j - (n - 1)))` -> print `1 + dist`.
- **Complexity:** `O(N^2)` time, `O(1)` space — compute and stream directly without allocating a 2D array.
- **Formatting check:** `value << " "` on every cell (including last column), newline after each row.
- **Transferable skill:** Anytime a problem asks about concentric layers, rings, or Manhattan/Chebyshev distance on a grid, express cell values directly as a function of `(i, j)` instead of writing nested boundary-tracking loops.