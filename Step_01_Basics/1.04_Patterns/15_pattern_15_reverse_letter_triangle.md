# Pattern 15: Reverse Letter Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-15?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `ascii-arithmetic`, `char-iteration`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print an **inverted (reverse) alphabet triangle** containing `n` rows.

- The **first row** contains `n` consecutive uppercase English letters starting from `'A'`.
- Each subsequent row contains **one fewer letter** than the previous row, trimming from the right end.
- The **last row** contains only a single letter: `'A'`.
- Letters within each row are printed **without spaces** between them, and each row begins on a new line.

### Constraints
- `1 <= n <= 26` (ensures every printed character remains within uppercase English letters `'A'` to `'Z'`).

### Sample Input & Output

**Example 1**
- **Input:** `n = 4`
- **Output:**
```text
ABCD
ABC
AB
A
```
- **Explanation:** The 4 rows contain `4, 3, 2, 1` letters respectively. Every row starts at `'A'` and proceeds alphabetically without spaces.

**Example 2**
- **Input:** `n = 2`
- **Output:**
```text
AB
A
```
- **Explanation:** Row 0 prints 2 letters (`AB`); row 1 prints 1 letter (`A`).

---

## 2. Intuition & Pattern Recognition

This problem combines two classic beginner pattern concepts:
1. **Inverted Triangle Shape (from Pattern 5):** For a `0`-indexed row `i` (where `0 <= i < n`), the number of items to print is `n - i`.
2. **Alphabet Mapping (from Pattern 14):** Instead of printing `*`, each row iterates through consecutive uppercase ASCII letters starting at `'A'`.

### Key Insight: Why `n - i - 1`?
A very common off-by-one confusion is why the upper bound uses `n - i - 1` instead of `n - i`.

Because **counting starts at `'A'`** (offset `0`), `'A'` already occupies the **1st position** of the row. To print `k` consecutive letters starting from `'A'`, you only move forward by `k - 1` steps:

```text
Offset from 'A':   0    1    2    3
Character:        'A'  'B'  'C'  'D'
Letter count:      1    2    3    4
```

So for row `i`, which requires `k = n - i` letters:
- **Start character:** `'A'` (offset `0`)
- **End character:** `'A' + (n - i - 1)` (offset `n - i - 1`)

### ASCII Arithmetic Mechanics
In C++, characters are stored as integer ASCII codes:
- `'A'` = `65`
- `'B'` = `66`
- ...
- `'Z'` = `90`

Adding an integer offset `j` to `'A'` shifts forward in the alphabet by `j` positions. For example, `'A' + 2 == 67 == 'C'`.

### Relationship to Previous Patterns
- **Pattern 5 (Inverted Star Triangle):** Same outer/inner count (`n - i` items per row), just prints `'*'` instead of letters.
- **Pattern 14 (Increasing Letter Triangle):** Same character loop logic, but rows grow from `1` to `n` (`'A' + i`) instead of shrinking from `n` to `1` (`'A' + (n - i - 1)`).

---

## 3. Approaches

### Approach 1: Buffer & Shrink (Storing the Row in a String)

#### Thought Process
Before using nested loops directly with character arithmetic, one intuitive way to solve this is to construct the full base string of length `n` (`"ABCD..."` for `n = 4`), print it, and repeatedly remove the last character (`pop_back()`) after each row.

While clean and readable, storing the string introduces `O(N)` auxiliary memory, whereas the optimal solution requires only `O(1)` extra space.

#### Step-by-Step Dry Run (`n = 4`)
```text
Initial build: row = "ABCD"

Iteration 0: print "ABCD" -> pop_back() -> row = "ABC"
Iteration 1: print "ABC"  -> pop_back() -> row = "AB"
Iteration 2: print "AB"   -> pop_back() -> row = "A"
Iteration 3: print "A"    -> pop_back() -> row = ""
```

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    // Build the full first row once, then print and shrink each iteration.
    void pattern15(int n) {
        string row;
        row.reserve(n);

        // Step 1: Build the base row of length n ("A", "AB", ..., up to n letters).
        for (int j = 0; j < n; j++) {
            row.push_back(static_cast<char>('A' + j));
        }

        // Step 2: Print the current row, then trim the last character.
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

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Building the initial string takes `O(N)`. Printing strings of lengths `N, N - 1, ..., 1` outputs `N * (N + 1) / 2` characters in total.
- **Space Complexity:** `O(N)` extra space to store the `row` string.

---

### Approach 2: Nested Loops with Integer Offset (Better — `O(1)` Space)

#### Thought Process
We don't need to store a string in memory at all. Using two nested loops:
- Outer loop `i` goes from `0` to `n - 1` (controls the row number).
- Inner loop `j` goes from `0` to `n - i - 1` (counts the offset from `'A'`).
- Inside the inner loop, compute `static_cast<char>('A' + j)` and print it immediately.

This achieves `O(1)` space complexity and avoids any string allocation. Note that casting `'A' + j` to `char` is crucial in C++: without the cast, `cout << ('A' + j)` prints the **integer ASCII value** (e.g., `65`) instead of the character `'A'`!

#### Step-by-Step Dry Run (`n = 4`)
| Row `i` | `n - i - 1` | Values of `j` | Characters `'A' + j` | Row Output |
|---|---|---|---|---|
| `0` | `3` | `0, 1, 2, 3` | `'A', 'B', 'C', 'D'` | `ABCD` |
| `1` | `2` | `0, 1, 2` | `'A', 'B', 'C'` | `ABC` |
| `2` | `1` | `0, 1` | `'A', 'B'` | `AB` |
| `3` | `0` | `0` | `'A'` | `A` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the decreasing alphabet triangle using an integer offset loop.
    void pattern15(int n) {
        for (int i = 0; i < n; i++) {
            // Print n - i consecutive letters using offset j from 'A'.
            for (int j = 0; j < n - i; j++) {
                cout << static_cast<char>('A' + j);
            }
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
- **Time Complexity:** `O(N^2)`. Total inner iterations = `N + (N - 1) + ... + 1 = N * (N + 1) / 2`.
- **Space Complexity:** `O(1)`. Only loop variables `i`, `j`, and `n` are used.

---

### Approach 3: Nested Loops with Direct Character Iteration (Optimal / Idiomatic Striver Solution)

#### Thought Process
Instead of keeping an integer offset `j` and casting `'A' + j` to `char` on every iteration, we can iterate directly with a `char` variable `ch`:
- Start `ch` at `'A'`.
- Continue as long as `ch <= 'A' + (n - i - 1)`.
- Increment `ch++` on each step.

Because `ch` is already of type `char`, `cout << ch` prints the letter directly without needing any type cast. This matches the standard Striver A2Z solution and reads very naturally.

#### Step-by-Step Dry Run (`n = 4`)
```text
n = 4

i = 0:  limit = 'A' + (4 - 0 - 1) = 'A' + 3 = 'D' (68)
        ch: 'A' -> 'B' -> 'C' -> 'D'   | Output: ABCD\n

i = 1:  limit = 'A' + (4 - 1 - 1) = 'A' + 2 = 'C' (67)
        ch: 'A' -> 'B' -> 'C'          | Output: ABC\n

i = 2:  limit = 'A' + (4 - 2 - 1) = 'A' + 1 = 'B' (66)
        ch: 'A' -> 'B'                 | Output: AB\n

i = 3:  limit = 'A' + (4 - 3 - 1) = 'A' + 0 = 'A' (65)
        ch: 'A'                        | Output: A\n
```

Combined Output:
```text
ABCD
ABC
AB
A
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the decreasing alphabet triangle.
    void pattern15(int n) {
        // Process each row from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Start each row at 'A' and print n - i consecutive letters.
            // End letter is (n - i - 1) steps after 'A' since 'A' is position 1.
            for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
                cout << ch;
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
    sol.pattern15(N);

    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The rows print `N + (N - 1) + ... + 1 = N * (N + 1) / 2` letters, which grows quadratically with `N`. (Since `N <= 26`, this executes at most `26 * 27 / 2 = 351` iterations in practice.)
- **Space Complexity:** `O(1)`. Uses only a fixed number of variables (`i`, `ch`) and streams each letter directly to stdout without storing the pattern.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
|---|---|---|---|
| **Approach 1: Buffer & Shrink (`string`)** | `O(N^2)` | `O(N)` | Very readable and avoids repeated ASCII arithmetic; uses extra memory for the string buffer. |
| **Approach 2: Integer Offset Loop** | `O(N^2)` | `O(1)` | Zero extra space and crystal-clear `j < n - i` bound; requires explicit `static_cast<char>('A' + j)` in C++. |
| **Approach 3: Direct Character Loop (Optimal)** | `O(N^2)` | `O(1)` | Zero extra space, no cast needed, idiomatic C++. Be mindful of the inclusive `<=` bound and the `- 1` offset. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Off-by-one error in the upper bound (`<=` vs `<` and `- 1`):**
   - Writing `ch <= 'A' + (n - i)` prints `n - i + 1` letters (one extra letter per row, e.g., `ABCDE` when `n = 4`).
   - Fix: Either use `ch <= 'A' + (n - i - 1)` (inclusive) **or** `ch < 'A' + (n - i)` (exclusive).
2. **Printing ASCII numbers instead of letters:**
   - In C++, `'A' + j` undergoes integer promotion to type `int`. Writing `cout << ('A' + j);` prints `656667...` instead of `ABC...`.
   - Fix: Either iterate directly with `char ch`, or cast with `static_cast<char>('A' + j)`.
3. **Exceeding the alphabet (`n > 26`):**
   - With `1 <= n <= 26`, the largest character is `'A' + 25 = 'Z'` (ASCII `90`). If constraints were lifted and `n > 26`, `'A' + 26` would print `'['` (ASCII `91`), `'\'`, `']'`, etc. Always clarify constraint bounds with the interviewer.
4. **Adding unintended spaces between letters:**
   - Unlike some pattern problems, Pattern 15 expects **no spaces** between letters (`ABCD`, not `A B C D`). Adding `" "` will fail exact-match grading.
5. **Forgetting the newline at the end of each row:**
   - `cout << endl;` (or `'\n'`) must be placed **outside** the inner loop and **inside** the outer loop so each row appears on its own line.
6. **Minimum input (`n = 1`):**
   - Outer loop runs once (`i = 0`). Inner loop runs for `ch = 'A'` to `'A' + 0` (`'A'`). Output is simply `A` followed by a newline.
7. **Maximum input (`n = 26`):**
   - First row prints the entire uppercase alphabet `ABCDEFGHIJKLMNOPQRSTUVWXYZ`. Last row prints `A`. Total characters printed = `26 * 27 / 2 = 351`.
8. **Using `'\n'` vs `endl`:**
   - `endl` flushes the output buffer on every row. For large outputs (or competitive programming), `'\n'` is preferred for speed; both produce identical visual output.

---

## 6. Quick Revision Summary

- **Shape:** Inverted triangle -> row `i` (`0`-indexed) has **`n - i` characters**.
- **Starting char:** Every row resets to `'A'`.
- **Ending char:** `'A' + (n - i - 1)` (subtract `1` because `'A'` already occupies position `1`), or use strict `<` with `'A' + (n - i)`.
- **C++ gotcha:** `'A' + j` evaluates to `int`; either use a `char` loop variable or `static_cast<char>`.
- **Spacing:** No spaces between characters; one newline after every row.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.