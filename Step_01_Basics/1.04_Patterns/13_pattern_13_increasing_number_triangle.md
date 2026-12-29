# Pattern 13: Increasing Number Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-13?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `stateful-counter`, `triangular-numbers`, `floyds-triangle`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **left-aligned triangle** containing `n` rows of consecutive positive integers starting from `1`.

### Rules
- The first row contains `1` number, the second row contains `2` numbers, and in general, row `i` (`1`-indexed) contains `i` numbers.
- The number sequence is **continuous across rows** — it does **not** reset to `1` at the start of a new row.
- Print a **single space after every number**, including a **trailing space after the last number in each row**.
- Print a newline after completing each row.

### Implicit Constraints
- `n >= 1` (for typical competitive programming inputs; we also discuss `n <= 0` in Edge Cases).
- Total numbers printed: `1 + 2 + 3 + ... + n = n * (n + 1) / 2`.
- Output must be printed directly to standard output (`stdout`).

### Sample Input / Output

**Example 1**
```text
Input: n = 4

Output:
1 
2 3 
4 5 6 
7 8 9 10 
```
**Explanation:** The four rows contain `1, 2, 3,` and `4` numbers respectively. The sequence runs continuously from `1` to `10`. After row `3` ends with `6`, row `4` resumes immediately with `7, 8, 9, 10`.

**Example 2**
```text
Input: n = 2

Output:
1 
2 3 
```
**Explanation:** Row `1` prints `1`. Row `2` continues the sequence by printing `2` and `3`.

---

## 2. Intuition & Pattern Recognition

This pattern is classically known as **Floyd's Triangle**. It is a direct extension of **Pattern 3** (Number Triangle), with one crucial twist in **state persistence**:

| Pattern | Row Shape | What Gets Printed | State Reset Per Row? |
| :--- | :--- | :--- | :--- |
| Pattern 3 (`1`, `1 2`, `1 2 3`) | Row `i` has `i` items | Column index `j` | Yes (starts at `1` every row) |
| Pattern 13 (`1`, `2 3`, `4 5 6`) | Row `i` has `i` items | Continuous counter `num` | **No** (persists across rows) |

### Key Insight: Separate Geometry from Value
Every pattern problem becomes effortless when you decouple **shape (loop bounds)** from **content (what you print)**:
1. **Shape:**
   - Outer loop runs for `n` rows: `i` from `1` to `n`.
   - Inner loop runs `i` times for row `i`: `j` from `1` to `i`.
2. **Content:**
   - The printed values do **not** reset when `i` increments.
   - Because the state (`num`) must survive across iterations of the outer loop, **`num` must be declared and initialized outside the outer loop**.

```mermaid
flowchart TD
    INIT["int num = 1 (Initialized OUTSIDE Outer Loop)"] --> O["Outer Loop (i = 1 to n): Row Count"]
    O --> IN["Inner Loop (j = 1 to i): Items in Row i"]
    IN --> PR["Print num + ' ', then num = num + 1"]
    PR --> IN
    IN -- "j > i" --> NL["Print Newline (num preserves its value!)"]
    NL --> O
```

![Pattern 13 Floyd triangle dry run showing persistent counter num across rows](./assets/13_pattern_13_floyds_triangle.svg)

> [!IMPORTANT]
> **Geometry vs. State:** Loops (`i = 1..n`, `j = 1..i`) match Pattern 3 identically; moving `int num = 1;` *outside* the outer loop and printing `num++` is the only change that creates Floyd's Triangle.

---

## 3. Approaches

### Approach 1: Stateless Triangular-Number Formula (Math-Derived Alternative)

#### Thought Process
Notice the last number in each row:
- Row `1` ends at `1`
- Row `2` ends at `3` (`1 + 2`)
- Row `3` ends at `6` (`1 + 2 + 3`)
- Row `i - 1` ends at the `(i - 1)`-th triangular number: `T(i - 1) = (i - 1) * i / 2`

Therefore, the `j`-th number in row `i` (`1`-indexed) is always:
```text
value(i, j) = (i * (i - 1)) / 2 + j
```
This approach computes each cell directly from `(i, j)` without maintaining a mutable counter across rows. It is great when you need **random access** to a specific row/cell in `O(1)` time without printing earlier rows.

#### Step-by-Step Dry Run (`n = 4`)

| `i` | `rowStart = i * (i - 1) / 2` | `j` values | Printed values (`rowStart + j`) |
| :---: | :---: | :---: | :--- |
| `1` | `1 * 0 / 2 = 0` | `1` | `1 ` |
| `2` | `2 * 1 / 2 = 1` | `1, 2` | `2 3 ` |
| `3` | `3 * 2 / 2 = 3` | `1, 2, 3` | `4 5 6 ` |
| `4` | `4 * 3 / 2 = 6` | `1, 2, 3, 4` | `7 8 9 10 ` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print consecutive number triangle using the triangular number formula.
    void pattern13(int n) {
        // Process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Compute the count of numbers printed in all previous rows.
            long long prevCount = (1LL * i * (i - 1)) / 2;

            // Print i consecutive numbers for the current row.
            for (int j = 1; j <= i; j++) {
                cout << (prevCount + j) << " ";
            }

            // Start a new line after completing the row.
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern13(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — printing all `N * (N + 1) / 2` numbers dominates the runtime.
- **Space Complexity:** `O(1)` — only loop counters and one temporary variable `prevCount` are used.

---

### Approach 2: Stateful Counter with Nested Loops (Optimal / Standard Solution)

#### Thought Process
Since we are already printing every number sequentially from row `1` to row `n`, calculating `i * (i - 1) / 2` is unnecessary extra work. Instead, maintain a single variable `num` initialized to `1` **before** the outer loop:
1. Initialize `num = 1` outside the outer loop so it is never reset between rows.
2. Run the outer loop `i` from `1` to `n` to handle each row.
3. Run the inner loop `j` from `1` to `i` to print `i` values on row `i`.
4. Inside the inner loop, print `num` followed by a single space `" "`, then increment `num` by `1`.
5. After the inner loop finishes, print a newline to move to the next row.

#### Step-by-Step Dry Run (`n = 4`)

| Outer Loop `i` | Inner Loop `j` | `num` Before Print | Output Produced (Row) | `num` After `num = num + 1` |
| :---: | :---: | :---: | :--- | :---: |
| `1` | `1` | `1` | `1 ` | `2` |
| *end of row 1* | — | — | `\n` | `2` |
| `2` | `1` | `2` | `2 ` | `3` |
| `2` | `2` | `3` | `2 3 ` | `4` |
| *end of row 2* | — | — | `\n` | `4` |
| `3` | `1` | `4` | `4 ` | `5` |
| `3` | `2` | `5` | `4 5 ` | `6` |
| `3` | `3` | `6` | `4 5 6 ` | `7` |
| *end of row 3* | — | — | `\n` | `7` |
| `4` | `1` | `7` | `7 ` | `8` |
| `4` | `2` | `8` | `7 8 ` | `9` |
| `4` | `3` | `9` | `7 8 9 ` | `10` |
| `4` | `4` | `10` | `7 8 9 10 ` | `11` |
| *end of row 4* | — | — | `\n` | `11` |

#### Final Output (`n = 4`)
```text
1 
2 3 
4 5 6 
7 8 9 10 
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the consecutive number triangle.
    void pattern13(int n) {
        // Start the sequence at 1 outside the outer loop so it persists across rows.
        int num = 1;

        // Process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Print as many numbers as the current row number.
            for (int j = 1; j <= i; j++) {
                // Print the current number followed by a space.
                cout << num << " ";

                // Increase the number for the next position.
                num = num + 1;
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
    sol.pattern13(N);

    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — the inner loop executes `1 + 2 + 3 + ... + N = N * (N + 1) / 2` times in total, which grows quadratically with `N`.
- **Space Complexity:** `O(1)` — only a fixed number of scalar variables (`num`, `i`, `j`) are used; values are streamed directly to output without storing any matrix or array.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| Stateless Formula (`prevCount + j`) | `O(N^2)` | `O(1)` | Slightly more arithmetic per row; useful for random access to a specific row `i` or cell `(i, j)` in `O(1)`. Needs `1LL` cast to avoid intermediate multiplication overflow. |
| **Stateful Counter (`num++` outside loops)** | **`O(N^2)`** | **`O(1)`** | **Simplest, cleanest, and optimal for printing.** Zero multiplications/divisions; matches the exact natural flow of Floyd's Triangle. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Declaring `num = 1` inside the outer loop (Most Common Mistake):**
   - If you put `int num = 1;` inside `for (int i = 1; i <= n; i++)`, the counter resets on every row and prints Pattern 3 (`1`, `1 2`, `1 2 3`) instead of Pattern 13 (`1`, `2 3`, `4 5 6`).
   - **Rule of thumb:** Anything that must carry across rows belongs *before* the outer loop.

> [!WARNING]
> **Variable Scope Placement Fix:**
> ```diff
> + int num = 1; // FIX: persists across every row break
>   for (int i = 1; i <= n; i++) {
> -     int num = 1; // BUG: resets every row (outputs Pattern 3 instead!)
>       for (int j = 1; j <= i; j++) {
>           cout << num << " ";
>           num++;
>       }
>       cout << endl;
>   }
> ```

2. **Trailing Space Requirement:**
   - The problem explicitly specifies: *print a single space after every number, including a trailing space after the last number in each row*.
   - On strict online judges, omitting the space after the last number on a line causes a `Presentation Error` or `Wrong Answer`. Using `cout << num << " ";` handles this cleanly.

3. **Minimum Input (`n = 1`):**
   - Outer loop runs once (`i = 1`), inner loop runs once (`j = 1`), prints `1 ` followed by a newline.

4. **Non-Positive Input (`n <= 0`):**
   - With `for (int i = 1; i <= n; i++)`, the loop condition fails immediately and nothing is printed (graceful no-op).

5. **0-Indexed vs 1-Indexed Loops:**
   - If you write the outer loop with 0-indexing (`for (int i = 0; i < n; i++)`), the inner loop **must** be `for (int j = 0; j <= i; j++)` (or `j < i + 1`) so row `0` prints `1` number, row `1` prints `2` numbers, etc. Mixing `i = 0` with `j < i` will silently skip row `0` and print only `n - 1` rows.

6. **Integer Overflow for Huge `n`:**
   - The largest number printed is `n * (n + 1) / 2`. For `n >= 65536`, `n * (n + 1) / 2` exceeds 32-bit signed `int` max (`2,147,483,647`), so `num` would need to be `long long` (though printing ~2 billion numbers would already exceed practical time limits).

7. **I/O Flushing Overhead (`endl` vs `'\n'`):**
   - `cout << endl;` prints a newline and flushes the output buffer on every row. For very large `n`, using `'\n'` avoids unnecessary flushes and is noticeably faster.

---

## 6. Quick Revision Summary

- **Pattern Name:** Increasing Number Triangle / Floyd's Triangle.
- **Outer Loop:** `for (int i = 1; i <= n; i++)` -> controls the `n` rows.
- **Inner Loop:** `for (int j = 1; j <= i; j++)` -> prints exactly `i` values on row `i`.
- **State Placement:** Initialize `int num = 1;` **outside** the outer loop so it never resets across line breaks.
- **Inner Body:** Print `num << " "` (including trailing space), then increment `num++`.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.