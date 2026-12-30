# Pattern 20: Butterfly Star Pattern

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-20?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `symmetry`, `state-tracking`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given a positive integer `n`, print a **butterfly star pattern** containing `2 * n - 1` rows.

**Requirements:**
- Every row has the exact same total width of `2 * n` characters.
- Each row is composed of **three horizontal parts**:
  1. Left stars
  2. Middle spaces
  3. Right stars (same count as left stars)
- Each row must begin and end with a `*` character.
- Keep the exact number of middle spaces so both outer edges stay vertically aligned.
- Print each completed row on a new line (`\n`).

**Input:** A single positive integer `n` (`n >= 1`).  
**Output:** `2 * n - 1` lines forming a symmetric butterfly pattern of `*` and spaces.

### Sample I/O

**Example 1:** `n = 4`
```text
*      *
**    **
***  ***
********
***  ***
**    **
*      *
```
*Explanation:* There are `2 * 4 - 1 = 7` rows, each `2 * 4 = 8` characters wide. The star wings grow from `1` to `4` per side, meet seamlessly at row `4` with `0` spaces, and mirror back down to `1` star per side on row `7`.

**Example 2:** `n = 2`
```text
*  *
****
*  *
```
*Explanation:* There are `2 * 2 - 1 = 3` rows, each `4` characters wide. Rows `1` and `3` have `1` star, `2` spaces, and `1` star; the middle row (`2`) has `4` stars with no spaces.

---

## 2. Intuition & Pattern Recognition

**Underlying Pattern:** Symmetric Mirroring + Constant-Width Row Partitioning (`left + middle + right = constant`).

Think of the pattern as **two triangular wings closing in toward each other** until they collide at the middle row, then **pulling apart** at the exact same rate:

1. **Constant Row Width Invariant:**  
   The widest row is the middle row (`i = n`), which has `n` stars on the left, `0` spaces in the middle, and `n` stars on the right. Therefore, **every row must be `2 * n` characters wide**.
   ```text
   left_stars + middle_spaces + right_stars = 2 * n
   ```
   Since `left_stars == right_stars == stars`, this immediately gives:
   ```text
   spaces = 2 * n - 2 * stars = 2 * (n - stars)
   ```

2. **Vertical Symmetry (Single Middle Row):**  
   - Rows `1` through `n` form the **upper half** (including the middle row). Here, `stars` grows from `1` to `n`: `stars = i`.
   - Rows `n + 1` through `2 * n - 1` form the **lower half** (excluding the middle row so it is printed only once). Row `i` is `i - n` steps below the middle, so each side has lost `i - n` stars from the peak `n`:
     ```text
     stars = n - (i - n) = 2 * n - i
     ```
   - Total rows: `n + (n - 1) = 2 * n - 1`.

> [!IMPORTANT]
> **Comparison with Pattern 19 (Symmetric Void):**  
> Pattern 19 starts *solid* (`stars = n, spaces = 0`) and opens a void in the middle, then closes it back (`2 * n` rows, middle repeated twice). Pattern 20 is the exact inverse: it starts with the *widest gap* (`stars = 1, spaces = 2 * n - 2`), closes the gap to `0` at the center, then widens it again (`2 * n - 1` rows, **single** middle row).

---

## 3. Approaches

### Approach 1: Two Separate Outer Loops (Upper Half + Lower Half)

#### Thought Process
The most straightforward way for a beginner to visualize the butterfly is to split it into two independent sub-problems:
1. Print the **upper half** (`i = 1` to `n`): `stars = i`, `spaces = 2 * (n - i)`.
2. Print the **lower half** (`i = n - 1` down to `1`): `stars = i`, `spaces = 2 * (n - i)`.

Because the second loop starts at `n - 1` instead of `n`, the middle row (`i = n`) is printed only once. This avoids conditional branching inside the loop, though it repeats the three inner printing loops.

#### Step-by-Step Dry Run (`n = 3`)
```text
Upper Loop (i = 1 -> 3):
  i = 1 | stars = 1, spaces = 4 | "*" + "    " + "*" -> "*    *"
  i = 2 | stars = 2, spaces = 2 | "**" + "  " + "**" -> "**  **"
  i = 3 | stars = 3, spaces = 0 | "***" + "" + "***" -> "******"

Lower Loop (i = 2 -> 1):
  i = 2 | stars = 2, spaces = 2 | "**" + "  " + "**" -> "**  **"
  i = 1 | stars = 1, spaces = 4 | "*" + "    " + "*" -> "*    *"
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Helper to print one butterfly row: [stars][spaces][stars]
    void printRow(int stars, int spaces) {
        for (int j = 0; j < stars; j++) cout << "*";
        for (int j = 0; j < spaces; j++) cout << " ";
        for (int j = 0; j < stars; j++) cout << "*";
        cout << "\n";
    }

    void pattern20(int n) {
        // Upper half including the middle row (i = 1 .. n)
        for (int i = 1; i <= n; i++) {
            int spaces = 2 * (n - i);
            printRow(i, spaces);
        }

        // Lower half mirroring back down (i = n - 1 .. 1)
        for (int i = n - 1; i >= 1; i--) {
            int spaces = 2 * (n - i);
            printRow(i, spaces);
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern20(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Total rows = `2 * N - 1`, and each row prints exactly `2 * N` characters (`(2 * N - 1) * (2 * N) = 4N^2 - 2N`).
- **Space Complexity:** `O(1)`. Only loop counters and local integer variables are used.

---

### Approach 2: Single Outer Loop with State Tracking (Striver's Standard Approach)

#### Thought Process
Instead of splitting into two outer loops, drive all `2 * n - 1` rows with **one** outer loop (`i = 1` to `2 * n - 1`) and explicitly track `stars` and `spaces`:
1. Initialize `spaces = 2 * n - 2` **before** the loop (since row `1` has `1` star on each side out of `2 * n` total positions).
2. At the start of each row `i`:
   - Default to `stars = i` (upper half).
   - If `i > n`, override with `stars = 2 * n - i` (lower half).
3. Run the three sequential inner loops: left stars, middle spaces, right stars, then print newline.
4. Update `spaces` **after** printing the current row:
   - If `i < n`, subtract `2` (`spaces -= 2`) because the next row adds one star on each side.
   - Otherwise (`i >= n`), add `2` (`spaces += 2`) because the next row loses one star on each side.
   - **Critical transition at `i = n`:** When printing the middle row, `spaces` is `0`. Because the condition is `i < n` (strictly less than), `i = n` enters the `else` branch and sets `spaces = 0 + 2 = 2`, which is exactly what row `n + 1` needs.

#### Step-by-Step Dry Run (`n = 3`, `initial spaces = 2 * 3 - 2 = 4`)

| `i` | `i > 3`? | `stars` | `spaces` (printed) | Output Row | Width Check (`2*stars + spaces`) | `i < 3`? | `spaces` (after update) |
| :-: | :-: | :-: | :-: | :--- | :-: | :-: | :-: |
| `1` | No | `1` | `4` | `*    *` | `2(1) + 4 = 6` | Yes | `4 - 2 = 2` |
| `2` | No | `2` | `2` | `**  **` | `2(2) + 2 = 6` | Yes | `2 - 2 = 0` |
| `3` | No | `3` | `0` | `******` | `2(3) + 0 = 6` | No | `0 + 2 = 2` |
| `4` | Yes | `6 - 4 = 2` | `2` | `**  **` | `2(2) + 2 = 6` | No | `2 + 2 = 4` |
| `5` | Yes | `6 - 5 = 1` | `4` | `*    *` | `2(1) + 4 = 6` | No | `4 + 2 = 6` (unused) |

![Pattern 20 butterfly star pattern matrix for n = 4 showing single middle row and spaces transition](./assets/20_pattern_20_butterfly.svg)

```mermaid
flowchart TD
    A["Start: Read n, spaces = 2 * n - 2"] --> B["Outer loop: i = 1 .. 2 * n - 1"]
    B --> C["stars = (i > n) ? (2 * n - i) : i"]
    C --> D["Print stars '*' + spaces ' ' + stars '*' + '\\n'"]
    D --> E{"i < n? (strict '<'!)"}
    E -- Yes --> F["spaces -= 2 (shrink gap)"]
    E -- No --> G["spaces += 2 (at i=n: 0 -> 2)"]
    F --> H{"i + 1 <= 2 * n - 1?"}
    G --> H
    H -- Yes --> B
    H -- No --> I["Done: 2 * n - 1 rows x 2 * n cols"]
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the butterfly star pattern.
    void pattern20(int n) {
        // Begin with the widest middle gap.
        int spaces = 2 * n - 2;

        // Print all 2 * n - 1 rows, including the middle row once.
        for (int i = 1; i <= 2 * n - 1; i++) {
            // Up to the middle, each side gains one star per row.
            int stars = i;

            // After the middle, each side loses one star per row.
            if (i > n) {
                stars = 2 * n - i;
            }

            // Print the left group of stars.
            for (int j = 1; j <= stars; j++) {
                cout << "*";
            }

            // Print the middle spaces.
            for (int j = 1; j <= spaces; j++) {
                cout << " ";
            }

            // Print the same number of stars on the right.
            for (int j = 1; j <= stars; j++) {
                cout << "*";
            }

            // Start a new line after completing the row.
            cout << "\n";

            // Reduce the gap before reaching the middle; widen it after.
            if (i < n) {
                spaces -= 2;
            } else {
                spaces += 2;
            }
        }
    }
};

// Driver code
int main() {
    int N = 5;
    Solution sol;
    sol.pattern20(N);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The outer loop runs `2 * N - 1` times, and the three inner loops print a combined `2 * N` characters per row.
- **Space Complexity:** `O(1)`. Only a constant number of integer variables (`i`, `j`, `stars`, `spaces`) are used; nothing is buffered in memory.

---

### Approach 3: Zero-State Closed-Form Formula (Optimal Readability)

#### Thought Process
In Approach 2, `spaces` is a mutable state variable whose correctness depends on updating it *at the end* of the loop with the exact condition `i < n` (not `i <= n`). We can eliminate that stateful bug risk completely by computing both `stars` and `spaces` directly from the row index `i`:
- `stars = min(i, 2 * n - i)` (or equivalently `n - abs(n - i)`)
- `spaces = 2 * (n - stars)`

Since `stars` depends purely on `i`, and `spaces` depends purely on `stars`, every row is **independent and self-contained**.

#### Step-by-Step Dry Run (`n = 4`)

| `i` | `2 * n - i` | `stars = min(i, 8 - i)` | `spaces = 2 * (4 - stars)` | Output Row |
| :-: | :-: | :-: | :-: | :--- |
| `1` | `7` | `1` | `6` | `*      *` |
| `2` | `6` | `2` | `4` | `**    **` |
| `3` | `5` | `3` | `2` | `***  ***` |
| `4` | `4` | `4` | `0` | `********` |
| `5` | `3` | `3` | `2` | `***  ***` |
| `6` | `2` | `2` | `4` | `**    **` |
| `7` | `1` | `1` | `6` | `*      *` |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void pattern20(int n) {
        int totalRows = 2 * n - 1;

        for (int i = 1; i <= totalRows; i++) {
            // Pure closed-form symmetry: no mutable state to get wrong
            int stars = min(i, 2 * n - i);
            int spaces = 2 * (n - stars);

            // Print using C++ string fill constructor for maximum clarity
            cout << string(stars, '*')
                 << string(spaces, ' ')
                 << string(stars, '*')
                 << "\n";
        }
    }
};

int main() {
    int N = 4;
    Solution sol;
    sol.pattern20(N);
    return 0;
}
```
*(Note: Using `string(k, ch)` allocates a temporary buffer of up to `2 * N` characters, so its auxiliary space is `O(N)`. To keep strict `O(1)` space, replace the `cout << string(...)` line with the three `for` loops from Approach 2.)*

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Still prints `(2 * N - 1) * (2 * N)` total characters.
- **Space Complexity:** `O(1)` with inner `for` loops, or `O(N)` with `std::string(k, ch)`.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :---: | :---: | :--- |
| **1. Two Separate Loops (Upper + Lower)** | `O(N^2)` | `O(1)` | Easiest for beginners to conceptualize; duplicates loop structure unless extracted into a helper function. |
| **2. Single Loop + State Tracking (Striver's)** | `O(N^2)` | `O(1)` | Classic interview/tutorial solution; single outer loop, but easy to get an off-by-one bug on `i < n` vs `i <= n`. |
| **3. Closed-Form Formula (`min` / `abs`)** | `O(N^2)` | `O(1)` with loops / `O(N)` with `string` | Zero mutable state and easiest to verify row-by-row; mathematically cleanest. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Input (`n = 1`):**  
   - `totalRows = 2 * 1 - 1 = 1`
   - `spaces = 2 * 1 - 2 = 0`
   - `stars = 1`
   - Output is a single line with two adjacent stars: `**`. There are no middle spaces.

2. **Updating `spaces` with `i <= n` instead of `i < n` (Classic Bug):**  
   - If you mistakenly write `if (i <= n) spaces -= 2;`, then at the middle row (`i = n`), `spaces` drops from `0` to `-2`!
   - On row `n + 1`, the space loop executes `0` times, causing the wings to stay glued together instead of opening back up, shifting the entire lower half off by 2 spaces.

> [!WARNING]
> **Two classic bugs in Pattern 20:**
> ```diff
> - for (int i = 1; i <= 2 * n; i++) {      // Bug: duplicates middle row (Pattern 19 has 2*n rows)
> + for (int i = 1; i <= 2 * n - 1; i++) {  // Fix: single middle row (2*n - 1 rows)
>       ...
> -     if (i <= n) spaces -= 2;              // Bug: at i=n, spaces drops 0 -> -2!
> +     if (i < n)  spaces -= 2;              // Fix: at i=n, hits else -> 0 + 2 = 2
>       else        spaces += 2;
>   }
> ```

3. **Printing `2 * n` Rows (Duplicating the Middle Row):**  
   - Pattern 19 has `2 * n` rows (middle repeated twice). Pattern 20 specifies `2 * n - 1` rows (middle printed **once**). Stopping the loop at `2 * n` or starting the lower half at `n` instead of `n - 1` will fail strict judge output comparisons.

4. **Updating `spaces` Before Printing Instead of After:**  
   - If `spaces` is initialized to `2 * n - 2` and decremented *before* the inner loops run, row `1` prints `2 * n - 4` spaces instead of `2 * n - 2`, breaking alignment on every row.

5. **Trailing Spaces:**  
   - Never print trailing spaces after the right stars; each line ends immediately after the last `*`.

---

## 6. Quick Revision Summary

- **Shape & Dimensions:** `2 * n - 1` rows, constant width `2 * n` characters per row.
- **Row Decomposition:** `[left stars] + [middle spaces] + [right stars]` where `left == right == stars` and `spaces == 2 * (n - stars)`.
- **Star Count Rule:** `stars = (i <= n) ? i : 2 * n - i` (compactly: `min(i, 2 * n - i)`).
- **Space Update Rule (if stateful):** Start at `spaces = 2 * n - 2`; update **after** printing using strict `<`: if `i < n`, `spaces -= 2`, else `spaces += 2`.
- **Complexity:** `O(N^2)` time, `O(1)` space (with inner loops).
- **Smallest Case (`n = 1`):** Prints `**` (1 row, 0 spaces).