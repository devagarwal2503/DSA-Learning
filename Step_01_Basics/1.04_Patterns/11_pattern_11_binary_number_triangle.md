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
4. In each iteration, print `start` followed by `