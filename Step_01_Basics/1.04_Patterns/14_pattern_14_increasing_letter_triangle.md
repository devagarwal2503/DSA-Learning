# Pattern 14: Increasing Letter Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-14?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `ascii-arithmetic`, `char-iteration`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a right-angled **alphabet triangle** containing `n` rows such that:

- Every row starts with the uppercase letter `'A'`.
- Letters continue sequentially in alphabetical order across the row.
- Row 1 has `1` letter, Row 2 has `2` letters, ..., Row `i` (1-indexed) has `i` letters.
- Print letters **without spaces** between them, starting each row on a new line.

### Constraints
- `1 <= n <= 26` (ensures every row stays within `'A'` to `'Z'`, since there are 26 uppercase English letters).

### Sample Input & Output

**Example 1:**
```text
Input: n = 4

Output:
A
AB
ABC
ABCD
```
**Explanation:** The four rows print `A`, `AB`, `ABC`, and `ABCD`. Each row resets to `'A'` and extends one letter further than the previous row.

**Example 2:**
```text
Input: n = 2

Output:
A
AB
```
**Explanation:** Row 1 prints `A`. Row 2 starts over at `A` and adds `B`, producing `AB`.

**Example 3:**
```text
Input: n = 5

Output:
A
AB
ABC
ABCD
ABCDE
```

---

## 2. Intuition & Pattern Recognition

This problem is the **character counterpart of Pattern 3 (Number Triangle)**:
- In **Pattern 3**, row `i` prints `1, 2, ..., i`.
- In **Pattern 14**, row `i` prints `'A', 'B', ..., ('A' + i)` (using 0-indexed rows `i = 0, 1, ..., n - 1`).

### Core Observation: Row Symmetry & Boundaries
1. **Outer Loop (Rows):** There are `n` rows, indexed `i = 0` to `n - 1`.
2. **Starting Character:** Every single row **restarts** at `'A'`.
3. **Letter Count:** Row `i` (0-indexed) contains exactly `i + 1` letters.
4. **Ending Character:** Because `'A'` is already the first character (offset `0`), moving `i` steps forward reaches `'A' + i`:
   - `i = 0` -> `'A' + 0` = `'A'` (1 letter: `A`)
   - `i = 1` -> `'A' + 1` = `'B'` (2 letters: `AB`)
   - `i = 2` -> `'A' + 2` = `'C'` (3 letters: `ABC`)
   - `i = 3` -> `'A' + 3` = `'D'` (4 letters: `ABCD`)

### Why `'A' + i` Works in C++ (ASCII Arithmetic)
In C++, characters are stored as integer **ASCII codes**:

```text
Character :  'A'  'B'  'C'  'D'  ...  'Z'
ASCII Val :   65   66   67   68  ...   90
Offset    :   +0   +1   +2   +3  ...  +25
```

Because uppercase English letters occupy contiguous ASCII values (`65` to `90`):
- Adding integer `i` to `'A'` computes `65 + i`.
- Incrementing `ch++` advances to the next consecutive uppercase letter.
- The loop condition `ch <= 'A' + i` is inclusive so that the ending letter of the row is printed.

### Visual Grid Decomposition (`n = 4`)

```mermaid
flowchart TD
    O["Outer Loop (i = 0 to n - 1): Row Offset"] --> I["Inner Loop (char ch = 'A'; ch <= 'A' + i; ch++)"]
    I --> P["Print ch (no spaces)"]
    P --> I
    I -- "ch > 'A' + i" --> NL["Print '\\n' (next row resets ch = 'A')"]
    NL --> O
```

![Pattern 14 increasing letter triangle dry run for n = 4 showing ASCII offsets](./assets/14_pattern_14_ascii_triangle.svg)

> [!IMPORTANT]
> **Pattern 3 with ASCII Offsets:** Because `'A'` is already at offset `0`, row `i` (0-indexed) ends inclusively at `'A' + i`. Initializing `char ch = 'A'` inside the inner loop resets every row cleanly to `'A'`.

---

## 3. Approaches

### Approach 1: Integer Column Loop with Explicit Character Casting (Direct Mapping from Pattern 3)

#### Thought Process
If you already solved Pattern 3 (printing `1..i`), the most natural first step is keeping both loops as integers (`i` and `j`) and converting column index `j` into a letter via `static_cast<char>('A' + j)`.

#### Step-by-Step Dry Run (`n = 3`)
| Outer `i` | Inner `j` | `'A' + j` (int) | Cast to `char` | Output so far |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `0` | `65` | `'A'` | `A` |
| `0` | end | - | `\n` | `A\n` |
| `1` | `0` | `65` | `'A'` | `A\nA` |
| `1` | `1` | `66` | `'B'` | `A\nAB` |
| `1` | end | - | `\n` | `A\nAB\n` |
| `2` | `0` | `65` | `'A'` | `A\nAB\nA` |
| `2` | `1` | `66` | `'B'` | `A\nAB\nAB` |
| `2` | `2` | `67` | `'C'` | `A\nAB\nABC` |
| `2` | end | - | `\n` | `A\nAB\nABC\n` |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the increasing alphabet triangle using integer column index.
    void pattern14(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                // Convert 0-based column offset into uppercase ASCII letter.
                cout << static_cast<char>('A' + j);
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern14(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Total characters printed across all rows = `1 + 2 + ... + N = N * (N + 1) / 2`.
- **Space Complexity:** `O(1)`. Uses only two loop counters (`i`, `j`) and streams output directly.

---

### Approach 2: Direct `char` Loop Iteration (Optimal & Most Idiomatic)

#### Thought Process
Instead of maintaining an integer column counter `j` and casting `'A' + j` on every iteration, iterate directly using `char ch = 'A'` up to `'A' + i`. This eliminates the mental indirection and reads directly as: *"For each row `i`, print every letter from `'A'` to `'A' + i`."*

#### Step-by-Step Dry Run (`n = 4`)
```text
i = 0 | end = 'A' + 0 = 'A'
  ch = 'A' -> print 'A'
  ch = 'B' > 'A' -> loop ends -> print '\n'

i = 1 | end = 'A' + 1 = 'B'
  ch = 'A' -> print 'A'
  ch = 'B' -> print 'B'
  ch = 'C' > 'B' -> loop ends -> print '\n'

i = 2 | end = 'A' + 2 = 'C'
  ch = 'A' -> print 'A'
  ch = 'B' -> print 'B'
  ch = 'C' -> print 'C'
  ch = 'D' > 'C' -> loop ends -> print '\n'

i = 3 | end = 'A' + 3 = 'D'
  ch = 'A' -> print 'A'
  ch = 'B' -> print 'B'
  ch = 'C' -> print 'C'
  ch = 'D' -> print 'D'
  ch = 'E' > 'D' -> loop ends -> print '\n'
```

Final Output:
```text
A
AB
ABC
ABCD
```

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the increasing alphabet triangle.
    void pattern14(int n) {
        // Outer loop processes each row from index 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Inner loop resets to 'A' on every row and runs up to 'A' + i inclusive.
            for (char ch = 'A'; ch <= 'A' + i; ch++) {
                // Print the current letter without spaces.
                cout << ch;
            }
            // Move to the next line after finishing the current row.
            cout << '\n';
        }
    }
};

// Driver code
int main() {
    int n = 5;
    Solution sol;
    sol.pattern14(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The inner loop executes `1 + 2 + 3 + ... + N = N * (N + 1) / 2` times, which grows quadratically with `N`.
- **Space Complexity:** `O(1)`. Only constant auxiliary variables (`i` and `ch`) are used; characters are printed directly without buffering the entire grid.

> [!TIP]
> **Why `cout << '\n'` instead of `cout << endl`?** Both produce a newline, but `endl` additionally flushes the output buffer on every row. Using `'\n'` avoids unnecessary I/O flushes and is preferred in competitive programming.

---

### Approach 3: Incremental Row Buffer (Alternative / No Inner Re-iteration)

#### Thought Process
Notice that each row is simply the **previous row plus one new letter**:
- Row 0: `"A"`
- Row 1: `"A" + 'B' = "AB"`
- Row 2: `"AB" + 'C' = "ABC"`

If we maintain a `string row`, we only append one character per iteration and print `row`. While asymptotic time stays `O(N^2)` (printing `N * (N + 1) / 2` characters is the lower bound of the output itself), this illustrates string reuse and avoids recomputing the prefix.

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the increasing alphabet triangle by extending the previous row.
    void pattern14(int n) {
        if (n <= 0) return;

        string row;
        row.reserve(n);

        for (int i = 0; i < n; i++) {
            row.push_back(static_cast<char>('A' + i));
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern14(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Appending is amortized `O(1)` per row (`O(N)` total), but printing `row` of length `i + 1` on each step still takes `O(N^2)` total output operations.
- **Space Complexity:** `O(N)` auxiliary space to store the current row buffer of maximum length `n`.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **1. Integer Loop + Cast** | `O(N^2)` | `O(1)` | Directly mirrors Pattern 3; slightly more verbose due to `static_cast<char>`. |
| **2. Direct `char` Loop (Optimal)** | `O(N^2)` | `O(1)` | Cleanest, most idiomatic C++ solution; zero extra space and clear loop semantics. |
| **3. Row String Buffer** | `O(N^2)` | `O(N)` | Avoids inner loop logic by reusing previous row prefix, but uses extra `O(N)` memory. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Forgetting to reset `ch = 'A'` inside the outer loop (Most Common Mistake):**
   - *Bug:* Declaring `char ch = 'A';` **outside** the outer loop causes letters to continue from the previous row (`A`, `BC`, `DEF`, ...), which is actually a different pattern (Pattern 13-style continuous alphabet triangle).
   - *Fix:* Always initialize `ch = 'A'` inside the inner `for` loop header so every row restarts at `'A'`.

2. **Off-by-one condition (`<` vs `<=`):**
   - Using `ch < 'A' + i` skips the last character of every row (row `i = 0` prints nothing, row `i = 1` prints only `A`).
   - Always use `ch <= 'A' + i` when `i` starts at `0`.

3. **Accidental spaces between letters:**
   - The problem explicitly requires letters printed **without spaces** (`ABC`, not `A B C`). Printing `cout << ch << " ";` will fail exact output matching.

4. **1-indexed outer loop mismatch:**
   - If you write `for (int i = 1; i <= n; i++)`, the ending character must be `'A' + i - 1` (or `ch < 'A' + i`). Mixing 1-indexed `i` with `ch <= 'A' + i` prints one extra letter per row (`AB`, `ABC`, ...).

5. **Out-of-range `n` (`n > 26` or `n <= 0`):**
   - For `n = 0`, the outer loop runs 0 times and prints nothing (safe).
   - For `n > 26`, `'A' + 26` becomes `'['` (ASCII 91), moving into punctuation symbols rather than letters. The constraint `1 <= n <= 26` prevents this.

6. **Printing ASCII integers instead of characters:**
   - In C++, `'A' + j` evaluates to type `int` (due to integer promotion). Writing `cout << 'A' + j;` prints `65`, `66`, `67` instead of `A`, `B`, `C`. Always store in a `char` or use `static_cast<char>('A' + j)`.

> [!WARNING]
> **C++ Integer Promotion Fix:**
> ```diff
> - cout << ('A' + j);                    // BUG: prints ASCII ints (65, 66, 67)
> + cout << static_cast<char>('A' + j);   // FIX: casts back to char (A, B, C)
> ```

---

## 6. Quick Revision Summary

- **Pattern Rule:** Row `i` (0-indexed) prints consecutive uppercase letters from `'A'` to `'A' + i` inclusive.
- **Key C++ Trap:** `'A' + j` promotes to `int` -> use `for (char ch = 'A'; ch <= 'A' + i; ch++)` or cast explicitly with `static_cast<char>`.
- **Reset Rule:** Initialize `ch = 'A'` inside the outer loop so every row begins at `'A'`.
- **Complexity:** Time `O(N^2)` (prints `N * (N + 1) / 2` chars), Space `O(1)`.
- **Formatting:** No spaces between characters; one `'\n'` after each row.
- **Constraint Check:** `1 <= n <= 26` keeps all characters strictly within `'A'` (`65`) to `'Z'` (`90`).