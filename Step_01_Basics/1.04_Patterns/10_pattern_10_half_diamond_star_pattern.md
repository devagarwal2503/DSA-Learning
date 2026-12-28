# Pattern 10: Half-Diamond Star Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-10?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `symmetry`, `half-diamond`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **left-aligned half-diamond star pattern** containing `2 * n - 1` rows.

- The first and last rows contain a single star (`*`).
- The middle row contains `n` stars and appears **only once**.
- The rows above and below the middle row have matching star counts in reverse order.
- Print each row on a separate line, with **no leading spaces** and **no spaces between the stars**.

### Constraints
- `1 <= n <= 100` (typical pattern-printing constraints; `n` is a positive integer)

### Sample Inputs & Outputs

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
*
**
***
****
***
**
*
```
- **Explanation:** The first 4 rows contain `1, 2, 3, 4` stars. The remaining 3 rows contain `3, 2, 1` stars. Total = `2 * 4 - 1 = 7` rows, all left-aligned.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
*
**
*
```
- **Explanation:** Row 1 has 1 star, the middle row (Row 2) has 2 stars (appearing once), and Row 3 has 1 star. Total = `2 * 2 - 1 = 3` rows.

**Example 3 (Minimum Input):**
- **Input:** `n = 1`
- **Output:**
```text
*
```
- **Explanation:** The pattern contains `2 * 1 - 1 = 1` row with 1 star. There are no additional rows below it.

---

## 2. Intuition & Pattern Recognition

This pattern is a vertical composition of two familiar shapes:
1. **Growing Phase (Upper Half):** A right-angled triangle of height `n` (Pattern 2), where row `i` has `i` stars (`1, 2, ..., n`).
2. **Shrinking Phase (Lower Half):** An inverted right-angled triangle of height `n - 1` (Pattern 5), where the star count decreases by 1 each row (`n - 1, n - 2, ..., 1`).

### Key Insights
- **Total Rows:** The growing part has `n` rows (including the widest middle row). The shrinking part has `n - 1` rows because the widest row of `n` stars is printed only once. Together, they form `n + (n - 1) = 2 * n - 1` rows.
- **No Leading Spaces:** Every row starts at column 1 on the left, so we never need an inner loop for spaces.
- **Mirror Symmetry Around Row `n`:** Once `i` crosses `n`, the current row is `i - n` rows below the widest row. Since each step down reduces the star count by 1 from `n`, the star count becomes `n - (i - n) = 2 * n - i`.

```mermaid
flowchart TD
    O["Outer Loop (i = 1 to 2*n - 1)"] --> C{"i > n ?"}
    C -- "No (Growing + Peak)" --> UP["stars = i"]
    C -- "Yes (Shrinking)" --> DN["stars = n - (i - n) = 2*n - i"]
    UP --> IN["Inner Loop (j = 1 to stars): Print '*' + Newline"]
    DN --> IN
    IN --> O
```

> [!IMPORTANT]
> **Pattern 9 vs. Pattern 10:** Pattern 9 repeats its widest middle row twice (`2 * n` rows total), whereas Pattern 10 prints its widest peak row `n` **once** (`2 * n - 1` rows total) and flips via `if (i > n) stars = 2 * n - i;`.

---

## 3. Approaches

### Approach 1: Two Separate Nested Loop Phases (Straightforward)

#### Thought Process
Instead of computing a conditional formula for the star count, we can literally split the problem into two sequential tasks:
1. Print the upper `n` rows (`i = 1` to `n`), printing `i` stars in each row.
2. Print the lower `n - 1` rows (`i = n - 1` down to `1`), printing `i` stars in each row.

This is very intuitive to write because it directly reuses Pattern 2 followed by a `n - 1` sized Pattern 5, though it duplicates the inner printing loop.

#### Step-by-Step Dry Run (`n = 4`)

```text
Phase 1 (Upper Triangle: i = 1 to 4)
  i = 1 -> print 1 '*'  -> *
  i = 2 -> print 2 '*'  -> **
  i = 3 -> print 3 '*'  -> ***
  i = 4 -> print 4 '*'  -> ****

Phase 2 (Lower Triangle: i = 3 down to 1)
  i = 3 -> print 3 '*'  -> ***
  i = 2 -> print 2 '*'  -> **
  i = 1 -> print 1 '*'  -> *
```

#### Clean Commented C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the half-diamond star pattern using two separate phases.
    void pattern10(int n) {
        // Phase 1: Growing rows from 1 to n stars.
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= i; j++) {
                cout << "*";
            }
            cout << "\n";
        }

        // Phase 2: Shrinking rows from n - 1 down to 1 star.
        for (int i = n - 1; i >= 1; i--) {
            for (int j = 1; j <= i; j++) {
                cout << "*";
            }
            cout << "\n";
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern10(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)`. Phase 1 prints `N * (N + 1) / 2` stars, and Phase 2 prints `N * (N - 1) / 2` stars. Total stars printed = `N^2`.
- **Space Complexity:** `O(1)`. Only loop counters are used.

---

### Approach 2: Unified Outer Loop with Symmetry Formula (Optimal / Striver's Approach)

#### Thought Process
We can merge both phases into a **single outer loop** running from `i = 1` to `2 * n - 1`:
1. At the start of each row `i`, assume we are in the growing phase: `stars = i`.
2. Check if we have passed the middle row (`i > n`). If so:
   - How far is row `i` below the middle row `n`? Exactly `i - n` rows.
   - Each row below the middle loses 1 star compared to the `n` stars in the middle row.
   - Therefore: `stars = n - (i - n) = 2 * n - i`.
3. Run one inner loop `j` from `1` to `stars` to print `*`, followed by a newline.

This eliminates duplicate inner-loop code and cleanly models the symmetry of the half-diamond.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 10 half-diamond dry run for n = 4](./assets/10_pattern_10_half_diamond.svg)

| Row (`i`) | Condition (`i > 4`) | Distance Below Middle (`i - 4`) | `stars` | Output Row |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `false` | - | `1` | `*` |
| `2` | `false` | - | `2` | `**` |
| `3` | `false` | - | `3` | `***` |
| `4` | `false` | - | `4` | `****` |
| `5` | `true` | `5 - 4 = 1` | `2 * 4 - 5 = 3` | `***` |
| `6` | `true` | `6 - 4 = 2` | `2 * 4 - 6 = 2` | `**` |
| `7` | `true` | `7 - 4 = 3` | `2 * 4 - 7 = 1` | `*` |

```text
Row 1: *       (stars = 1)
Row 2: **      (stars = 2)
Row 3: ***     (stars = 3)
Row 4: ****    (stars = 4)  <-- Middle / Widest Row (i == n)
Row 5: ***     (stars = 8 - 5 = 3)
Row 6: **      (stars = 8 - 6 = 2)
Row 7: *       (stars = 8 - 7 = 1)
```

#### Clean Commented C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the half-diamond star pattern.
    void pattern10(int n) {
        // Process rows from 1 to 2 * n - 1.
        for (int i = 1; i <= 2 * n - 1; i++) {
            // Use the row number as the initial star count.
            int stars = i;

            // After the middle row, decrease the star count.
            if (i > n) {
                stars = 2 * n - i;
            }

            // Print the stars in the current row.
            for (int j = 1; j <= stars; j++) {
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

    // Create an instance of the Solution class.
    Solution sol;
    sol.pattern10(N);

    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)`. The increasing rows print `N * (N + 1) / 2` stars, and the decreasing rows print `N * (N - 1) / 2` stars, giving `N * (N + 1) / 2 + N * (N - 1) / 2 = N^2` stars in total.
- **Space Complexity:** `O(1)`. The solution uses a fixed number of variables (`i`, `j`, `stars`) and prints each star directly without storing the pattern.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Two Separate Phases** | `O(N^2)` | `O(1)` | Very easy to read, but duplicates the inner star-printing loop across two outer loops. |
| **Unified Single Outer Loop** | `O(N^2)` | `O(1)` | DRY (no duplicated inner loop); teaches index-mirroring (`2 * n - i`) useful for harder symmetric patterns. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Input (`n = 1`):**
   - The outer loop runs `2 * 1 - 1 = 1` time (`i = 1`). Since `i > n` (`1 > 1`) is `false`, `stars = 1`. Output is a single `*`. In Approach 1, Phase 2 starts at `i = 0` and immediately terminates because `0 >= 1` is `false`.
2. **Duplicating the Middle Row (Off-by-One Error):**
   - A common mistake is looping `2 * n` times or starting Phase 2 at `i = n` instead of `i = n - 1`. That prints the widest row of `n` stars twice. Always verify total rows = `2 * n - 1`.
3. **Wrong Mirror Formula (`n - i` instead of `2 * n - i`):**
   - When `i > n`, using `n - i` gives negative numbers. Remember you are subtracting the *offset* `(i - n)` from `n`, which simplifies to `n - (i - n) = 2 * n - i`.

> [!WARNING]
> **Symmetric Reflection Fix:**
> ```diff
>   for (int i = 1; i <= 2 * n - 1; i++) {
>       int stars = i;
> -     if (i > n) stars = n - i;     // BUG: negative star counts when i > n
> +     if (i > n) stars = 2 * n - i; // FIX: n - (i - n) = 2 * n - i
>       for (int j = 1; j <= stars; j++) cout << "*";
>       cout << endl;
>   }
> ```
4. **Accidental Spaces:**
   - Unlike Pattern 7, 8, and 9, Pattern 10 is **left-aligned**. Do not print leading spaces or spaces between stars.

---

## 6. Quick Revision Summary

- **Shape:** Left-aligned half-diamond of `*` with `2 * n - 1` rows.
- **Peak:** Row `n` has `n` stars and appears **once**.
- **Unified Formula:**
  - `for (int i = 1; i <= 2 * n - 1; i++)`
  - `int stars = (i <= n) ? i : (2 * n - i);`
- **Complexity:** `O(N^2)` time (exact count: `N^2` stars printed), `O(1)` auxiliary space.