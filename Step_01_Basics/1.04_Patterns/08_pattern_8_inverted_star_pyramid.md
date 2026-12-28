# Pattern 8: Centered Inverted Star Pyramid

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-8?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `symmetry`, `space-optimization`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **centered inverted pyramid of stars (`*`)** containing `n` rows.

- The widest row is at the top (row `0`) and contains `2 * n - 1` stars.
- Each subsequent row narrows by losing one star from the left and one star from the right, ending with a single star on the bottom row.
- Leading spaces (`' '`) are used to maintain centered alignment, with **no spaces between stars** and **no trailing spaces** required after the last star on each row.
- Each row must be printed on a new line.

### Constraints
- `1 <= n <= 10^3` (typical competitive programming constraint for `O(N^2)` output).
- Note: When `n = 1`, the output is a single `*` with `0` leading spaces.

### Sample Input & Output

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
*******
 *****
  ***
   *
```
- **Explanation:** The four rows contain `7`, `5`, `3`, and `1` stars respectively. Their leading spaces increase from `0` to `1`, `2`, and `3`, keeping every row centered below the previous row.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
***
 *
```
- **Explanation:** Row `0` has `0` leading spaces and `3` stars. Row `1` has `1` leading space and `1` star, positioned directly beneath the middle star of Row `0`.

---

## 2. Intuition & Pattern Recognition

Pattern problems follow a universal 4-step framework:
1. **Outer loop** controls the number of rows (`n` rows, indexed `i = 0` to `n - 1`).
2. **Inner loops** control what is printed in each column of row `i`.
3. **Connect `i` to column counts** by building a `(row, spaces, stars)` table.
4. **Print a newline** after finishing all parts of row `i`.

### Deriving the Row-by-Row Formula (`n = 4`)

Observe how each row splits into two sequential parts: **leading spaces** followed by **consecutive stars**.

| Row Index (`i`) | Leading Spaces | Stars (`*`) | Visual Alignment |
| :--- | :--- | :--- | :--- |
| `0` | `0` | `7` (`2*4 - 1`) | `*******` |
| `1` | `1` | `5` (`7 - 2`) | ` *****` |
| `2` | `2` | `3` (`5 - 2`) | `  ***` |
| `3` | `3` | `1` (`3 - 2`) | `   *` |

### Key Insights
- **Leading Spaces:** Row `0` needs `0` spaces. Each subsequent row shifts inward by `1` position, so row `i` needs exactly `i` leading spaces.
- **Star Count:** The top row (`i = 0`) has the `n`-th odd number of stars, which is `1 + 2 * (n - 1) = 2 * n - 1`. Each step down removes `1` star from the left and `1` from the right (`2` stars total per row). Thus, after `i` rows, `2 * i` stars have been removed:
  - `stars(i) = (2 * n - 1) - 2 * i = 2 * n - (2 * i + 1)` (equivalently `2 * (n - i) - 1`).
- **Symmetry:** Notice that Pattern 8 is the exact vertical mirror of **Pattern 7 (Centered Star Pyramid)**—instead of `i` going `0 -> n - 1` with stars increasing, the star count decreases from `2 * n - 1` down to `1`.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Row Index"] --> L1["Inner Loop 1 (j < i): Print Leading ' '"]
    L1 --> L2["Inner Loop 2 (j < 2*n - (2*i + 1)): Print '*' Stars"]
    L2 --> NL["Print Newline ('\\n' / endl)"]
    NL --> O
```

> [!IMPORTANT]
> **Vertical Mirror of Pattern 7:** Pattern 7 shrinks spaces (`n - i - 1`) and grows odd stars (`2 * i + 1`); Pattern 8 grows spaces (`i`) and shrinks odd stars (`2 * n - (2 * i + 1)`).

---

## 3. Approaches

### Approach 1: Brute Force (2D Character Grid Simulation)

#### Thought Process
Instead of calculating how many spaces and stars to print on the fly, we can create a 2D canvas (`vector<string>`) of size `n` rows by `2 * n - 1` columns initialized with spaces `' '`. For each row `i`, the stars span from column `left = i` to `right = (2 * n - 2) - i`. After filling the grid, we print each row.

While intuitive for beginners visualizing a 2D coordinate system, storing the entire grid in memory is unnecessary and prints trailing spaces on every row.

#### Step-by-Step Dry Run (`n = 3`)
Grid dimensions: `3` rows x `5` columns (`2 * 3 - 1 = 5`), initialized to `' '`.
```text
Row 0 (i = 0): fill cols [0 .. 4] -> "*****"
Row 1 (i = 1): fill cols [1 .. 3] -> " *** "
Row 2 (i = 2): fill cols [2 .. 2] -> "  *  "
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    static void pattern8Brute(int n) {
        if (n <= 0) return;

        int cols = 2 * n - 1;
        // Allocate an n x (2*n - 1) grid filled with spaces
        vector<string> grid(n, string(cols, ' '));

        for (int i = 0; i < n; i++) {
            int left = i;
            int right = cols - 1 - i;
            for (int j = left; j <= right; j++) {
                grid[i][j] = '*';
            }
        }

        // Print the populated grid
        for (int i = 0; i < n; i++) {
            cout << grid[i] << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern8Brute(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Initializing and printing `N` strings of length `2 * N - 1` takes `N * (2 * N - 1)` operations.
- **Space Complexity:** `O(N^2)` — Storing the `N x (2 * N - 1)` character grid in memory.

---

### Approach 2: Optimal (Direct Row-by-Row Streaming with Nested Loops)

#### Thought Process
We do not need to store the pattern in memory or print trailing spaces. For each row `i` from `0` to `n - 1`, we stream the exact characters directly to standard output using two sequential inner loops:
1. **First inner loop (`j = 0` to `i - 1`):** Prints `i` leading spaces.
2. **Second inner loop (`j = 0` to `2 * n - (2 * i + 1) - 1`):** Prints `2 * n - (2 * i + 1)` stars.
3. Print a newline `'\n'` to finish row `i`.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 8 centered inverted star pyramid dry run for n = 4](./assets/08_pattern_8_inverted_pyramid.svg)

```text
Outer loop i = 0 -> n - 1 (0, 1, 2, 3)

i = 0:
  Spaces loop: j < 0           -> prints 0 spaces: ""
  Stars loop:  j < 8 - 1 = 7   -> prints 7 stars:  "*******"
  Newline                      -> "*******"

i = 1:
  Spaces loop: j < 1           -> prints 1 space:  " "
  Stars loop:  j < 8 - 3 = 5   -> prints 5 stars:  "*****"
  Newline                      -> " *****"

i = 2:
  Spaces loop: j < 2           -> prints 2 spaces: "  "
  Stars loop:  j < 8 - 5 = 3   -> prints 3 stars:  "***"
  Newline                      -> "  ***"

i = 3:
  Spaces loop: j < 3           -> prints 3 spaces: "   "
  Stars loop:  j < 8 - 7 = 1   -> prints 1 star:   "*"
  Newline                      -> "   *"
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the centered inverted star pyramid.
    static void pattern8(int n) {
        // Process rows using 0-based indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // 1. Print i leading spaces.
            for (int j = 0; j < i; j++) {
                cout << " ";
            }

            // 2. Print 2 * n - (2 * i + 1) stars in the current row.
            for (int j = 0; j < 2 * n - (2 * i + 1); j++) {
                cout << "*";
            }

            // 3. Start a new line after completing the row.
            cout << '\n';
        }
    }
};

int main() {
    int N = 5;
    Solution::pattern8(N);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)`
  - Total stars printed across all rows: `(2N - 1) + (2N - 3) + ... + 1 = N^2`.
  - Total leading spaces printed across all rows: `0 + 1 + 2 + ... + (N - 1) = N * (N - 1) / 2`.
  - Combined character outputs: `N^2 + N * (N - 1) / 2`, which simplifies to `O(N^2)`.
- **Space Complexity:** `O(1)` — Only loop counters (`i`, `j`) are used; characters are streamed directly to output without auxiliary storage.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Brute Force (2D Grid)** | `O(N^2)` | `O(N^2)` | Easy to visualize coordinates, but wastes `O(N^2)` memory and outputs unnecessary trailing spaces. |
| **Optimal (Direct Streaming)** | `O(N^2)` | `O(1)` | Optimal memory usage, clean loop bounds, and no trailing spaces—standard interview expectation. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Input (`n = 1`):**
   - `i = 0`: `0` spaces, `2 * 1 - (0 + 1) = 1` star. Outputs `*` followed by a newline. Always verify your formula handles `n = 1` without printing extra spaces.
2. **Invalid / Zero Input (`n <= 0`):**
   - The outer loop `i < n` does not execute, safely printing nothing.
3. **Trailing Spaces Trap:**
   - Online judges (LeetCode/GFG/TakeUForward) compare output line-by-line. Adding a third inner loop to print trailing spaces after the stars will cause a **Wrong Answer (Presentation Error)** on strict judges. Only print leading spaces.
4. **Off-by-One Errors in Star Count:**
   - Using `2 * n - 2 * i` instead of `2 * n - (2 * i + 1)` prints an even number of stars (`8, 6, 4, 2`), breaking center alignment. Remember: centered pyramids always have an **odd** number of stars per row.

> [!WARNING]
> **Odd Star-Count Fix (`(2 * i + 1)`, not `2 * i`):**
> ```diff
>   for (int i = 0; i < n; i++) {
>       for (int j = 0; j < i; j++) cout << " ";
> -     for (int j = 0; j < 2 * n - 2 * i; j++) {       // BUG: prints 8, 6, 4, 2 stars (even width)
> +     for (int j = 0; j < 2 * n - (2 * i + 1); j++) { // FIX: prints 7, 5, 3, 1 stars (odd width)
>           cout << "*";
>       }
>       cout << '\n';
>   }
> ```
5. **Nested vs. Sequential Inner Loops:**
   - Make sure the star loop is **after** the space loop inside the row loop, NOT nested inside the space loop.

---

## 6. Quick Revision Summary

- **Structure:** `n` rows (`i = 0` to `n - 1`), each with **leading spaces** then **stars**.
- **Spaces per row:** `i` (starts at `0`, increments by `1`).
- **Stars per row:** `2 * n - (2 * i + 1)` or `2 * (n - i) - 1` (starts at `2 * n - 1`, decrements by `2`).
- **Complexity:** `O(N^2)` Time (`N^2` stars + `N * (N - 1) / 2` spaces), `O(1)` Space.
- **Golden Rule:** Never print trailing spaces after the stars.