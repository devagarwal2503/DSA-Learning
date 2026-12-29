# Pattern 15: Reverse Letter Triangle (Decreasing Alphabet Triangle)

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-15?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `character-arithmetic`, `ascii`, `inverted-triangle`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print an inverted (decreasing) alphabet triangle containing `n` rows.

- The **first row** contains `n` consecutive uppercase English letters starting from `'A'`.
- Each subsequent row contains **one fewer letter** than the previous row, ending with the last row containing only `'A'`.
- Every row **always starts from `'A'`** and progresses sequentially in alphabetical order.
- Print the letters **without spaces** between them.
- Start each row on a **new line**.

### Constraints
- `1 <= n <= 26` (ensures all printed characters stay within uppercase ASCII letters `'A'` to `'Z'`).

### Sample Input / Output

**Example 1:**
```text
Input:  n = 4
Output:
ABCD
ABC
AB
A
```
*Explanation:* The 4 rows have lengths `4, 3, 2, 1`. Every row begins at `'A'` and stops one letter earlier than the previous row.

**Example 2:**
```text
Input:  n = 2
Output:
AB
A
```
*Explanation:* Row 0 prints 2 letters (`AB`); row 1 prints 1 letter (`A`).

---

## 2. Intuition & Pattern Recognition

This problem combines two foundational pattern-printing techniques:
1. **Inverted Triangle Geometry** (same shrinking row length as Pattern 5 / Pattern 6).
2. **Alphabet Reset per Row** (same `'A'`-anchored character loop as Pattern 14).

Observe the structure for `n = 4`:

```text
Row index (i) | Letters printed | Count (n - i) | Ending char | Offset from 'A' (n - i - 1)
--------------+-----------------+---------------+-------------+----------------------------
      0       | ABCD            |       4       |     'D'     | 'A' + 3
      1       | ABC             |       3       |     'C'     | 'A' + 2
      2       | AB              |       2       |     'B'     | 'A' + 1
      3       | A               |       1       |     'A'     | 'A' + 0
```

### Key Insight: Why `n - i - 1` (and NOT `n - i`)?
Because `'A'` **already occupies the first position** (offset `0`).  
In ASCII, uppercase letters are contiguous (`'A' = 65`, `'B' = 66`, ..., `'Z' = 90`). To print `k = n - i` consecutive characters starting at `'A'`, you step forward `k - 1` times:

```text
Row i = 1 (n = 4) needs k = 4 - 1 = 3 letters:

  offset:    0     1     2
  char:     'A'   'B'   'C'
             ^           ^
           start    'A' + (4 - 1 - 1) = 'A' + 2 = 'C'
```

If you mistakenly wrote `ch <= 'A' + (n - i)`, row `1` would run through offset `3` (`'D'`) and print `4` letters (`ABCD`) instead of `3` (`ABC`).

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Completed Rows"] --> I["Inner Loop (ch = 'A'; ch <= 'A' + (n - i - 1); ch++)"]
    I --> P["Print ch (no spaces)"]
    P --> I
    I -- "ch > end" --> NL["Print '\\n' (next row drops 1 letter)"]
    NL --> O
```

> [!IMPORTANT]
> **Pattern 5 + Pattern 14 Hybrid:** Every row resets to `'A'` (offset `0`), while the ending character shrinks by `1` per row via `'A' + (n - i - 1)` (equivalently strict `ch < 'A' + (n - i)`).

---

## 3. Approaches

### Approach 1: String Buffer / Prefix Truncation (Intuitive Baseline)

#### Thought Process
Build the full first row (`"ABCD..."` of length `n`) once inside a `string`. Then, for each row `i` from `0` to `n - 1`, print the string and pop its last character (`row.pop_back()`).

This is easy to visualize if you think of each row as "take the previous row and chop off the last letter." However, it allocates an auxiliary `string` of length `n` when we don't actually need to store anything.

#### Step-by-Step Dry Run (`n = 4`)
```text
Initial build: row = "ABCD"

Iteration | Action             | Printed Output
----------+--------------------+---------------
  i = 0   | print "ABCD", pop  | ABCD
  i = 1   | print "ABC",  pop  | ABC
  i = 2   | print "AB",   pop  | AB
  i = 3   | print "A",    pop  | A
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    void pattern15(int n) {
        if (n <= 0) return;

        // Step 1: Build the longest row ('A' .. 'A' + n - 1).
        string row;
        row.reserve(n);
        for (int j = 0; j < n; j++) {
            row.push_back(static_cast<char>('A' + j));
        }

        // Step 2: Print the current row, then shrink it by 1 character.
        for (int i = 0; i < n; i++) {
            cout << row << '\n';
            row.pop_back();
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

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Building the string takes `O(N)`. Printing it across `N` iterations outputs `N + (N - 1) + ... + 1 = N * (N + 1) / 2` characters, which is `O(N^2)`.
- **Space Complexity:** `O(N)` — Stores the `string row` of length `N`.

---

### Approach 2: Nested Character Loop (Optimal — Direct Printing)

#### Thought Process
We don't need to store any row in memory because each character is printed immediately and never reused. Use two nested loops:
1. **Outer loop (`i`):** Runs from `0` to `n - 1`, tracking the current row index.
2. **Inner loop (`ch`):** Starts at `'A'` and increments one letter at a time while `ch <= 'A' + (n - i - 1)`.
3. After the inner loop finishes for a row, emit a newline (`'\n'`).

#### Step-by-Step Dry Run (`n = 4`)

```text
i | n - i | End char: 'A' + (n - i - 1) | Inner loop values of ch | Output line
--+-------+-----------------------------+-------------------------+------------
0 |   4   | 'A' + 3 = 'D'               | 'A', 'B', 'C', 'D'      | ABCD
1 |   3   | 'A' + 2 = 'C'               | 'A', 'B', 'C'           | ABC
2 |   2   | 'A' + 1 = 'B'               | 'A', 'B'                | AB
3 |   1   | 'A' + 0 = 'A'               | 'A'                     | A
```

Visual sweep across the 2D character grid (`n = 4`):

![Pattern 15 reverse letter triangle dry run for n = 4](./assets/15_pattern_15_reverse_alpha.svg)

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the decreasing alphabet triangle.
    void pattern15(int n) {
        // Outer loop: controls the row index (0 to n - 1).
        for (int i = 0; i < n; i++) {
            // Inner loop: start at 'A' and print n - i consecutive letters.
            // End at 'A' + (n - i - 1) because 'A' already takes the 1st slot.
            for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
                cout << ch;
            }
            // Move to the next line after finishing the row.
            cout << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern15(n);
    return 0;
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(N^2)` — Total characters printed equals `N + (N - 1) + ... + 1 = N * (N + 1) / 2`. Dropping constants and lower-order terms gives `O(N^2)`.
- **Space Complexity:** `O(1)` — Only two loop variables (`i` and `ch`) are used. Output goes straight to `stdout` without intermediate buffers.

> [!TIP]
> **Variant Note (Countdown Outer Loop):** You can avoid writing `n - i - 1` altogether by letting the outer loop count down the remaining row length directly:
> ```cpp
> for (int len = n; len >= 1; len--) {
>     for (char ch = 'A'; ch < 'A' + len; ch++) {
>         cout << ch;
>     }
>     cout << '\n';
> }
> ```
> Notice the strict `<` instead of `<=`: `'A' + len` is the **exclusive** upper bound, so `len` letters are printed cleanly. Same `O(N^2)` time and `O(1)` space.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :---: | :---: | :--- |
| **String Buffer + `pop_back()`** | `O(N^2)` | `O(N)` | Slightly simpler intuition if thinking in terms of truncating the previous line, but wastes `O(N)` memory. |
| **Direct Nested Character Loop (Optimal)** | `O(N^2)` | `O(1)` | Zero extra memory, clean direct printing. Standard interview/CP solution. |
| **Countdown Outer Loop Variant (Optimal)** | `O(N^2)` | `O(1)` | Eliminates the `- 1` off-by-one expression by tracking `len` directly with `< 'A' + len`. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Off-by-one in upper bound (`n - i` vs `n - i - 1`):**
   - Using `ch <= 'A' + (n - i)` prints one extra letter per row (`n + 1` letters on row 0, ending at `'B'` on the last row instead of `'A'`).
   - Either use `ch <= 'A' + (n - i - 1)` **or** strict inequality `ch < 'A' + (n - i)`. Both produce exactly `n - i` characters.

> [!WARNING]
> **Upper-Bound Offset Fix (`- 1` or strict `<`):**
> ```diff
> - for (char ch = 'A'; ch <= 'A' + (n - i); ch++) {     // BUG: prints n - i + 1 letters
> + for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) { // FIX: prints n - i letters
>       cout << ch;
>   }
> ```
2. **Minimum input (`n = 1`):**
   - Outer loop executes once (`i = 0`). Inner loop bound is `'A' + (1 - 0 - 1) = 'A'`. Prints a single `'A'` followed by a newline.
3. **Maximum input (`n = 26`):**
   - First row runs from `'A'` (`65`) to `'Z'` (`90`). Still safely within signed `char` (`-128` to `127`) and printable uppercase ASCII.
   - *Interview follow-up:* If `n > 26` were ever allowed, you would either wrap around using `'A' + (j % 26)` or document that the problem requires `1 <= n <= 26`.
4. **Unexpected spaces between letters:**
   - Unlike some pattern problems, Pattern 15 explicitly asks for letters **without spaces** (`ABCD`, not `A B C D`). Adding `' '` causes WA (Wrong Answer) on online judges.
5. **`char` overflow warning (general good habit):**
   - In `ch <= 'A' + (n - i - 1)`, the RHS is promoted to `int` in C++ due to integer promotion, so there is no overflow when comparing `char` against `int`. However, assigning `'A' + j` back to a `char` variable requires staying within `1 <= n <= 26` (or `char` range).
6. **Using `endl` vs `'\n'`:**
   - `cout << endl;` flushes the output buffer on every row. Prefer `'\n'` in tight loops and competitive programming.

---

## 6. Quick Revision Summary

- **Shape:** Inverted triangle — row `i` (0-indexed) has `n - i` characters.
- **Anchor:** Every row resets to `'A'`.
- **Formula:** `for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++)` (or `ch < 'A' + (n - i)`).
- **Why `- 1`?** `'A'` already occupies offset `0`, so printing `k` letters requires stepping only `k - 1` positions forward.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` chars printed), `O(1)` auxiliary space.
- **Formatting:** No spaces between characters; newline after each row.

### Self-Check Questions

1. **For `n = 6` and `i = 2`, what exact string is printed?**
   <details><summary>Answer</summary>
   <code>ABCD</code>. Row <code>i = 2</code> needs <code>n - i = 6 - 2 = 4</code> letters. Ending offset is <code>4 - 1 = 3</code>, so <code>ch</code> runs from <code>'A'</code> to <code>'A' + 3 = 'D'</code>.
   </details>

2. **How many total characters (excluding newlines) are printed when `n = 26`?**
   <details><summary>Answer</summary>
   <code>26 * 27 / 2 = 351</code> characters.
   </details>

3. **Why is `'A' + (n - i - 1)` guaranteed not to overflow a signed 8-bit `char` for `n = 26`?**
   <details><summary>Answer</summary>
   First, in C++ integer arithmetic, <code>'A' + (n - i - 1)</code> evaluates as an <code>int</code>. Second, the maximum value is <code>65 + 25 = 90</code> (<code>'Z'</code>), which is well below the signed <code>char</code> maximum of <code>127</code>.
   </details>