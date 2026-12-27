# Pattern 7: Centered Star Pyramid

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-7?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `symmetry`, `leading-spaces`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **centered pyramid of stars (`*`)** containing `n` rows.

- The pyramid has a **single star** at the top (row 0) and its **widest row** at the bottom (row `n - 1`).
- Use **leading spaces** to maintain centered alignment, with **no spaces between the stars**.
- Place each row on a new line. (Trailing spaces after the stars are not required.)

### Constraints
- `1 <= n <= 10^3` (typical constraint for `O(N^2)` console pattern problems)

### Sample Inputs & Outputs

#### Example 1
- **Input:** `n = 4`
- **Output:**
```text
   *
  ***
 *****
*******
```
- **Explanation:** The four rows contain `1`, `3`, `5`, and `7` stars respectively. They begin with `3`, `2`, `1`, and `0` leading spaces so that each row remains centered above the widest row.

#### Example 2
- **Input:** `n = 2`
- **Output:**
```text
 *
***
```
- **Explanation:** Row 0 has `1` leading space followed by `1` star. Row 1 has `0` leading spaces followed by `3` stars. The top star sits directly above the middle star of the second row.

---

## 2. Intuition & Pattern Recognition

When approaching any 2D pattern problem, break each row down into its **visual components** from left to right and express their counts as a function of the **row index `i`** (0-indexed, from `0` to `n - 1`) and **`n`**.

For Pattern 7, each row consists of two sequential parts:
1. **Leading Spaces (` `):** Needed to push the shorter upper rows toward the center.
2. **Consecutive Stars (`*`):** Expanding symmetrically by `1` star on the left and `1` star on the right on every new row.

Let us tabulate the counts for `n = 4`:

| Row Index (`i`) | Leading Spaces | Stars (`*`) | Trailing Spaces (optional/ignored) |
| :---: | :---: | :---: | :---: |
| `0` | `3` | `1` | `3` |
| `1` | `2` | `3` | `2` |
| `2` | `1` | `5` | `1` |
| `3` | `0` | `7` | `0` |
| **General (`i`)** | **`n - i - 1`** | **`2 * i + 1`** | **`n - i - 1`** |

### Key Insights
- **Outer Loop (Rows):** Runs `n` times for `i = 0` to `n - 1`.
- **Sequential Inner Loops:** Unlike a simple triangle that needs one inner loop, a centered pyramid needs **two consecutive inner loops** inside the outer loop:
  - First inner loop prints `n - i - 1` spaces.
  - Second inner loop prints `2 * i + 1` stars.
- **Why `2 * i + 1`?** The first row (`i = 0`) starts with `1` star, and each subsequent row adds `2` stars (one on each side), forming the odd-number sequence `1, 3, 5, 7, ...`.
- **Symmetry Check:** In every row, `(n - i - 1) + (2 * i + 1) + (n - i - 1) = 2 * n - 1`, which equals the width of the bottom-most row.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Current Row"] --> L1["Inner Loop 1 (j < n - i - 1): Print Leading ' '"]
    L1 --> L2["Inner Loop 2 (j < 2 * i + 1): Print '*' Stars"]
    L2 --> NL["Print Newline (endl / '\\n')"]
    NL --> O
```

> [!IMPORTANT]
> Run the two inner loops **sequentially** (one after the other inside row `i`), not nested inside each other—first emit leading spaces, then emit the odd-length star block.

---

## 3. Approaches

### Approach 1: String Construction per Row (Alternative / Higher Space)

#### Thought Process
Instead of writing explicit inner `for` loops to print characters one by one, we can construct the leading spaces and stars for each row using C++'s `std::string(count, char)` constructor and print them together.

#### Step-by-Step Dry Run (`n = 3`)
```text
i = 0: spaces = string(2, ' ') -> "  ",  stars = string(1, '*') -> "*"     => "  *"
i = 1: spaces = string(1, ' ') -> " ",   stars = string(3, '*') -> "***"   => " ***"
i = 2: spaces = string(0, ' ') -> "",    stars = string(5, '*') -> "*****" => "*****"
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    static void pattern7(int n) {
        for (int i = 0; i < n; i++) {
            // Allocate strings of size (n - i - 1) and (2 * i + 1)
            string spaces(n - i - 1, ' ');
            string stars(2 * i + 1, '*');
            cout << spaces << stars << '\n';
        }
    }
};
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`, because constructing and printing the strings across `N` rows processes `N * (N - 1) / 2` spaces and `N^2` stars.
- **Space Complexity:** `O(N)`, because each iteration temporarily allocates `spaces` and `stars` strings whose combined length is up to `2 * N - 1`.

---

### Approach 2: Nested Loops with Direct Character Output (Optimal)

#### Thought Process
To achieve true `O(1)` auxiliary space without any heap allocations per row, we use an outer loop for the `n` rows and two sequential inner `for` loops:
1. **Inner Loop 1:** Prints `' '` for `j = 0` to `n - i - 2` (total `n - i - 1` spaces).
2. **Inner Loop 2:** Prints `'*'` for `j = 0` to `2 * i` (total `2 * i + 1` stars).
3. **Newline:** Prints `'\n'` (or `endl`) after both inner loops finish so the spaces and stars stay on the same line.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 7 centered star pyramid dry run for n = 4](./assets/07_pattern_7_pyramid_sweep.svg)

```text
Row i = 0:
  Spaces loop (j < 4 - 0 - 1 => j < 3): prints "   " (3 spaces)
  Stars loop  (j < 2 * 0 + 1 => j < 1): prints "*"   (1 star)
  Newline: "   *"

Row i = 1:
  Spaces loop (j < 4 - 1 - 1 => j < 2): prints "  "  (2 spaces)
  Stars loop  (j < 2 * 1 + 1 => j < 3): prints "***" (3 stars)
  Newline: "  ***"

Row i = 2:
  Spaces loop (j < 4 - 2 - 1 => j < 1): prints " "     (1 space)
  Stars loop  (j < 2 * 2 + 1 => j < 5): prints "*****" (5 stars)
  Newline: " *****"

Row i = 3:
  Spaces loop (j < 4 - 3 - 1 => j < 0): prints ""        (0 spaces)
  Stars loop  (j < 2 * 3 + 1 => j < 7): prints "*******" (7 stars)
  Newline: "*******"
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the centered star pyramid.
    static void pattern7(int n) {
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
};

int main() {
    int N = 5;
    Solution sol;
    sol.pattern7(N);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`
  - Total spaces printed: `(N - 1) + (N - 2) + ... + 0 = N * (N - 1) / 2`.
  - Total stars printed: `1 + 3 + 5 + ... + (2N - 1) = N^2`.
  - Total operations: `N^2 + N * (N - 1) / 2 = (3N^2 - N) / 2`, which simplifies to `O(N^2)`.
- **Space Complexity:** `O(1)` — only loop control variables (`i`, `j`) are used; characters are streamed directly to `cout` without storing the grid or row strings.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **String Construction (`std::string`)** | `O(N^2)` | `O(N)` | Slightly more concise syntax, but allocates temporary strings on every row. |
| **Sequential Nested Loops (Optimal)** | `O(N^2)` | `O(1)` | Zero extra memory allocations; standard, optimal solution for pattern printing. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Input (`n = 1`):**
   - Spaces loop: `j < 1 - 0 - 1` (`j < 0`) runs `0` times.
   - Stars loop: `j < 2 * 0 + 1` (`j < 1`) runs `1` time.
   - Output is a single `*` with no leading spaces.
2. **Invalid / Zero Input (`n <= 0`):**
   - The outer loop `i < n` does not execute, printing nothing cleanly without crashing.
3. **Off-by-One in Spaces (`n - i` vs `n - i - 1`):**
   - Using `n - i` shifts the entire pyramid one column to the right, leaving an unnecessary leading space on the final row (`i = n - 1`). Always verify that the bottom row has `0` leading spaces.

> [!WARNING]
> **Leading-Space Offset Fix (`- 1` Required):**
> ```diff
>   for (int i = 0; i < n; i++) {
> -     for (int j = 0; j < n - i; j++) {     // BUG: bottom row keeps 1 extra space
> +     for (int j = 0; j < n - i - 1; j++) { // FIX: bottom row has 0 leading spaces
>           cout << " ";
>       }
>       for (int j = 0; j < 2 * i + 1; j++) {
>           cout << "*";
>       }
>       cout << endl;
>   }
> ```
4. **Adding Spaces Between Stars (`"* "` instead of `"*"`):**
   - Pattern 7 explicitly requires **no spaces between stars**. Printing `"* "` doubles the width of the star block and breaks alignment unless the leading-space formula is also adjusted.
5. **Printing Trailing Spaces:**
   - Adding a third inner loop for trailing spaces (`n - i - 1`) is unnecessary for terminal alignment and can cause Presentation Error on strict online judges.

---

## 6. Quick Revision Summary

- **Structure per row `i` (`0` to `n - 1`):** `[Leading Spaces] -> [Stars] -> [Newline]`.
- **Leading spaces formula:** `n - i - 1` (decreases `n - 1, n - 2, ..., 0`).
- **Stars formula:** `2 * i + 1` (increases `1, 3, 5, ..., 2n - 1`).
- **Loop layout:** 1 outer loop + 2 **sequential** (not nested inside each other) inner loops.
- **Complexity:** `O(N^2)` time (sum of first `N` odd numbers is `N^2`) and `O(1)` auxiliary space.