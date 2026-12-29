# Pattern 18: Reverse Alphabet Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-18?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `ascii-arithmetic`, `character-patterns`, `suffix-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **reverse alphabet triangle** containing `n` rows using the first `n` uppercase English letters.

### Rules & Formatting
- Use the first `n` uppercase letters (`'A'` through `'A' + n - 1`).
- Keep all rows **left-aligned**.
- Within each row, letters appear in **increasing alphabetical order**.
- Every row ends with the **same letter** (the `n`-th letter of the alphabet).
- Print **one space after every letter**, including the last letter in each row.
- Start each row on a new line.

### Constraints
- `1 <= n <= 26`

### Sample Input / Output

**Example 1**
- **Input:** `n = 4`
- **Output:**
```text
D 
C D 
B C D 
A B C D 
```
*(Note: Each line ends with a trailing space.)*

**Explanation:** The first 4 uppercase letters are `A, B, C, D`. The fixed ending letter is `D`. The four rows contain `1, 2, 3, 4` letters respectively, starting one letter earlier each time (`D`, `C`, `B`, `A`) and moving forward up to `D`.

**Example 2**
- **Input:** `n = 2`
- **Output:**
```text
B 
A B 
```
**Explanation:** Row 1 contains `B ` and Row 2 contains `A B `. Both rows end with `B` and have a space after every letter.

**Edge Case Example (from FAQ)**
- **Input:** `n = 1`
- **Output:**
```text
A 
```
**Explanation:** There is only one row containing `A`, followed by one space and a newline.

---

## 2. Intuition & Pattern Recognition

Think of this pattern as printing **expanding suffixes** of the first `n` uppercase letters:

- Fixed ending letter: `endChar = 'A' + n - 1` (for `n = 4`, this is `'D'`).
- Moving starting letter: decreases by `1` on each new row (`'D' -> 'C' -> 'B' -> 'A'`).
- Direction inside each row: always **left-to-right in alphabetical order** (`startChar -> endChar`).
- Row lengths: `1, 2, 3, ..., n` (a total of `n * (n + 1) / 2` characters printed).

![Pattern 18 reverse alphabet triangle expanding suffixes mapped to left-aligned output for n = 4](./assets/18_pattern_18_reverse_alphabet.svg)

> [!IMPORTANT]
> **Key Insight:** Unlike Pattern 14 (where every row starts at `'A'` and the *ending* letter grows), Pattern 18 flips that anchor—the **ending letter is fixed** at `'A' + n - 1` and the **starting letter moves backward** toward `'A'`. All printed rows remain **left-aligned at column 0** (zero leading spaces).

---

## 3. Approaches

### Approach 1: Extra-Space Alphabet Buffer (Brute / Intuitive)

#### Thought Process
A beginner often thinks in terms of strings: first generate the base alphabet string `"ABCD..."` of length `n`, then for each row print its suffix from index `i` to `n - 1` separated by spaces. While easy to visualize, storing the alphabet array/string uses unnecessary extra memory.

#### Step-by-Step Dry Run (`n = 4`)
- Base string: `alpha = "ABCD"`
- `i = 3`: print `alpha[3]` -> `D `
- `i = 2`: print `alpha[2..3]` -> `C D `
- `i = 1`: print `alpha[1..3]` -> `B C D `
- `i = 0`: print `alpha[0..3]` -> `A B C D `

#### C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    void pattern18(int n) {
        // Store the first n uppercase letters.
        string alpha;
        alpha.reserve(n);
        for (int i = 0; i < n; i++) {
            alpha.push_back('A' + i);
        }

        // Print suffixes starting from the end of alpha down to index 0.
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                cout << alpha[j] << ' ';
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern18(n);
    return 0;
}
```

#### Complexity
- **Time Complexity:** `O(N^2)` — `O(N)` to build `alpha`, plus `1 + 2 + ... + N = N * (N + 1) / 2` prints.
- **Space Complexity:** `O(N)` — storing the `alpha` string of length `N`.

---

### Approach 2: Forward Outer Loop with Offset (Better — `O(1)` Space)

#### Thought Process
We do not need to store `"ABCD..."` because ASCII letters are contiguous. We can compute any letter on the fly as `'A' + offset`.

If we keep the outer loop running naturally from `row = 0` to `n - 1`:
- On row `row`, there are `row + 1` letters to print.
- The starting letter is `start = ('A' + n - 1) - row`.
- The ending letter is always `'A' + n - 1`.

#### Step-by-Step Dry Run (`n = 4`)

| `row` | `start = 'D' - row` | Inner `ch` values (`ch <= 'D'`) | Row Output |
| :---: | :---: | :---: | :--- |
| `0` | `'D'` | `'D'` | `D ` |
| `1` | `'C'` | `'C'`, `'D'` | `C D ` |
| `2` | `'B'` | `'B'`, `'C'`, `'D'` | `B C D ` |
| `3` | `'A'` | `'A'`, `'B'`, `'C'`, `'D'` | `A B C D ` |

#### C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    void pattern18(int n) {
        char endChar = 'A' + n - 1; // Fixed ending letter for every row.

        for (int row = 0; row < n; row++) {
            char startChar = endChar - row; // Moves backward by 1 each row.
            for (char ch = startChar; ch <= endChar; ch++) {
                cout << ch << ' ';
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern18(n);
    return 0;
}
```

#### Complexity
- **Time Complexity:** `O(N^2)` — prints `N * (N + 1) / 2` letters, each followed by a space.
- **Space Complexity:** `O(1)` — only loop/character variables are used.

---

### Approach 3: Backward Outer Loop with Direct ASCII Start (Optimal — Reference Solution)

#### Thought Process
This is the cleanest formulation and matches Striver's reference solution:
1. Run the outer `for` loop backward from `i = n - 1` down to `0`. This value `i` directly represents the **0-based alphabet offset of the row's starting letter**.
2. Start the inner `for` loop at `ch = 'A' + i`.
   - On the first row (`i = n - 1`), `ch` starts at the `n`-th letter.
   - On the last row (`i = 0`), `ch` starts at `'A'`.
3. Continue while `ch < 'A' + n`. The strict `<` stops right after printing `'A' + n - 1`.
4. Print `ch` followed by a single space `" "`, and print a newline after each row.

```mermaid
flowchart TD
    A["Start: Read n (1 to 26)"] --> B["Outer loop: i = n - 1 down to 0"]
    B --> C["Inner loop: ch = 'A' + i"]
    C --> D{"ch < 'A' + n?"}
    D -- Yes --> E["Print ch + ' ' (incl. trailing space)"]
    E --> F["ch++"]
    F --> D
    D -- No --> G["Print newline '\\n'"]
    G --> H{"i - 1 >= 0?"}
    H -- Yes --> B
    H -- No --> I["Done: n * (n + 1) / 2 letters"]
```

#### Step-by-Step Dry Run (`n = 3`)

```text
n = 3, upper bound = 'A' + 3 = 'D' (exclusive)

Outer i = 2:
  ch = 'A' + 2 = 'C'  ('C' < 'D' -> true)  -> print "C "
  ch = 'D'            ('D' < 'D' -> false) -> stop inner loop
  print newline

Outer i = 1:
  ch = 'A' + 1 = 'B'  ('B' < 'D' -> true)  -> print "B "
  ch = 'C'            ('C' < 'D' -> true)  -> print "C "
  ch = 'D'            ('D' < 'D' -> false) -> stop inner loop
  print newline

Outer i = 0:
  ch = 'A' + 0 = 'A'  ('A' < 'D' -> true)  -> print "A "
  ch = 'B'            ('B' < 'D' -> true)  -> print "B "
  ch = 'C'            ('C' < 'D' -> true)  -> print "C "
  ch = 'D'            ('D' < 'D' -> false) -> stop inner loop
  print newline
```

Final printed pattern for `n = 3`:
```text
C 
B C 
A B C 
```

#### C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the growing reverse alphabet triangle.
    void pattern18(int n) {
        // Choose the first letter offset of each row (from n - 1 down to 0).
        for (int i = n - 1; i >= 0; i--) {
            // Print letters from the row's first letter
            // to the Nth letter of the alphabet.
            for (char ch = 'A' + i; ch < 'A' + n; ch++) {
                // Print one space after each letter.
                cout << ch << " ";
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }
};

// Driver code
int main() {
    int N = 5; // Prints: E / D E / C D E / B C D E / A B C D E

    // Create an instance of the Solution class.
    Solution sol;
    sol.pattern18(N);

    return 0;
}
```

#### Complexity
- **Time Complexity:** `O(N^2)` — the rows contain `1, 2, 3, ..., N` letters, totaling `N * (N + 1) / 2`. Each letter is printed along with a trailing space, so total work scales quadratically with `N`.
- **Space Complexity:** `O(1)` — only a constant number of loop variables (`i`, `ch`) are used; the pattern is streamed directly to output without storing rows.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :---: | :---: | :--- |
| **1. Extra-Space Alphabet Buffer** | `O(N^2)` | `O(N)` | Easy string-based intuition, but wastes memory storing contiguous letters. |
| **2. Forward Outer Loop + Offset** | `O(N^2)` | `O(1)` | Optimal; avoids extra space and keeps outer loop counting up (`0` to `n - 1`). |
| **3. Backward Outer Loop (Reference)** | `O(N^2)` | `O(1)` | Optimal and shortest; outer variable `i` directly maps to `'A' + i`. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Minimum Input (`n = 1`):**
   - Output must be a single row containing `A ` followed by a newline. Both Approach 2 and Approach 3 handle this cleanly (`i = 0`, prints `'A'`, stops at `'B'`).
2. **Maximum Input (`n = 26`):**
   - The last printed letter is `'A' + 25 = 'Z'` (ASCII `90`). The strict loop bound `'A' + 26` evaluates to `91` (`'['`), which safely fits inside a signed 8-bit `char` (max `127`) without overflow.
   - Output row 26 contains all 26 letters: `A B C ... Z `.
3. **Strict `<` vs `<=` Boundary Bug:**
   - Writing `ch <= 'A' + n` prints one extra letter per row (e.g., for `n = 4`, every row ends with `E`, and for `n = 26`, every row ends with `[`). Either use `ch < 'A' + n` or `ch <= 'A' + n - 1`.

> [!WARNING]
> **Two common line-level bugs in the inner loop:**
> ```diff
> - for (char ch = 'A' + i; ch <= 'A' + n; ch++) {  // Off-by-one: prints extra 'E' (or '[' for n=26)
> + for (char ch = 'A' + i; ch < 'A' + n; ch++) {   // Strict '<' stops cleanly at 'A' + n - 1
> -     cout << 'A' + i << " ";                     // Bug: promotes char + int -> prints 65, 66...
> -     cout << ch;                                 // Bug: omits required space after each letter
> +     cout << ch << " ";                          // Prints letter + trailing space
>   }
> ```
4. **Trailing Space Requirement:**
   - Automated judges for this problem explicitly expect **one space after every letter, including the last letter of each row**. Removing the trailing space can cause a Presentation Error or Wrong Answer.
5. **Printing Numbers Instead of Letters:**
   - In C++, `'A' + i` promotes to `int`. If you pass it directly to `cout << 'A' + i` without assigning it to a `char` variable (like `char ch = 'A' + i`), C++ prints the ASCII integer (`65`, `66`, ...) instead of `'A'`, `'B'`.
6. **Left Alignment Confusion:**
   - Seeing the letters shifted right in conceptual diagrams makes some learners accidentally add leading spaces. Remember: **all rows start at column 0** with zero leading spaces.

---

## 6. Quick Revision Summary

- **Anchor the end:** Every row ends at the `n`-th uppercase letter (`'A' + n - 1`).
- **Move the start backward:** Outer loop runs `i = n - 1` down to `0`, giving starting letter `'A' + i`.
- **Walk forward per row:** Inner loop runs `ch = 'A' + i` while `ch < 'A' + n` (strict `<`).
- **Exact formatting:** Print `ch << " "` (including after the last letter) and a newline after each row.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.