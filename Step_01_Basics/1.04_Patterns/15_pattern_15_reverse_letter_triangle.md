# Pattern 15 — Reverse Letter Triangle (Decreasing Alphabet Triangle)

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-15?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 — Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `character-arithmetic`, `ascii`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **decreasing alphabet triangle** consisting of `n` rows.

- The first row contains `n` consecutive uppercase English letters starting from `'A'`.
- Each subsequent row contains **one fewer letter** than the previous row, ending with a single `'A'` on the last row.
- Every row always starts at `'A'` and proceeds in alphabetical order.
- Print letters **without spaces** between them, and start each row on a new line.

### Constraints
- `1 <= n <= 26` (bounded by the 26 uppercase English letters `'A'` through `'Z'`).

### Sample I/O

**Example 1:**
```text
Input:  n = 4
Output:
ABCD
ABC
AB
A
```
*Explanation:* The 4 rows contain `4`, `3`, `2`, and `1` letters respectively, each starting from `'A'`.

**Example 2:**
```text
Input:  n = 2
Output:
AB
A
```
*Explanation:* Row 0 prints `'A'` and `'B'` (2 letters). Row 1 prints `'A'` (1 letter).

---

## 2. Intuition & Pattern Recognition

This problem combines two foundational pattern-building techniques you have already seen:

1. **Inverted Triangle Geometry (from Pattern 5 & Pattern 6):**  
   With a 0-indexed outer loop `i` running from `0` to `n - 1`, the number of items printed in row `i` is `n - i`. As `i` increases by `1`, the row length shrinks by `1`.
2. **Character Loop / ASCII Arithmetic (from Pattern 14):**  
   In C++, characters (`char`) are small integers under the hood using ASCII encoding (`'A' == 65`, `'B' == 66`, ..., `'Z' == 90`). Incrementing `ch++` moves to the next consecutive uppercase letter.

### The Core Formula (Why `- 1` Matters)
For row `i` (0-indexed), we need to print **`n - i` letters** starting from `'A'`.  
Because `'A'` itself occupies the **1st** slot, the **last** letter of row `i` is only **`n - i - 1` steps after `'A'`**:

```text
last_char = 'A' + (n - i - 1)
```

For example, when `n = 4` and `i = 1`:
- Row length needed: `n - i = 4 - 1 = 3` letters.
- Last letter offset: `n - i - 1 = 4 - 1 - 1 = 2`.
- Last letter: `'A' + 2 = 'C'` (ASCII `65 + 2 = 67`).
- Letters printed: `'A'`, `'B'`, `'C'` -> `ABC`.

---

## 3. Approaches

### Approach 1: Brute Force / Index-Based Character Calculation

#### Thought Process
Use a standard integer inner loop `j` running from `0` to `n - i - 1`. At each step, compute the character directly by adding `j` to `'A'`, cast it explicitly to `char`, and print it. This is often the most intuitive first attempt if you think in terms of column indices.

#### Step-by-Step Dry Run (`n = 4`)

| Outer Loop `i` | Letters Needed (`n - i`) | Inner Loop `j` Range | Printed Characters (`char('A' + j)`) | Row Output |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `4` | `0, 1, 2, 3` | `'A'+0, 'A'+1, 'A'+2, 'A'+3` | `ABCD` |
| `1` | `3` | `0, 1, 2` | `'A'+0, 'A'+1, 'A'+2` | `ABC` |
| `2` | `2` | `0, 1` | `'A'+0, 'A'+1` | `AB` |
| `3` | `1` | `0` | `'A'+0` | `A` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    void pattern15(int n) {
        // Outer loop controls the row index (0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop runs n - i times using an integer index
            for (int j = 0; j < n - i; j++) {
                // Convert offset j to its corresponding uppercase letter
                cout << static_cast<char>('A' + j);
            }
            // Move to the next line after finishing the row
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern15(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The total number of characters printed is `N + (N - 1) + ... + 1 = N * (N + 1) / 2`, which grows quadratically with `N`.
- **Space Complexity:** `O(1)`. Only loop counters (`i`, `j`) are used; characters are streamed directly to output.

---

### Approach 2: Optimal / Direct Character Loop (Striver's Approach)

#### Thought Process
Instead of maintaining an integer column index `j` and casting `'A' + j` on every single iteration, let the inner loop variable itself be a `char`. Start `ch` at `'A'` and keep incrementing `ch++` as long as `ch <= 'A' + (n - i - 1)`. This reads more cleanly and directly expresses the problem intent.

#### Step-by-Step Dry Run (`n = 5`)

```text
n = 5

Row i = 0 | count = 5 | end = 'A' + 4 = 'E'
  ch: 'A' -> 'B' -> 'C' -> 'D' -> 'E'   =>  ABCDE

Row i = 1 | count = 4 | end = 'A' + 3 = 'D'
  ch: 'A' -> 'B' -> 'C' -> 'D'          =>  ABCD

Row i = 2 | count = 3 | end = 'A' + 2 = 'C'
  ch: 'A' -> 'B' -> 'C'                 =>  ABC

Row i = 3 | count = 2 | end = 'A' + 1 = 'B'
  ch: 'A' -> 'B'                        =>  AB

Row i = 4 | count = 1 | end = 'A' + 0 = 'A'
  ch: 'A'                               =>  A
```

#### Trace Table (`n = 4`)

| `i` | `n - i - 1` | Upper Bound (`'A' + (n - i - 1)`) | `ch` Sequence | Output |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `3` | `'D'` (68) | `'A', 'B', 'C', 'D'` | `ABCD` |
| `1` | `2` | `'C'` (67) | `'A', 'B', 'C'` | `ABC` |
| `2` | `1` | `'B'` (66) | `'A', 'B'` | `AB` |
| `3` | `0` | `'A'` (65) | `'A'` | `A` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the decreasing alphabet triangle.
    void pattern15(int n) {
        // Outer loop handles each row from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Start each row at 'A' and print (n - i) consecutive letters.
            // Because 'A' is the 1st letter, the last letter is (n - i - 1) steps ahead.
            for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
                cout << ch;
            }
            // Start a new line after completing the row.
            cout << '\n';
        }
    }
};

// Driver code
int main() {
    int n = 5;
    Solution sol;
    sol.pattern15(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Total iterations equal `N * (N + 1) / 2`. Note that since `1 <= n <= 26`, the runtime is bounded by a small constant (`26 * 27 / 2 = 351` characters) in practice, while asymptotically it is `O(N^2)`.
- **Space Complexity:** `O(1)`. Uses only a fixed number of variables (`i`, `ch`) and prints directly without buffering the triangle in memory.

---

### Bonus Variation: Buffer-Based Printing (Avoids Repeated Flushing)

For large pattern problems in competitive programming, using `'\n'` instead of `endl` avoids flushing the output buffer after every row. Because `n <= 26` here, performance is identical, and `'\n'` is simply a good C++ habit to build early.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Index-Based (`int j`)** | `O(N^2)` | `O(1)` | Explicit and familiar, but requires `static_cast<char>('A' + j)` on every print. |
| **Direct Char Loop (`char ch`)** | `O(N^2)` | `O(1)` | Cleaner, more idiomatic C++; avoids explicit casting inside the loop body. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Off-by-One Error (`- 1` vs no `- 1`):**  
   Writing `ch <= 'A' + (n - i)` prints `n - i + 1` letters instead of `n - i`. For `n = 4, i = 0`, it would print `ABCDE` (5 letters) instead of `ABCD` (4 letters). Always remember: **inclusive range `'A'` to `'A' + k` contains `k + 1` letters**.
2. **Forgetting to Reset `ch` per Row:**  
   If you declare `char ch = 'A'` *outside* the outer loop, rows will continue alphabetically (`ABCD`, `EFG`, `HI`, `J`) instead of restarting from `'A'`. Always initialize `ch = 'A'` inside the outer loop (in the inner `for` header).
3. **Printing Extra Spaces:**  
   Some pattern problems separate characters with spaces (`A B C D`). This problem explicitly specifies **no spaces** between letters (`ABCD`). Always re-read output formatting rules.
4. **Minimum Constraint (`n = 1`):**  
   Outer loop runs once (`i = 0`). Upper bound is `'A' + (1 - 0 - 1) = 'A'`. Prints a single `A` followed by a newline. Both approaches handle this cleanly.
5. **Maximum Constraint (`n = 26`):**  
   Outer loop starts at `i = 0`, upper bound is `'A' + 25 = 'Z'` (ASCII 90). Prints all 26 uppercase English letters on the first row without overflowing into non-letter ASCII characters (`[`, `\`, `]`, etc.).

---

## 6. Quick Revision Summary

- **Pattern Rule:** Row `i` (0-indexed) prints `n - i` consecutive uppercase letters starting from `'A'`.
- **Loop Bounds:**
  - Outer: `for (int i = 0; i < n; i++)`
  - Inner: `for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++)`
- **Mental Check:** Plug in `n = 4, i = 3` (last row). `'A' + (4 - 3 - 1) = 'A' + 0 = 'A'` -> prints only `A`. If the last row works and the first row works (`'A' + 3 = 'D'` -> `ABCD`), your bounds are correct.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.
- **C++ Idiom:** Use `'\n'` over `endl` for clean output without unnecessary buffer flushes.