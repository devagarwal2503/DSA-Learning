# Pattern 19: Symmetric Star Pattern (Symmetric Void)

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-19?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01: Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `symmetry`, `star-patterns`, `space-tracking`

---

## 1. Problem Statement & Constraints

Given a positive integer `n`, print a **symmetric star pattern** (often called the **Symmetric Void** or **Hollow Diamond Inside a Rectangle**) containing **`2 * n` rows**, where every row has a constant width of **`2 * n` characters**.

### Rules & Formatting Requirements
- Every row consists of three contiguous segments: a **left star group**, a **middle gap of spaces**, and a **right star group** of the exact same size as the left group.
- Keep the spaces between the two star groups exact — when the gap size is `0`, both star groups merge into a solid line of `2 * n` stars.
- Every row starts with `*` and ends with `*`.
- Print each row on a new line.
- **Total rows:** `2 * n`
- **Total characters per row:** `2 * n` (stars + spaces)

### Constraints
- `n >= 1` (positive integer; typical coding-platform bounds keep `n` small enough to display cleanly in stdout, e.g., `1 <= n <= 50`).

### Sample Input & Output

#### Example 1
**Input:** `n = 4`

**Output:**
```text
********
***  ***
**    **
*      *
*      *
**    **
***  ***
********
```
**Explanation:** The pattern has `2 * 4 = 8` rows. The first and last rows contain `8` stars with no middle gap. Moving inward toward the middle, each row loses `1` star on each side and gains `2` spaces in the middle. The two middle rows each contain `1` star, `6` spaces, and `1` star — both belong in the output.

#### Example 2
**Input:** `n = 2`

**Output:**
```text
****
*  *
*  *
****
```
**Explanation:** The pattern has `2 * 2 = 4` rows. The first and last rows contain `4` stars. Both middle rows contain `1` star, `2` spaces, and `1` star.

---

## 2. Intuition & Pattern Recognition

At first glance, the hollow diamond carved out of the center looks like a 2D geometry problem. The key insight is **row-level decomposition combined with vertical symmetry**.

### Row Invariant
Look at **any single row** in isolation. It always breaks into three parts:

```text
[ left stars ] + [ middle spaces ] + [ right stars ]
     S                  G                  S
```

Because every row maintains the exact same total width `2 * n`, the **conservation invariant** holds on every single line:

```text
2 * S + G = 2 * n
```

Whenever **1 star is removed** from the left group and **1 star is removed** from the right group (`2` stars removed total), the middle gap `G` **must grow by 2 spaces** to preserve the width. The reverse happens in the lower half.

### Vertical Symmetry (Two Identical-Size Halves)
Split the `2 * n` rows right down the horizontal center into two halves of `n` rows each:

![Pattern 19 symmetric void star pattern matrix for n = 4 showing mirror line and iniS state](./assets/19_pattern_19_symmetric_void.svg)

> [!IMPORTANT]
> **Two rules lock this pattern together:**
> - **Conservation invariant:** `2 * S + G = 2 * n` on every row — losing `1` star from each wing adds `2` spaces in the middle.
> - **Duplicate mirror row:** The last upper row and first lower row are identical (`*` + `2 * (n - 1)` spaces + `*`), and **both are printed**, giving `2 * n` rows instead of `2 * n - 1`.

---

## 3. Approaches

### Approach 1: Brute Force (2D Character Grid Buffer)

#### Thought Process
A beginner's first instinct when seeing a fixed `2n x 2n` rectangle with a hollow diamond inside is to allocate a `2n x 2n` grid filled with `' '`, then explicitly paint `'*'` into the left and right wings of each row before printing the entire grid. While intuitive and easy to verify visually, storing the entire pattern in memory wastes `O(N^2)` space because rows are completely independent and only need to be printed once in order.

#### Step-by-Step Dry Run (`n = 3`)
1. Allocate a `6 x 6` grid filled with `' '`.
2. For each upper row `i` in `0..2`, fill `n - i` stars from column `0` (left wing) and from column `2*n - 1` moving inward (right wing).
3. For each lower row `i` in `1..3`, map to grid row `n + i - 1` and fill `i` stars from both left and right edges.
4. Print the `6 x 6` grid row by row.

```text
Grid after painting (n = 3):
col: 0 1 2 3 4 5
r=0: * * * * * *
r=1: * * . . * *
r=2: * . . . . *
r=3: * . . . . *
r=4: * * . . * *
r=5: * * * * * *   ('.' represents ' ')
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    void pattern19(int n) {
        int size = 2 * n;
        // Allocate a (2n x 2n) grid initialized with spaces.
        vector<string> grid(size, string(size, ' '));

        // Paint the upper half: n rows, wings shrink from n down to 1.
        for (int i = 0; i < n; i++) {
            int stars = n - i;
            for (int j = 0; j < stars; j++) {
                grid[i][j] = '*';              // Left wing
                grid[i][size - 1 - j] = '*';   // Right wing
            }
        }

        // Paint the lower half: n rows, wings grow from 1 up to n.
        for (int i = 1; i <= n; i++) {
            int row = n + i - 1;
            for (int j = 0; j < i; j++) {
                grid[row][j] = '*';            // Left wing
                grid[row][size - 1 - j] = '*'; // Right wing
            }
        }

        // Print the completed grid row by row.
        for (const string& row : grid) {
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern19(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — Initializes, paints, and prints a `(2 * N) x (2 * N)` grid (`4 * N^2` cells).
- **Space Complexity:** `O(N^2)` — Stores the entire `2 * N` by `2 * N` character grid in memory.

---

### Approach 2: Optimal (Two-Half Nested Loops with Running Gap `iniS`)

#### Thought Process
We never need to look back at previous rows, so we can stream every character directly to `cout` with `O(1)` extra space.

Build the pattern in **two halves of `n` rows each**, using a running variable `iniS` to track the number of middle spaces:
1. **Upper half (`i = 0` to `n - 1`):**
   - Start with `iniS = 0` (no gap on the first row).
   - Print `n - i` stars (left), `iniS` spaces (middle), and `n - i` stars (right).
   - Increment `iniS += 2` after each row.
2. **Lower half (`i = 1` to `n`):**
   - Reset `iniS = 2 * n - 2` (widest gap: full width `2 * n` minus the `2` end stars).
   - Print `i` stars (left), `iniS` spaces (middle), and `i` stars (right).
   - Decrement `iniS -= 2` after each row.

```mermaid
flowchart TD
    A["Start: Read n, set iniS = 0"] --> B["Upper Half: i = 0 .. n - 1"]
    B --> C["Print (n - i) '*' + iniS ' ' + (n - i) '*'"]
    C --> D["iniS += 2, print '\\n'"]
    D --> E{"i + 1 < n?"}
    E -- Yes --> B
    E -- No --> F["Reset iniS = 2 * n - 2 (exited at 2 * n!)"]
    F --> G["Lower Half: i = 1 .. n"]
    G --> H["Print i '*' + iniS ' ' + i '*'"]
    H --> I["iniS -= 2, print '\\n'"]
    I --> J{"i + 1 <= n?"}
    J -- Yes --> G
    J -- No --> K["Done: 2 * n rows x 2 * n cols"]
```

#### Step-by-Step Dry Run (`n = 3`)

| Half  | Outer `i` | Stars (`left` & `right`) | `iniS` (Before Row) | Printed Row | `iniS` (After Row) |
|-------|-----------|--------------------------|---------------------|-------------|--------------------|
| Upper | `0`       | `3 - 0 = 3`              | `0`                 | `******`    | `2`                |
| Upper | `1`       | `3 - 1 = 2`              | `2`                 | `**  **`    | `4`                |
| Upper | `2`       | `3 - 2 = 1`              | `4`                 | `*    *`    | `6`                |
| Reset | —         | —                        | `2*3 - 2 = 4`       | —           | —                  |
| Lower | `1`       | `1`                      | `4`                 | `*    *`    | `2`                |
| Lower | `2`       | `2`                      | `2`                 | `**  **`    | `0`                |
| Lower | `3`       | `3`                      | `0`                 | `******`    | `-2`               |

Check the row invariant on every row: `2 * stars + iniS == 6` (`2 * 3`).

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the symmetric star pattern.
    void pattern19(int n) {
        // Begin the upper half with no middle spaces.
        int iniS = 0;

        // Print the n rows of the upper half.
        for (int i = 0; i < n; i++) {
            // Print the left group of stars.
            for (int j = 1; j <= n - i; j++) {
                cout << "*";
            }

            // Print the middle spaces.
            for (int j = 0; j < iniS; j++) {
                cout << " ";
            }

            // Print the same number of stars on the right.
            for (int j = 1; j <= n - i; j++) {
                cout << "*";
            }

            // Increase the middle gap for the next row.
            iniS += 2;

            // Start a new line after completing the row.
            cout << '\n';
        }

        // Begin the lower half with the widest middle gap.
        iniS = 2 * n - 2;

        // Print the n rows of the lower half.
        for (int i = 1; i <= n; i++) {
            // Print the left group of stars.
            for (int j = 1; j <= i; j++) {
                cout << "*";
            }

            // Print the middle spaces.
            for (int j = 0; j < iniS; j++) {
                cout << " ";
            }

            // Print the same number of stars on the right.
            for (int j = 1; j <= i; j++) {
                cout << "*";
            }

            // Decrease the middle gap for the next row.
            iniS -= 2;

            // Start a new line after completing the row.
            cout << '\n';
        }
    }
};

// Driver code
int main() {
    int N = 5;
    Solution sol;
    sol.pattern19(N);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — There are `2 * N` rows and each row prints exactly `2 * N` characters (`4 * N^2` total character outputs). Printing newlines adds `2 * N` outputs, which does not change the asymptotic bound.
- **Space Complexity:** `O(1)` — Only a fixed number of integer loop/counter variables (`i`, `j`, `iniS`) are used.

---

### Approach 3: Optimal (Unified Single Outer Loop via Pure Formula)

#### Thought Process
In Approach 2, `iniS` is a mutable state variable that has to be incremented, reset, and decremented carefully. If we notice that `spaces = 2 * (n - stars)` holds on **every** row, we can eliminate both the mutable `iniS` variable and the duplicated inner-loop structure.

Using a single outer loop `row` from `0` to `2 * n - 1`:
- If `row < n` (upper half): `stars = n - row`
- If `row >= n` (lower half): `stars = row - n + 1`
- For **every** row: `spaces = 2 * (n - stars)`

#### Step-by-Step Dry Run (`n = 4`)

| `row` | Branch (`row < 4`?) | `stars` | `spaces = 2 * (4 - stars)` | Output |
|-------|---------------------|---------|----------------------------|--------|
| `0`   | Upper               | `4`     | `0`                        | `********` |
| `1`   | Upper               | `3`     | `2`                        | `***  ***` |
| `2`   | Upper               | `2`     | `4`                        | `**    **` |
| `3`   | Upper               | `1`     | `6`                        | `*      *` |
| `4`   | Lower               | `1`     | `6`                        | `*      *` |
| `5`   | Lower               | `2`     | `4`                        | `**    **` |
| `6`   | Lower               | `3`     | `2`                        | `***  ***` |
| `7`   | Lower               | `4`     | `0`                        | `********` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    void pattern19(int n) {
        int totalRows = 2 * n;

        for (int row = 0; row < totalRows; row++) {
            // Compute star count for one side directly from row index.
            int stars = (row < n) ? (n - row) : (row - n + 1);
            // Total width is always 2 * n, so gap follows the invariant.
            int spaces = 2 * (n - stars);

            for (int j = 0; j < stars; j++) cout << '*';
            for (int j = 0; j < spaces; j++) cout << ' ';
            for (int j = 0; j < stars; j++) cout << '*';

            cout << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern19(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — Prints `2 * N` rows of `2 * N` characters each (`4 * N^2` character prints).
- **Space Complexity:** `O(1)` — Constant extra space with zero mutable gap-state tracking.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
|----------|-----------------|------------------|------------|
| 1. 2D Grid Buffer (Brute Force) | `O(N^2)` | `O(N^2)` | Easy to visualize coordinates, but wastes memory storing output unnecessarily. |
| 2. Two-Half Loops with `iniS` (Optimal) | `O(N^2)` | `O(1)` | Very readable and matches the step-by-step mental model; requires careful reset of `iniS`. |
| 3. Unified Loop with Formula (Optimal) | `O(N^2)` | `O(1)` | Cleanest and least error-prone (DRY, no mutable `iniS` state); slightly denser index math. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Smallest valid input (`n = 1`):**
   - Expected output is **two rows**, each containing `**` with zero middle spaces (`2 * 1 - 2 = 0`):
     ```text
     **
     **
     ```
   - Both halves run once (`i = 0` in upper, `i = 1` in lower), producing the required `2 * n = 2` rows.
2. **Forgetting to duplicate the middle row:**
   - A very common mistake is starting the lower half at `i = 2` or stopping the upper half at `i < n - 1`, which outputs `2 * n - 1` rows instead of `2 * n`. This pattern explicitly requires **both** narrowest middle rows.
3. **Wrong `iniS` reset value:**
   - After the upper half finishes, `iniS` has been incremented to `2 * n` (one step past the widest gap). You **must** reset it to `2 * n - 2` before starting the lower half. Forgetting the reset — or resetting to `2 * n` — shifts the entire lower half out of alignment by `2` spaces.

> [!WARNING]
> **Three classic bugs in the two-half `iniS` implementation:**
> ```diff
> - iniS += 1;            // Bug: removing 1 star from EACH wing frees 2 spaces
> + iniS += 2;
> - // (forgot reset)     // Bug: iniS exited upper half at 2 * n, shifting lower half
> + iniS = 2 * n - 2;     // Reset to widest valid gap (matches last upper row)
> - for (int i = 2; i <= n; i++) {  // Bug: drops mirrored row -> 2*n - 1 rows
> + for (int i = 1; i <= n; i++) {  // Prints both middle rows -> 2*n rows
> ```
4. **Updating `iniS` by `1` instead of `2`:**
   - Losing `1` star on the **left** AND `1` star on the **right** removes `2` stars per row. Updating `iniS` by `1` breaks the right edge of the rectangle.
5. **Mixing up 0-based and 1-based bounds:**
   - Notice in Approach 2 that the upper loop is `0`-based (`i = 0; i < n`) while the lower loop is `1`-based (`i = 1; i <= n`). Off-by-one errors here cause missing or extra rows.
6. **Using `endl` inside tight loops:**
   - `endl` flushes the output buffer on every row. Prefer `'\n'` for better I/O performance in larger outputs.

---

## 6. Quick Revision Summary

- **Shape:** `2 * n` rows, constant width `2 * n` characters per row.
- **Row invariant:** `leftStars == rightStars == S`, `spaces == G`, and `2 * S + G == 2 * n`.
- **Two halves:** Upper half shrinks `S` from `n -> 1` while `G` grows from `0 -> 2n - 2`; lower half reverses `S` from `1 -> n` while `G` shrinks from `2n - 2 -> 0`.
- **Mirror line:** Both narrowest rows (`*` + `2n - 2` spaces + `*`) **are printed**.
- **Formula shortcut:** `stars = (row < n) ? (n - row) : (row - n + 1)` and `spaces = 2 * (n - stars)`.
- **Complexity:** `O(N^2)` time, `O(1)` auxiliary space.