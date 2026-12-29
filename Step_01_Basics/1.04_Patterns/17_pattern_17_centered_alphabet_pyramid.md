# Pattern 17: Centered Alphabet Pyramid (Alpha-Hill)

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-17?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01: Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `character-arithmetic`, `symmetry`, `palindromic-pattern`, `breakpoint-logic`

---

## 1. Problem Statement & Constraints

Given an integer `N`, print a **centered alphabet pyramid** containing `N` rows.

Each row forms a **palindromic (symmetric) sequence of uppercase English letters** starting and ending with `'A'`. Preserve the leading spaces required to keep the pyramid centered, print each row on a new line, and do **not** put spaces between adjacent letters.

### Constraints
- `1 <= N <= 26` (ensures peak letters stay strictly within `'A'` to `'Z'`).
- Output must preserve exact leading spaces on every row.
- No extra spaces between letters within a row.

### Sample I/O

#### Example 1
- **Input:** `N = 4`
- **Output:**
```text
   A
  ABA
 ABCBA
ABCDCBA
```
- **Explanation:**
  - Row `0`: `3` leading spaces, then `A`
  - Row `1`: `2` leading spaces, then `ABA`
  - Row `2`: `1` leading space, then `ABCBA`
  - Row `3`: `0` leading spaces, then `ABCDCBA`

#### Example 2
- **Input:** `N = 2`
- **Output:**
```text
 A
ABA
```
- **Explanation:** The top `'A'` sits directly above the middle `'B'` of the second row because row `0` has `1` leading space and row `1` has `0` leading spaces.

---

## 2. Intuition & Pattern Recognition

This pattern combines two classic building blocks:
1. **Centered Pyramid Alignment (from Pattern 7):** Row `i` (0-indexed) has `N - i - 1` leading spaces and `2 * i + 1` total printed characters.
2. **Palindromic Character Sequence:** Instead of printing identical stars, each row climbs alphabetically from `'A'` up to the peak letter `'A' + i`, and then mirrors back down to `'A'`.

![Pattern 17 centered alphabet pyramid symmetry and breakpoint for N = 4](./assets/17_pattern_17_alpha_hill.svg)

```mermaid
flowchart TD
    A["Start: Read N (1 to 26)"] --> B["Outer loop: row i = 0 .. N - 1"]
    B --> C["Print N - i - 1 leading spaces"]
    C --> D["Reset ch = 'A', breakpoint = (2 * i + 1) / 2"]
    D --> E["Inner loop: j = 1 .. 2 * i + 1"]
    E --> F["Print ch"]
    F --> G{"j <= breakpoint?"}
    G -- Yes --> H["ch++ (climb to peak)"]
    G -- No --> I["ch-- (mirror down)"]
    H --> J{"More chars in row?"}
    I --> J
    J -- Yes --> E
    J -- No --> K["Print newline '\\n'"]
    K --> L{"i + 1 < N?"}
    L -- Yes --> B
    L -- No --> M["Done: N^2 letters + N*(N-1)/2 spaces"]
```

### Key Insight: The Breakpoint
For any 0-indexed row `i`:
- Total characters in the row = `2 * i + 1` (always odd: `1, 3, 5, 7, ...`).
- Because the row length is odd, there is **exactly one middle peak letter** with `i` letters on its left and `i` letters on its right.
- Using integer division: `breakpoint = (2 * i + 1) / 2`, which simplifies to `i`.
- While iterating with a 1-indexed counter `j` from `1` to `2 * i + 1`:
  - Print `ch` **first**.
  - If `j <= breakpoint`, we are before (or just leaving) the peak: increment `ch++`.
  - Otherwise (`j > breakpoint`), we have printed the peak and are descending: decrement `ch--`.

> [!IMPORTANT]
> **Why print `ch` before modifying it?**  
> On step `j = breakpoint + 1` (the exact peak position), we print the peak letter `'A' + i` and then hit the `else` branch to step `ch` down to `'A' + i - 1` for the next position.

---

## 3. Approaches

### Approach 1: Split Ascending & Descending Loops (Intuitive)

#### Thought Process
Break each row into three explicit sequential pieces:
1. Print `n - i - 1` leading spaces.
2. Print the ascending half (including the peak): `'A'` to `'A' + i`.
3. Print the descending half (strictly after the peak): `'A' + i - 1` back down to `'A'`.

This avoids any `if/else` branching inside the character loop and is very easy to read during a quick whiteboard session.

#### Step-by-Step Dry Run (`N = 4`)
| Row `i` | Leading Spaces (`n - i - 1`) | Ascending (`'A'` to `'A' + i`) | Descending (`'A' + i - 1` to `'A'`) | Combined Row |
| :---: | :---: | :---: | :---: | :--- |
| `0` | `3` | `A` | *(empty)* | `"   A"` |
| `1` | `2` | `AB` | `A` | `"  ABA"` |
| `2` | `1` | `ABC` | `BA` | `" ABCBA"` |
| `3` | `0` | `ABCD` | `CBA` | `"ABCDCBA"` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    void pattern17(int n) {
        for (int i = 0; i < n; i++) {
            // 1. Leading spaces for centering
            for (int s = 0; s < n - i - 1; s++) {
                cout << " ";
            }

            // 2. Ascending characters including the peak ('A' to 'A' + i)
            for (char ch = 'A'; ch <= 'A' + i; ch++) {
                cout << ch;
            }

            // 3. Descending characters after the peak ('A' + i - 1 down to 'A')
            for (char ch = 'A' + i - 1; ch >= 'A'; ch--) {
                cout << ch;
            }

            cout << "\n";
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern17(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)` — printing `N * (N - 1) / 2` spaces and `1 + 3 + 5 + ... + (2 * N - 1) = N^2` characters.
- **Space Complexity:** `O(1)` — only loop counters are used; output is streamed directly.

---

### Approach 2: Single Letter Loop with Breakpoint (Striver's Optimal Approach)

#### Thought Process
Instead of splitting the characters into two separate loops, unify them into a single loop running `2 * i + 1` times. Track the current letter with `ch = 'A'` and switch direction at `breakpoint = (2 * i + 1) / 2`.

This matches the classic pyramid template (`leading spaces` loop + `2 * i + 1` content loop) used across Striver's pattern series.

#### Step-by-Step Dry Run (`N = 4`)
| Row `i` | Spaces (`n - i - 1`) | `breakpoint` | `j` | Printed `ch` | Condition `j <= breakpoint` | Next `ch` | Row Output |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `3` | `0` | `1` | `A` | `1 <= 0` (F) | `@` (loop ends) | `"   A"` |
| `1` | `2` | `1` | `1` | `A` | `1 <= 1` (T) | `B` | |
| | | | `2` | `B` | `2 <= 1` (F) | `A` | |
| | | | `3` | `A` | `3 <= 1` (F) | `@` (loop ends) | `"  ABA"` |
| `2` | `1` | `2` | `1` | `A` | `1 <= 2` (T) | `B` | |
| | | | `2` | `B` | `2 <= 2` (T) | `C` | |
| | | | `3` | `C` | `3 <= 2` (F) | `B` | |
| | | | `4` | `B` | `4 <= 2` (F) | `A` | |
| | | | `5` | `A` | `5 <= 2` (F) | `@` (loop ends) | `" ABCBA"` |
| `3` | `0` | `3` | `1` | `A` | `1 <= 3` (T) | `B` | |
| | | | `2` | `B` | `2 <= 3` (T) | `C` | |
| | | | `3` | `C` | `3 <= 3` (T) | `D` | |
| | | | `4` | `D` | `4 <= 3` (F) | `C` | |
| | | | `5` | `C` | `5 <= 3` (F) | `B` | |
| | | | `6` | `B` | `6 <= 3` (F) | `A` | |
| | | | `7` | `A` | `7 <= 3` (F) | `@` (loop ends) | `"ABCDCBA"` |

> [!NOTE]
> The trailing `ch--` on the final iteration (`j = 2 * i + 1`) turns `'A'` into `'@'` (ASCII 64), which is harmless because it is never printed and `ch` is reset to `'A'` at the start of the next row.

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the symmetric centered alphabet pyramid.
    void pattern17(int n) {
        // Outer loop: iterate over each row (0-indexed)
        for (int i = 0; i < n; i++) {
            // Step 1: Print leading spaces to center-align the row
            for (int j = 0; j < n - i - 1; j++) {
                cout << " ";
            }

            // Step 2: Initialize starting character and midpoint breakpoint
            char ch = 'A';
            int breakpoint = (2 * i + 1) / 2; // Equals i

            // Step 3: Print 2 * i + 1 symmetric letters
            for (int j = 1; j <= 2 * i + 1; j++) {
                cout << ch;

                // Increment toward the peak, decrement after printing the peak
                if (j <= breakpoint) {
                    ch++;
                } else {
                    ch--;
                }
            }

            // Step 4: Move to the next line
            cout << "\n";
        }
    }
};

int main() {
    int n = 5; // Output adds 5th row: ABCDEDCBA
    Solution sol;
    sol.pattern17(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`
  - Total leading spaces: `sum(N - i - 1)` for `i = 0..N-1` = `N * (N - 1) / 2`.
  - Total letters: `1 + 3 + 5 + ... + (2 * N - 1) = N^2`.
  - Combined work: `N^2 + N * (N - 1) / 2` = `O(N^2)`.
- **Space Complexity:** `O(1)`
  - Only a fixed number of scalar variables (`i`, `j`, `ch`, `breakpoint`).

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :---: | :---: | :--- |
| Approach 1: Split Asc/Desc Loops | `O(N^2)` | `O(1)` | Zero branching inside inner loops; slightly more loops to write |
| Approach 2: Single Loop + Breakpoint | `O(N^2)` | `O(1)` | Matches the standard pyramid template; clean single character loop |

---

## 5. Edge Cases & Interview Pitfalls

1. **Off-by-one on `breakpoint` with 0-based vs 1-based `j`:**
   - If `j` starts at `1` (`1 <= j <= 2 * i + 1`), the condition must be `j <= breakpoint`.
   - If you instead write `j` starting at `0` (`0 <= j < 2 * i + 1`), the condition **must** change to `j < breakpoint`. Mixing them up duplicates the peak or shifts the palindrome!

> [!WARNING]
> **Two classic bugs in the inner loop:**
> ```diff
> - char ch = 'A';                     // Bug: outside outer loop -> row 1 starts at '@'
>   for (int i = 0; i < n; i++) {
> +     char ch = 'A';                 // Reset every row
>       int breakpoint = (2 * i + 1) / 2;
>       for (int j = 0; j < 2 * i + 1; j++) {
>           cout << ch;
> -         if (j <= breakpoint) ch++; // Bug: 0-indexed j needs `<`, not `<=`
> +         if (j < breakpoint) ch++;  // Fixed for 0-indexed j (or keep `<=` with j = 1)
>           else ch--;
>       }
>   }
> ```
2. **Minimum input `N = 1`:**
   - Row `0`: `0` spaces, `breakpoint = 0`, `2 * 0 + 1 = 1` letter -> prints `"A"`. Both approaches handle this cleanly.
3. **Maximum input `N = 26`:**
   - Last row peaks at `'A' + 25 = 'Z'`. If `N > 26`, `ch++` overflows past `'Z'` into ASCII punctuation (`'['`, `'\\'`, `']'`, ...).
4. **Resetting `ch = 'A'` inside the outer loop:**
   - Declaring `char ch = 'A';` *outside* the outer loop is a classic bug — every row would start from `'@'` instead of `'A'`.
5. **Printing trailing spaces:**
   - Do **not** add trailing spaces after the last letter unless explicitly asked. Online judges compare exact line contents.
6. **Using `cout << "\n"` vs `cout << endl`:**
   - Both produce a newline, and `"\n"` avoids flushing the output buffer on every row.

---

## 6. Quick Revision Summary

- **Leading spaces (row `i`):** `n - i - 1`
- **Letters per row (row `i`):** `2 * i + 1` (always odd: `1, 3, 5, ...`)
- **Breakpoint:** `(2 * i + 1) / 2` (equals `i`)
- **Rule inside 1-indexed letter loop:** Print `ch` first; `if (j <= breakpoint) ch++; else ch--;`
- **Complexity:** `O(N^2)` time, `O(1)` auxiliary space.
- **Check:** For `N = 1` outputs `A`; for `N = 26` peaks cleanly at `Z`.