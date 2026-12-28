# Pattern 12: Number Crown Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-12?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `symmetry`, `number-crown`, `space-calculation`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a symmetric **number crown** pattern consisting of `n` rows.

- Each row `i` (1-indexed, from `1` to `n`) has three segments:
  1. **Left group:** Increasing numbers from `1` to `i` (no spaces between digits).
  2. **Middle gap:** A sequence of spaces that starts wide at the top and narrows down to `0` at the bottom row.
  3. **Right group:** Decreasing numbers from `i` down to `1` (no spaces between digits).
- In the final row (`i = n`), the middle gap disappears completely, so the left and right groups meet seamlessly.
- Each row must end with a newline.

**Constraints (Typical):**
- `1 <= n <= 20` (for standard console readability; works for any `n >= 1`, though multi-digit `n >= 10` shifts visual alignment).

**Sample Input 1:**
```text
n = 4
```

**Sample Output 1:**
```text
1      1
12    21
123  321
12344321
```
*(Middle gaps per row: `6`, `4`, `2`, `0` spaces.)*

**Sample Input 2:**
```text
n = 2
```

**Sample Output 2:**
```text
1  1
1221
```
*(Middle gaps per row: `2`, `0` spaces.)*

---

## 2. Intuition & Pattern Recognition

This pattern is a classic **3-phase horizontal composition** inside a single row loop:

```mermaid
flowchart TD
    O["Outer Loop (i = 1 to n, spaces = 2*(n - 1))"] --> L1["Loop 1 (j = 1..i): Print Left Numbers"]
    L1 --> L2["Loop 2 (j = 1..spaces): Print Middle Spaces"]
    L2 --> L3["Loop 3 (j = i..1): Print Right Numbers"]
    L3 --> UP["Print '\\n' + Shrink Gap (spaces -= 2)"]
    UP --> O
```

> [!IMPORTANT]
> **Total Width Invariance:** Every row spans `2 * n` positions (`i` left digits + `spaces` blanks + `i` right digits). Because each new row adds `1` digit to *both* sides (`+2` digits total), the middle gap shrinks by `2` (`spaces -= 2`), starting at `2 * (n - 1)`.

### Key Observations
1. **Total Width Invariance:**
   Look at the bottom row (`i = n`). It has `n` numbers on the left (`1..n`) and `n` numbers on the right (`n..1`), with `0` spaces in between. Assuming single-digit numbers (`n <= 9`), every row has a fixed total width of `2 * n` characters.
2. **Space Calculation:**
   - Row `i` prints `i` numbers on the left and `i` numbers on the right (`2 * i` numbers total).
   - The remaining characters in the `2 * n` width must be spaces:
     `spaces = 2 * n - 2 * i = 2 * (n - i)`
   - At `i = 1`, `spaces = 2 * (n - 1)`.
   - Each time `i` increases by `1`, both the left and right groups gain `1` number (`+2` numbers total), so `spaces` decreases by `2`.
   - At `i = n`, `spaces = 0`.
3. **Symmetry & Duplication of `i`:**
   The current row number `i` appears **twice** in every row—once at the end of the left group and once at the start of the right group. For example, in row `4` (`n = 4`), the left group ends with `4` (`1234`) and the right group starts with `4` (`4321`), producing `12344321`.

---

## 3. Approaches

### Approach 1: Brute Force (2D Character Grid Buffer)

#### Thought Process
Instead of printing directly to the console, we can allocate a 2D grid of size `n x (2 * n)` initialized with `' '` (spaces). For each row `i` (0-indexed `0` to `n - 1`), we fill the first `i + 1` columns from the left and the last `i + 1` columns from the right, then print the entire grid. While intuitive for visualizing coordinates, storing the full grid in memory is unnecessary.

#### Step-by-Step Dry Run (`n = 4`)
Grid dimensions: `4 rows x 8 columns`, initialized with `' '`.
- `row = 0`: `grid[0][0] = '1'`, `grid[0][7] = '1'` -> `"1      1"`
- `row = 1`: `grid[1][0..1] = "12"`, `grid[1][6..7] = "21"` -> `"12    21"`
- `row = 2`: `grid[2][0..2] = "123"`, `grid[2][5..7] = "321"` -> `"123  321"`
- `row = 3`: `grid[3][0..3] = "1234"`, `grid[3][4..7] = "4321"` -> `"12344321"`

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    void pattern12Brute(int n) {
        if (n <= 0) return;

        // Allocate an n x (2*n) grid filled with spaces
        vector<string> grid(n, string(2 * n, ' '));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                char digit = '1' + j; // Works cleanly for single-digit n <= 9
                grid[i][j] = digit;              // Left side
                grid[i][2 * n - 1 - j] = digit;  // Mirrored right side
            }
        }

        // Print the constructed grid
        for (int i = 0; i < n; i++) {
            cout << grid[i] << '\n';
        }
    }
};
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — Filling and printing `N` rows of length `2 * N`.
- **Space Complexity:** `O(N^2)` — Storing the `N x (2 * N)` character buffer in memory.
- **Limitation:** Fails for `n >= 10` if using single `char` digits (`'1' + j`), and wastes `O(N^2)` memory.

---

### Approach 2: Optimal Direct Streaming (Outer Loop + 3 Sequential Inner Loops)

#### Thought Process
We do not need to store any row in memory. We can stream each row directly to `cout` using one outer loop for rows (`i = 1` to `n`) and **three sequential inner loops**:
1. **Left Numbers:** Loop `j` from `1` to `i`, printing `j`.
2. **Middle Spaces:** Loop `j` from `1` to `spaces`, printing `" "`. Initialize `spaces = 2 * (n - 1)` before the outer loop, and decrement `spaces -= 2` at the end of each row. (Alternatively, compute `2 * (n - i)` directly inside each row.)
3. **Right Numbers:** Loop `j` from `i` down to `1`, printing `j`.

#### Step-by-Step Dry Run (`n = 4`)

Initial state: `spaces = 2 * (4 - 1) = 6`.

| Row (`i`) | Left Loop (`1..i`) | Middle Spaces (`1..spaces`) | Right Loop (`i..1`) | Row Output | Updated `spaces` (`-= 2`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `1` | `6` spaces (`"      "`) | `1` | `1      1` | `6 - 2 = 4` |
| `2` | `12` | `4` spaces (`"    "`) | `21` | `12    21` | `4 - 2 = 2` |
| `3` | `123` | `2` spaces (`"  "`) | `321` | `123  321` | `2 - 2 = 0` |
| `4` | `1234` | `0` spaces (`""`) | `4321` | `12344321` | `0 - 2 = -2` (loop ends) |

Visualizing the exact character alignment for `n = 4`:

![Pattern 12 number crown dry run for n = 4 showing 3-segment rows](./assets/12_pattern_12_number_crown.svg)

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the number crown pattern using O(1) extra space.
    void pattern12(int n) {
        // Initial middle gap: 2 * (n - 1) spaces for the first row.
        int spaces = 2 * (n - 1);

        // Outer loop for each row from 1 to n.
        for (int i = 1; i <= n; i++) {
            // 1. Print increasing numbers from 1 to i.
            for (int j = 1; j <= i; j++) {
                cout << j;
            }

            // 2. Print middle spaces (loop skips automatically when spaces == 0).
            for (int j = 1; j <= spaces; j++) {
                cout << " ";
            }

            // 3. Print decreasing numbers from i down to 1.
            for (int j = i; j >= 1; j--) {
                cout << j;
            }

            // Move to the next line and shrink the middle gap by 2.
            cout << '\n';
            spaces -= 2;
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern12(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — In each row `i`, the three inner loops execute `i + 2*(N - i) + i = 2 * N` iterations. Across `N` rows, the total work is `N * (2 * N) = 2 * N^2`, which simplifies to `O(N^2)`.
- **Space Complexity:** `O(1)` — Only a constant number of integer loop variables (`i`, `j`, `spaces`) are used; output is streamed directly.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Brute Force (2D Grid Buffer)** | `O(N^2)` | `O(N^2)` | Easier to reason about via mirror indexing (`2*n - 1 - j`), but wastes memory and breaks on multi-digit `n >= 10`. |
| **Optimal Direct Streaming** | `O(N^2)` | `O(1)` | Optimal memory usage; handles any `n >= 1` cleanly without storing the output buffer. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Zero-Space Guard on the Last Row:**
   When `i = n`, `spaces` becomes `0`. Because the space loop uses `for (int j = 1; j <= spaces; j++)`, `1 <= 0` is immediately `false`, so `0` spaces are printed. Using a `do-while` loop here would be a bug (it would print 1 extra space on the last row).
2. **`n = 1` Edge Case:**
   `spaces = 2 * (1 - 1) = 0`. The single row prints `1` on the left, `0` spaces, and `1` on the right, resulting in `11`.
3. **Off-by-One in Initial Spaces:**
   A common mistake is initializing `spaces = 2 * n` instead of `2 * (n - 1)`. Remember that row `1` already prints `2` numbers (one `1` on the left, one `1` on the right), so `2` positions are occupied.
4. **Loop Termination on Decreasing Right Group:**
   Ensure the third inner loop runs `j >= 1` (and decrements `j--`), not `j > 1` (which would omit the trailing `1`) and not `j <= 1` (infinite/incorrect loop).
5. **Forgetting `spaces -= 2`:**
   Each row adds one digit to the left AND one digit to the right. Decreasing `spaces` by `1` instead of `2` will break the right-side alignment.

> [!WARNING]
> **Initial Gap & Shrink-Rate Fix:**
> ```diff
> - int spaces = 2 * n;       // BUG: leaves 2 extra spaces on row 1
> + int spaces = 2 * (n - 1); // FIX: row 1 already occupies 2 digit slots
>   for (int i = 1; i <= n; i++) {
>       ...
> -     spaces -= 1;          // BUG: only accounts for one side growing
> +     spaces -= 2;          // FIX: both left and right sides gain +1 digit
>   }
> ```

---

## 6. Quick Revision Summary

- **Structure:** 1 outer loop (`i = 1..n`) containing 3 sequential inner loops: `[1..i]`, `[spaces]`, `[i..1]`.
- **Space Formula:** Start with `spaces = 2 * (n - 1)` and decrement `spaces -= 2` after each row (or compute `2 * (n - i)` per row).
- **Row `i` Symmetry:** `i` is printed at the end of the left group and immediately at the start of the right group; on row `n`, they touch (`12344321`).
- **Complexity:** `O(N^2)` Time (`2 * N` characters per row across `N` rows), `O(1)` Space.