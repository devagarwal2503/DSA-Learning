# Pattern 16: Repeated Letter Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-16?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `character-arithmetic`, `ascii`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a **left-aligned alphabet triangle** consisting of `n` rows.

- The 1st row contains `A` once.
- The 2nd row contains `B` twice.
- The 3rd row contains `C` three times.
- In general, the `k`-th row (1-indexed) contains the `k`-th uppercase English letter repeated `k` times.
- Each row uses the **same letter** throughout.
- Print letters **without spaces** between them.
- Start each row on a **new line**.

### Constraints
- `1 <= n <= 26` (ensures all row letters stay within `'A'` to `'Z'`).

### Sample Input & Output

#### Example 1
**Input:** `n = 4`

**Output:**
```text
A
BB
CCC
DDDD
```
**Explanation:** The four rows print `A` (1 time), `B` (2 times), `C` (3 times), and `D` (4 times). Each row advances to the next uppercase letter and grows one character wider than the previous row.

#### Example 2
**Input:** `n = 2`

**Output:**
```text
A
BB
```
**Explanation:** Row 1 prints `A` once, and row 2 prints `B` twice, producing `BB`.

#### Example 3
**Input:** `n = 5`

**Output:**
```text
A
BB
CCC
DDDD
EEEEE
```

---

## 2. Intuition & Pattern Recognition

This problem is the **character counterpart of Pattern 4 (Repeated Number Triangle)**. Instead of repeating the row number (`1`, `22`, `333`, ...), you repeat the corresponding uppercase letter (`A`, `BB`, `CCC`, ...).

### Core Mental Model: Row Index Drives Everything
For 0-based row index `i` (where `0 <= i < n`), the single variable `i` controls **two independent properties** of the row:

1. **Which character to print:** `ch = 'A' + i`
   - `i = 0` -> `'A' + 0` = `'A'` (ASCII `65`)
   - `i = 1` -> `'A' + 1` = `'B'` (ASCII `66`)
   - `i = 2` -> `'A' + 2` = `'C'` (ASCII `67`)
   - `i = 3` -> `'A' + 3` = `'D'` (ASCII `68`)
2. **How many times to print it:** `i + 1` copies
   - The inner loop runs for `j` in the inclusive range `[0, i]`, which executes exactly `i + 1` times.

```mermaid
flowchart TD
    A["Start: Read n (1 to 26)"] --> B["Outer loop: row i = 0 .. n - 1"]
    B --> C["Compute once per row: char ch = 'A' + i"]
    C --> D["Inner loop: col j = 0 .. i"]
    D --> E["Print ch (same letter for entire row)"]
    E --> F["Print newline '\\n'"]
    F --> G{"i + 1 < n?"}
    G -- Yes --> B
    G -- No --> H["Done: n * (n + 1) / 2 chars printed"]
```

> [!IMPORTANT]
> **Pattern 16 is Pattern 4 with letters:** compute `ch = 'A' + i` **once in the outer loop** before entering the inner loop. Using `j` instead of `i` changes the letter inside each row and turns it into Pattern 14.

### Key Insight: Outer vs. Inner Loop Invariant
Notice **when** the character changes:
- **Within a row:** `ch` stays **constant** across all iterations of the inner loop `j`.
- **Between rows:** `ch` advances by `1` only after the inner loop finishes and a newline is printed.

Because `ch` depends only on the outer loop index `i`, compute it **once before the inner loop** rather than recalculating `'A' + i` on every single character print.

---

## 3. Approaches

> [!NOTE]
> Since the output itself contains `1 + 2 + 3 + ... + N = N * (N + 1) / 2` characters, **every** correct solution must take at least `O(N^2)` time to emit the characters. Below we compare three clean ways to structure the solution and their exact trade-offs.

### Approach 1: Incremental Character State (Nested Loops)

#### Thought Process
Maintain a character variable `ch = 'A'` outside the outer loop. Inside the outer loop, let the inner loop print `ch` exactly `i + 1` times, print a newline, and then increment `ch++` to move to the next letter for the following row.

This avoids explicit `'A' + i` arithmetic, though it introduces mutable loop-carried state (`ch`) that can be slightly easier to misplace (e.g., accidentally incrementing `ch++` inside the inner loop turns Pattern 16 into Pattern 14).

#### Step-by-Step Dry Run (`n = 4`)

| Outer `i` | `ch` before row | Inner `j` values | Printed chars | `ch` after row |
| :---: | :---: | :---: | :---: | :---: |
| `0` | `'A'` | `0` | `A` | `'B'` |
| `1` | `'B'` | `0, 1` | `BB` | `'C'` |
| `2` | `'C'` | `0, 1, 2` | `CCC` | `'D'` |
| `3` | `'D'` | `0, 1, 2, 3` | `DDDD` | `'E'` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the repeated letter triangle using a running character variable.
    void pattern16(int n) {
        char ch = 'A';

        for (int i = 0; i < n; i++) {
            // Print the current letter i + 1 times.
            for (int j = 0; j <= i; j++) {
                cout << ch;
            }
            cout << '\n';

            // Advance to the next letter ONLY after finishing the row.
            ch++;
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern16(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The outer loop runs `N` times and the inner loop runs `1 + 2 + ... + N = N * (N + 1) / 2` times in total.
- **Space Complexity:** `O(1)`. Only fixed scalar variables (`i`, `j`, `ch`) are used.

---

### Approach 2: Optimal Direct Character Formula (Nested Loops)

#### Thought Process
Instead of mutating `ch` across iterations with `ch++`, derive the row's letter directly from the outer loop index: `char ch = 'A' + i`.

Why is this cleaner and preferred (and Striver's canonical solution)?
- Each row is **self-contained**: the letter for row `i` is a pure function of `i`.
- There is no risk of forgetting to increment `ch`, incrementing it in the wrong loop, or carrying stale state if the loop logic is later modified (e.g., printing rows in reverse).
- Printing directly to `cout` avoids allocating any intermediate string buffer, keeping auxiliary space strictly `O(1)`.

#### Step-by-Step Dry Run (`n = 5`)

![Pattern 16 repeated letter triangle dry run for n = 5](./assets/16_pattern_16_repeated_letters.svg)

| Outer `i` | `ch = 'A' + i` | ASCII Code | Inner `j` loop (`j <= i`) | Output Row |
| :---: | :---: | :---: | :---: | :---: |
| `0` | `'A'` | `65` | `0` (1 iter) | `A` |
| `1` | `'B'` | `66` | `0, 1` (2 iters) | `BB` |
| `2` | `'C'` | `67` | `0, 1, 2` (3 iters) | `CCC` |
| `3` | `'D'` | `68` | `0, 1, 2, 3` (4 iters) | `DDDD` |
| `4` | `'E'` | `69` | `0, 1, 2, 3, 4` (5 iters) | `EEEEE` |

Total characters printed: `1 + 2 + 3 + 4 + 5 = 15 = 5 * (5 + 1) / 2`.

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    // Print the repeated letter triangle.
    void pattern16(int n) {
        // Process each row.
        for (int i = 0; i < n; i++) {
            // Choose the letter for the current row.
            char ch = 'A' + i;

            // Print the row's letter i + 1 times.
            for (int j = 0; j <= i; j++) {
                // Print the letter without an extra space.
                cout << ch;
            }

            // Start a new line after completing the row.
            cout << '\n';
        }
    }
};

// Driver code
int main() {
    int N = 5;

    // Create an instance of the Solution class.
    Solution sol;
    sol.pattern16(N);

    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. The rows print `1 + 2 + 3 + ... + N = N * (N + 1) / 2` letters, so the total number of inner loop iterations grows quadratically.
- **Space Complexity:** `O(1)`. Uses a fixed number of variables (`i`, `j`, `ch`) and streams each character directly to stdout without storing the pattern.

---

### Approach 3: Idiomatic C++ `std::string` Row Construction

#### Thought Process
If you are writing production C++ (or want fewer `cout << ch` calls per row), you can construct each row directly using the fill constructor `std::string(count, character)` and print the entire row at once.

While this removes the explicit inner loop from your source code, `std::string(i + 1, ch)` still allocates/fills `i + 1` characters internally, so time complexity remains `O(N^2)`. However, because the temporary string holds up to `N` characters on the final row, auxiliary space becomes `O(N)` instead of `O(1)`.

#### Step-by-Step Dry Run (`n = 4`)

| Outer `i` | `ch = 'A' + i` | `i + 1` | `string(i + 1, ch)` | Output Row |
| :---: | :---: | :---: | :---: | :---: |
| `0` | `'A'` | `1` | `"A"` | `A` |
| `1` | `'B'` | `2` | `"BB"` | `BB` |
| `2` | `'C'` | `3` | `"CCC"` | `CCC` |
| `3` | `'D'` | `4` | `"DDDD"` | `DDDD` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    // Print the repeated letter triangle using std::string fill constructor.
    void pattern16(int n) {
        for (int i = 0; i < n; i++) {
            char ch = 'A' + i;
            // Construct a string with (i + 1) copies of ch and print the whole row.
            cout << string(i + 1, ch) << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern16(n);
    return 0;
}
```

#### Complexity Analysis
- **Time Complexity:** `O(N^2)`. Building and printing strings of length `1, 2, ..., N` totals `N * (N + 1) / 2` character writes.
- **Space Complexity:** `O(N)` auxiliary space for the temporary `std::string` buffer on the last row (length `N`).

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :---: | :---: | :--- |
| **1. Incremental `ch++` (Nested Loops)** | `O(N^2)` | `O(1)` | Simple, avoids `'A' + i` arithmetic; relies on mutable cross-row state (easy to put `ch++` in the wrong loop). |
| **2. Direct `'A' + i` (Nested Loops — Optimal)** | `O(N^2)` | `O(1)` | **Recommended for DSA / interviews.** Pure row formula, zero extra memory, crystal clear intent. |
| **3. `std::string(i + 1, ch)` Construction** | `O(N^2)` | `O(N)` | Concise C++ syntax and fewer stream calls, but uses a temporary buffer of size up to `N`. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Printing `char('A' + j)` instead of `char('A' + i)`:**
   - Using `j` makes the letter change *within* each row, producing **Pattern 14** (`A`, `AB`, `ABC`, `ABCD`) instead of **Pattern 16** (`A`, `BB`, `CCC`, `DDDD`).
2. **Forgetting to store the sum in a `char`:**
   - Writing `cout << 'A' + i;` directly in C++ prints **integers** (`65`, `6666`, `676767`) because `'A' + i` undergoes integer promotion (`char + int -> int`). Always assign `char ch = 'A' + i;` or cast `static_cast<char>('A' + i)`.

> [!WARNING]
> **Two classic C++ bugs on this exact line:**
> ```diff
> - cout << char('A' + j);        // Wrong index -> Pattern 14 (A, AB, ABC)
> - cout << 'A' + i;              // Integer promotion -> prints 65, 6666, 676767
> + char ch = 'A' + i;            // Correct row-constant char (A, BB, CCC)
> + cout << ch;
> ```
3. **Off-by-one loop bound (`j < i` vs. `j <= i`):**
   - With 0-based `i`, writing `j < i` prints `0` characters on row `i = 0` (a blank first line) and stops at `n - 1` characters on the last row. Use `j <= i` so row `i` prints `i + 1` letters.
4. **Adding unintended spaces between letters:**
   - The problem specifies **no spaces** between letters (`BB`, not `B B`). Avoid `cout << ch << ' ';`.
5. **Boundary values of `n`:**
   - `n = 1`: Prints a single line containing `A`.
   - `n = 26`: Prints all 26 rows from `A` through `ZZZZZZZZZZZZZZZZZZZZZZZZZZ`. (Beyond `n = 26`, `'A' + i` overflows past `'Z'` into ASCII punctuation like `'['`, `'\\'`, `']'`.)
6. **Using `endl` vs. `'\n'`:**
   - `endl` flushes the output buffer on every row; `'\n'` avoids unnecessary flushes while producing identical output. (Both are accepted here since `n <= 26`.)
7. **Common FAQ — Why choose `ch` before the inner loop?**
   - Each row needs one fixed letter. Choosing `char ch = 'A' + i;` before the inner loop makes that invariant explicit and lets the inner loop repeat the exact same letter throughout the row.

---

## 6. Quick Revision Summary

- **Pattern identity:** Left-aligned triangle, `n` rows, row `i` (0-indexed) repeats letter `'A' + i` exactly `i + 1` times with no spaces.
- **Outer loop:** `for (int i = 0; i < n; i++)` -> controls row count and selects `char ch = 'A' + i;`.
- **Inner loop:** `for (int j = 0; j <= i; j++)` -> prints `ch` exactly `i + 1` times, followed by `'\n'`.
- **C++ gotcha:** Always assign `'A' + i` to a `char` before printing, otherwise C++ prints ASCII integers (`65`, `66`, ...).
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` total chars) and `O(1)` auxiliary space.
- **Sister patterns:** Pattern 4 (repeats row number instead of letter), Pattern 14 (prints `'A' + j` instead of `'A' + i`).