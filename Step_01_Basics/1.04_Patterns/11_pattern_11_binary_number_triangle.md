# Pattern 11: Binary Number Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-11?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `binary-triangle`, `parity-toggle`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a left-aligned triangle containing `n` rows of alternating `1`s and `0`s.

- **Row growth:** The 1st row contains `1` number, the 2nd row contains `2` numbers, and each subsequent row contains one additional number (the `n`-th row contains `n` numbers).
- **Row start rule:** Rows start alternately with `1` and `0`, beginning with `1` in the 1st row.
- **In-row alternation:** Numbers within each row alternate between `1` and `0`.
- **Formatting rule:** Print a single space after every number, **including a trailing space after the last number in each row**. Place each row on a new line.

### Constraints
- `1 <= n <= 100` (generalized for any non-negative integer `n >= 0`)

### Sample Inputs & Outputs

**Example 1:**
```text
Input: n = 4
Output:
1 
0 1 
1 0 1 
0 1 0 1 
```

**Example 2:**
```text
Input: n = 2
Output:
1 
0 1 
```

**Example 3 (Minimum valid case):**
```text
Input: n = 1
Output:
1 
```

---

## 2. Intuition & Pattern Recognition

This is a classic **2D nested-loop pattern** combined with **binary state toggling**:

1. **Grid / Triangle Shape:** Using 0-based indexing (`i` from `0` to `n - 1`), row `i` always has `i + 1` elements (`j` from `0` to `i`).
2. **Row Parity Determines the Start:**
   - Even-indexed rows (`i = 0, 2, 4, ...`, i.e., `i % 2 == 0`) start with `1`.
   - Odd-indexed rows (`i = 1, 3, 5, ...`, i.e., `i % 2 != 0`) start with `0`.
3. **Alternating Values Within a Row:** Every position flips between `1` and `0`. Subtracting the current digit from `1` (`start = 1 - start`) cleanly flips `1 -> 0` and `0 -> 1` without extra branching.

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1)"] --> P{"i % 2 == 0 ?"}
    P -- "Even row" --> S1["start = 1"]
    P -- "Odd row" --> S0["start = 0"]
    S1 --> IN["Inner Loop (j = 0 to i)"]
    S0 --> IN
    IN --> PR["Print start + ' '"]
    PR --> FL["Toggle: start = 1 - start"]
    FL --> IN
    IN -- "j > i" --> NL["Print Newline"]
    NL --> O
```

> [!IMPORTANT]
> **Parity Toggle Trick:** `start = 1 - start` requires no `if/else` inside the inner loop: `1 - 1 = 0` and `1 - 0 = 1`.

---

## 3. Approaches

### Approach 1: Direct Cell Parity Formula (Stateless)

#### Thought Process
Instead of maintaining and flipping a `start` variable, observe the coordinates `(i, j)` in 0-based indexing:
- At `(0, 0)`: `i + j = 0` (even) -> prints `1`
- At `(1, 0)`: `i + j = 1` (odd) -> prints `0`
- At `(1, 1)`: `i + j = 2` (even) -> prints `1`
- At `(2, 0)`: `i + j = 2` (even) -> prints `1`

Whenever `i + j` is even, the output is `1`; whenever `i + j` is odd, the output is `0`. Thus, each cell's value is simply `1 - ((i + j) % 2)` (or `((i + j) % 2 == 0 ? 1 : 0)`).

#### Step-by-Step Dry Run (`n = 4`)
```text
i\j |  0   1   2   3
----+----------------
 0  |  1              (0+0=0 even -> 1)
 1  |  0   1          (1+0=1 odd -> 0, 1+1=2 even -> 1)
 2  |  1   0   1      (2+0=2 even -> 1, 2+1=3 odd -> 0, 2+2=4 even -> 1)
 3  |  0   1   0   1  (3+0=3 odd -> 0, 3+1=4 even -> 1, ...)
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the binary number triangle using coordinate parity.
    void pattern11(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                // Even (i + j) prints 1; odd (i + j) prints 0.
                int val = ((i + j) % 2 == 0) ? 1 : 0;
                cout << val << " ";
            }
            cout << "\n";
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern11(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — The inner loop executes `1 + 2 + ... + N = N * (N + 1) / 2` times, performing `O(1)` work per cell.
- **Space Complexity:** `O(1)` — Only loop counters and a single temporary integer are used.

---

### Approach 2: Row-Start Initialization + Toggle (Optimal / Striver's Approach)

#### Thought Process
1. Use an outer loop `i` from `0` to `n - 1` for the `n` rows.
2. Before the inner loop, determine the starting digit for row `i`:
   - If `i % 2 == 0`, set `start = 1`.
   - Otherwise, set `start = 0`.
3. Use an inner loop `j` from `0` to `i` (which runs `i + 1` times).
4. In each iteration, print `start` followed by `" "`, then flip `start = 1 - start` for the next column.
5. After the inner loop ends, print a newline (`endl` or `'\n'`) before moving to row `i + 1`.

#### Step-by-Step Dry Run (`n = 4`)

![Pattern 11 binary triangle dry run with row parity and 1 - start toggle](./assets/11_pattern_11_binary_toggle.svg)

| Row (`i`) | Parity Check (`i % 2 == 0`) | Initial `start` | Column Sequence (`j = 0..i`) | Row Output |
| :---: | :--- | :---: | :--- | :--- |
| `0` | `True` (even) | `1` | `j=0`: prints `1` (`start` -> `0`) | `1 ` |
| `1` | `False` (odd) | `0` | `j=0`: `0` (`->1`), `j=1`: `1` (`->0`) | `0 1 ` |
| `2` | `True` (even) | `1` | `j=0..2`: `1`, `0`, `1` | `1 0 1 ` |
| `3` | `False` (odd) | `0` | `j=0..3`: `0`, `1`, `0`, `1` | `0 1 0 1 ` |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the binary number triangle.
    void pattern11(int n) {
        // Set the initial value to 1.
        int start = 1;

        // Process rows using indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Start even-indexed rows with 1 and odd-indexed rows with 0.
            if (i % 2 == 0) {
                start = 1;
            } else {
                start = 0;
            }

            // Print i + 1 numbers in the current row.
            for (int j = 0; j <= i; j++) {
                // Print the current value followed by a space.
                cout << start << " ";
                // Switch between 1 and 0.
                start = 1 - start;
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
    sol.pattern11(N);

    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — The solution prints `1 + 2 + ... + N = N * (N + 1) / 2` numbers with `O(1)` work per print.
- **Space Complexity:** `O(1)` — Only loop counters (`i`, `j`) and `start` are stored; output streams directly without extra memory.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **1. Coordinate Parity `(i + j) % 2`** | `O(N^2)` | `O(1)` | Stateless (no `start` variable needed), but runs `% 2` on every inner iteration. |
| **2. Row-Start + Toggle (`1 - start`)** | `O(N^2)` | `O(1)` | Checks `% 2` only once per row and uses cheap subtraction `1 - start` inside the inner loop. |

---

## 5. Edge Cases & Interview Pitfalls

1. **0-Based vs 1-Based Row Parity Confusion:**
   - Under `0`-based rows (`i = 0..n - 1`), **even** rows (`0, 2, 4`) start with `1`.
   - Under `1`-based rows (`i = 1..n`), **odd** rows (`1, 3, 5`) start with `1`! Keeping `i % 2 == 0` with `1`-based loops flips the whole pattern upside-down in parity (`0`, `1 0`, `0 1 0`).

> [!WARNING]
> **If You Switch to 1-Based Rows, Flip the Parity Check:**
> ```diff
>   for (int i = 1; i <= n; i++) {
> -     int start = (i % 2 == 0) ? 1 : 0; // BUG for 1-based: row 1 starts with 0!
> +     int start = (i % 2 != 0) ? 1 : 0; // FIX for 1-based: odd rows start with 1
> ```

2. **Forgetting to Reset `start` on Each Row:**
   - If you omit `if (i % 2 == 0) start = 1; else start = 0;` inside the outer loop and only toggle `start = 1 - start`:
     - Row `0` prints `1` (`start` becomes `0`)
     - Row `1` prints `0 1` (`start` becomes `0`) -> **Row `2` starts at `0` instead of `1`!**
   - Always reset `start` at the top of each row based on row parity.
3. **Off-by-One Inner Bound (`j < i` vs `j <= i`):**
   - With `j = 0`, writing `j < i` skips printing row `0` altogether and prints one fewer number on every row. Use `j <= i`.
4. **Minimum Input (`n = 1`) and Zero Input (`n <= 0`):**
   - For `n = 1`, `i = 0` sets `start = 1` and `j = 0` prints `1 ` followed by a newline. For `n <= 0`, `i < n` fails immediately and prints nothing.
5. **Space After Every Number:**
   - Follow the specification strictly (`cout << start << " ";`), which places a single space after every number including the last number in each row.

---

## 6. Quick Revision Summary

- **Triangle Bounds (`0`-based):** `i` from `0` to `n - 1`; `j` from `0` to `i` inclusive (`i + 1` items).
- **Row Start Rule:** Even `i` (`i % 2 == 0`) -> `start = 1`; odd `i` -> `start = 0`.
- **In-Row Flip:** `start = 1 - start` toggles `1 <-> 0` cleanly after each print.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.
