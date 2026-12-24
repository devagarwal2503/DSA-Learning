# Patterns & Logic Building with Nested Loops

> **Sources:** [Watch on YouTube](https://youtu.be/tNm_NNSB3_w) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/patterns-logic-building-for-beginners-with-easy-and-medium-problems?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.03 Logic Building (Patterns) | **Type:** Mixed (Theory + DSA Problems)  
> **Key Topics:** `patterns`, `nested-loops`, `logic-building`, `symmetry`, `dry-run`  
> **Chapters:** `00:00` Why Patterns | `01:43` 4 Universal Rules | `04:10` P1 & Online Compilers | `14:18` P2 | `17:32` P3 | `19:50` P4 | `21:00` P5 | `23:38` P6 | `24:33` P7 | `31:10` P8 | `34:16` P9 | `35:10` P10 | `39:21` P11 | `42:15` P12 | `46:52` P13 | `48:42` P14 | `50:57` P15 | `53:03` P16 | `54:43` P17 | `59:44` P18 | `01:01:28` P19 | `01:06:37` P20 | `01:12:27` P21 | `01:15:39` P22

---

## 1. Why Pattern Problems Matter & Interview Relevance

### Core Intuition & Why It Matters
Across almost every topic in Data Structures and Algorithms—whether Dynamic Programming, Graphs, Trees, Arrays, or Binary Search—one programming construct appears everywhere: **loops**. If you do not understand how loops behave in depth or cannot improvise with loop boundaries and conditions, solving DSA problems becomes a struggle.

Think of pattern problems like arranging chairs in an auditorium or laying repeating floor tiles: some patterns **repeat** a fixed rule (alternating black and white tiles), while others **grow** row by row (row 1 has 1 chair, row 2 has 2 chairs, row 3 has 3 chairs). Pattern problems make a program's loop decisions visually obvious on the screen, forcing you to answer two foundational questions:
1. **How many times should an action repeat?** (loop bounds)
2. **What should happen each time?** (printed character, space, or state update)

### Deep-Dive Breakdown
1. **Mastering Nested Loops:** Pattern problems force you to separate row control (outer loop) from column control (inner loop) and express column counts as a mathematical function of the current row.
2. **Interview Reality Check:** Top-tier product-based companies generally do **not** ask star/number pattern printing questions directly in interviews (though some service-based companies like TCS may occasionally ask them). Their real value is building rock-solid loop fluency before you start core DSA.

### Common Pitfalls & Misconceptions
- **Skipping patterns because they aren't asked in interviews:** Treating patterns as "too basic" often leads to off-by-one bugs later in 2D matrices, DP tables, and sliding window loops.

---

## 2. The 4 Universal Rules for Printing Any Pattern

### Core Intuition & Why It Matters
Almost every pattern can be solved systematically using **nested loops** (an outer loop and one or more inner loops). Instead of guessing loop bounds by trial and error, you can apply a 4-step framework to derive the exact code for any pattern.

### Deep-Dive Breakdown
```mermaid
flowchart TD
    R1["Rule 1: Outer Loop (i) -> Count Total Rows"] --> R2["Rule 2: Inner Loop (j) -> Connect Columns to Row i and n"]
    R2 --> R3["Rule 3: Print Symbol / Space inside Inner Loop + endl After Row"]
    R3 --> R4{"Rule 4 (Optional): Does Shape Flip?"}
    R4 -- "Repeated Middle Row" --> TWO["Split into Two n-Row Loops (Patterns 9, 19)"]
    R4 -- "Single Middle Peak" --> ONE["Single 2*n - 1 Loop + Symmetry Toggle (Patterns 10, 20)"]
```

![Nested loop sweep and Rule 4 symmetry split](./assets/01_nested_loops_and_symmetry.svg)

> [!IMPORTANT]
> Every complex pattern decomposes into sequential horizontal inner loops (such as `[spaces | stars | spaces]` or `[stars | spaces | stars]`) inside each outer row iteration `i`.

1. **Rule 1 (Outer Loop = Lines):** Count the total number of lines (rows) in the pattern. This determines the outer loop range.
2. **Rule 2 (Inner Loop = Columns connected to Rows):** Focus on what happens in each column of a given row, and find a mathematical relationship connecting the number of columns (or spaces/symbols) to the current row index `i` (and `n`).
3. **Rule 3 (Print inside Inner Loop):** Print whatever character (`*`, number, or space) is required inside the inner loop, and print a newline (`cout << endl;`) right after the inner loop finishes for that row.
4. **Rule 4 (Observe Symmetry — Optional):** For patterns that mirror themselves vertically or horizontally (e.g., half-diamonds, diamonds), identify the line of symmetry where the growth formula flips.

---

## 3. Online Compilers, Test Cases, and Output Formatting

### Core Intuition & Why It Matters
When practicing locally in VS Code, you write `int main()` and test a single input `n`. In online coding platforms (CodeStudio, LeetCode, GFG) and technical assessments, `main()` is hidden on the backend and executes your function against **multiple test cases**.

### Deep-Dive Breakdown
1. **Backend Test Case Driver:** Online judges read an integer `t` (number of test cases) and run a loop `t` times, reading `n` and calling your function each time:
```cpp
int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
        printPattern(n);
    }
    return 0;
}
```
2. **Spacing & Formatting Precision:** Always check whether the judge expects a space between characters (`cout << "* ";`) or no space (`cout << "*";`). Missing or extra spaces will fail sample test cases even when the loop logic is right.

---

## 4. Pattern 1: Rectangular Star Pattern (`N x N`)

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print an `n x n` grid filled with `*`.

- **Sample Input:** `n = 4`
- **Sample Output:**
```text
* * * *
* * * *
* * * *
* * * *
```

### Intuition & Pattern Recognition
- **Rule 1:** There are `n` rows (`i = 0` to `n - 1`).
- **Rule 2:** Every single row (`0, 1, 2, ..., n - 1`) prints `n` stars (`j = 0` to `n - 1`).
- **Rule 3:** Print `"* "` inside the inner loop and `endl` after the inner loop.

### Optimal Approach
**Step-by-Step Dry Run (`n = 4`):**
```text
i = 0: j = 0, 1, 2, 3 -> prints * * * * -> endl
i = 1: j = 0, 1, 2, 3 -> prints * * * * -> endl
i = 2: j = 0, 1, 2, 3 -> prints * * * * -> endl
i = 3: j = 0, 1, 2, 3 -> prints * * * * -> endl
i = 4: loop terminates (4 < 4 is false)
```

```cpp
void print1(int n) {
    // Outer loop: n rows
    for (int i = 0; i < n; i++) {
        // Inner loop: n stars in every row
        for (int j = 0; j < n; j++) {
            cout << "* ";
        }
        // Move to the next line after completing one row
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` (outer loop runs `N` times, inner loop runs `N` times per row).
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- Using the same loop variable `i` for both outer and inner loops causes an infinite loop or premature termination—always use a distinct variable `j` for the inner loop.
- Forgetting `cout << endl;` prints all `N^2` stars on a single line.

---

## 5. Pattern 2: Right-Angled Triangle Star Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a lower-left right-angled triangle of `*` with `n` rows.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
*
* *
* * *
* * * *
* * * * *
```

### Intuition & Pattern Recognition
Using 0-based row indexing (`i = 0` to `n - 1`):
- Row `0` -> `1` star
- Row `1` -> `2` stars
- Row `2` -> `3` stars
- Row `i` -> `i + 1` stars (`j` runs from `0` to `i` inclusive).

### Optimal Approach
**Dry Run (`n = 3`):**
- `i = 0`: `j` runs `0..0` (1 star) -> `*`
- `i = 1`: `j` runs `0..1` (2 stars) -> `* *`
- `i = 2`: `j` runs `0..2` (3 stars) -> `* * *`

```cpp
void print2(int n) {
    for (int i = 0; i < n; i++) {
        // Print (i + 1) stars for 0-indexed row i
        for (int j = 0; j <= i; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` (total prints = `1 + 2 + ... + N = N * (N + 1) / 2`).
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- Using `j < i` instead of `j <= i` leaves row `0` blank and prints one fewer star per row.

---

## 6. Pattern 3: Right-Angled Number Pyramid

### Problem Statement & Constraints
Given `n` (`n >= 1`), print `n` rows where row `i` (1-indexed) prints integers from `1` to `i`.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
1
1 2
1 2 3
1 2 3 4
1 2 3 4 5
```

### Intuition & Pattern Recognition
Switching to 1-based indexing (`i = 1` to `n`) makes the column values match `j` directly: in row `i`, `j` goes from `1` to `i`, and we print `j`.

### Optimal Approach
```cpp
void print3(int n) {
    for (int i = 1; i <= n; i++) {
        // Print numbers from 1 up to the current row number i
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 7. Pattern 4: Right-Angled Number Pyramid II

### Problem Statement & Constraints
Given `n` (`n >= 1`), print `n` rows where row `i` (1-indexed) prints the row number `i`, repeated `i` times.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
1
2 2
3 3 3
4 4 4 4
5 5 5 5 5
```

### Intuition & Pattern Recognition
The grid shape is identical to Pattern 3 (`i` goes `1..n`, `j` goes `1..i`). The only difference is **what** we print inside the inner loop: instead of the column counter `j`, we print the row number `i`.

### Optimal Approach
```cpp
void print4(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            // Print the row number i instead of column number j
            cout << i << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 8. Pattern 5: Inverted Right Pyramid (Stars)

### Problem Statement & Constraints
Given `n` (`n >= 1`), print an inverted right-angled star triangle starting with `n` stars on the first row down to `1` star on the `n`-th row.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
* * * * *
* * * *
* * *
* *
*
```

### Intuition & Pattern Recognition
Using 1-based row indexing (`i = 1` to `n`) for `n = 5`:
- Row `1` -> `5` stars (`5 - 1 + 1`)
- Row `2` -> `4` stars (`5 - 2 + 1`)
- Row `3` -> `3` stars (`5 - 3 + 1`)
- Row `4` -> `2` stars (`5 - 4 + 1`)
- Row `5` -> `1` star (`5 - 5 + 1`)

General formula for stars in 1-indexed row `i`: `n - i + 1`.

### Optimal Approach
```cpp
void print5(int n) {
    for (int i = 1; i <= n; i++) {
        // Number of stars decreases as row i increases: (n - i + 1)
        for (int j = 0; j < n - i + 1; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- If you start `i` from `0` instead of `1`, the formula changes to `n - i` (not `n - i + 1`). Always verify row `0` or row `1` by hand.

---

## 9. Pattern 6: Inverted Numbered Right Pyramid

### Problem Statement & Constraints
Given `n` (`n >= 1`), print `n` rows where row `i` (1-indexed) prints integers from `1` to `n - i + 1`.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
1 2 3 4 5
1 2 3 4
1 2 3
1 2
1
```

### Intuition & Pattern Recognition
Identical count per row as Pattern 5 (`n - i + 1`), except `j` starts at `1` (`j <= n - i + 1`) and we print `j`.

### Optimal Approach
```cpp
void print6(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n - i + 1; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 10. Pattern 7: Star Pyramid (Centered Equilateral Triangle)

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a centered star pyramid of height `n` with `2 * n - 1` maximum width.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
    *
   ***
  *****
 *******
*********
```

### Intuition & Pattern Recognition
Break each row into three sequential parts: `[leading spaces, stars, trailing spaces]`. For `n = 5` using 0-based `i` (`0` to `4`):

```text
Row i | Spaces | Stars | Spaces
------+--------+-------+-------
  0   |   4    |   1   |   4
  1   |   3    |   3   |   3
  2   |   2    |   5   |   2
  3   |   1    |   7   |   1
  4   |   0    |   9   |   0
```

- **Spaces formula:** `n - i - 1`
- **Stars formula:** `2 * i + 1`

### Optimal Approach
Use three sequential inner loops inside the outer row loop.

```cpp
void print7(int n) {
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        // 2. Stars
        for (int j = 0; j < 2 * i + 1; j++) {
            cout << "*";
        }
        // 3. Trailing spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` (each row prints `2 * N - 1` characters).
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- Some online judges strip or forbid trailing spaces after the stars—if a judge fails on whitespace, omit the 3rd (trailing spaces) loop while keeping the leading spaces.

---

## 11. Pattern 8: Inverted Star Pyramid

### Problem Statement & Constraints
Given `n` (`n >= 1`), print an inverted centered star pyramid of height `n`.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
*********
 *******
  *****
   ***
    *
```

### Intuition & Pattern Recognition
Again break each row (`0`-based `i = 0` to `n - 1`) into `[spaces, stars, spaces]`:

```text
Row i | Spaces | Stars | Spaces
------+--------+-------+-------
  0   |   0    |   9   |   0
  1   |   1    |   7   |   1
  2   |   2    |   5   |   2
  3   |   3    |   3   |   3
  4   |   4    |   1   |   4
```

- **Spaces formula:** `i`
- **Stars formula:** `2 * n - (2 * i + 1)`

### Optimal Approach
```cpp
void print8(int n) {
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces
        for (int j = 0; j < i; j++) {
            cout << " ";
        }
        // 2. Stars
        for (int j = 0; j < 2 * n - (2 * i + 1); j++) {
            cout << "*";
        }
        // 3. Trailing spaces
        for (int j = 0; j < i; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 12. Pattern 9: Diamond Star Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a diamond shape formed by an upright pyramid of `n` rows followed directly by an inverted pyramid of `n` rows (`2 * n` rows total).

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
    *
   ***
  *****
 *******
*********
*********
 *******
  *****
   ***
    *
```

### Intuition & Pattern Recognition
This pattern is an exact vertical concatenation of **Pattern 7** (`print7(n)`) and **Pattern 8** (`print8(n)`), where the two middle rows both have `2 * n - 1` stars. Instead of rewriting loops, we compose the two functions.

### Optimal Approach
```cpp
void print9(int n) {
    print7(n);
    print8(n);
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 13. Pattern 10: Half Diamond Star Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a half-diamond of `2 * n - 1` rows where stars grow from `1` to `n` and then shrink back down to `1`.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
*
**
***
****
*****
****
***
**
*
```

### Intuition & Pattern Recognition
Unlike Pattern 9, the middle peak (`5` stars) appears **only once**—we cannot simply stack Pattern 2 and Pattern 5 without adjustment. Here we apply **Rule 4 (Observe Symmetry)**:
- Total rows = `2 * n - 1` (`i = 1` to `2 * n - 1`).
- Line of symmetry is at row `n` (`i = 5`).
- For `i <= n`: `stars = i` (`1, 2, 3, 4, 5`).
- For `i > n`: `stars = 2 * n - i` (for `n = 5`: row `6 -> 4`, row `7 -> 3`, row `8 -> 2`, row `9 -> 1`).

### Optimal Approach
**Dry Run (`n = 5`):**
- `i = 1..5`: `i > 5` is false -> `stars = i` (`1, 2, 3, 4, 5`).
- `i = 6`: `6 > 5` is true -> `stars = 10 - 6 = 4`.
- `i = 9`: `9 > 5` is true -> `stars = 10 - 9 = 1`.

```cpp
void print10(int n) {
    for (int i = 1; i <= 2 * n - 1; i++) {
        int stars = i;
        // Flip star count after passing the symmetry row n
        if (i > n) stars = 2 * n - i;
        for (int j = 1; j <= stars; j++) {
            cout << "*";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 14. Pattern 11: Binary Number Triangle Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a right-angled triangle of `n` rows filled with alternating `1`s and `0`s.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
1
0 1
1 0 1
0 1 0 1
1 0 1 0 1
```

### Intuition & Pattern Recognition
Observing the first column down the rows, the starting digit depends strictly on row parity:
- Under **0-based** indexing (`i = 0, 1, 2, ...`): **even** rows (`i = 0, 2, 4, ...`) start with `1`, and **odd** rows (`i = 1, 3, ...`) start with `0`. *(If using 1-based row numbers `1, 2, 3, ...`, the rule flips: odd rows start with `1`, even rows start with `0`.)*
- Within any row, every subsequent column **flips** the previous bit (`1 -> 0` and `0 -> 1`), computed cleanly in arithmetic as `start = 1 - start`.

### Optimal Approach: Row-Parity Initialization with Bit Flipping
- **Thought Process:**
  1. Run the outer loop `i` from `0` to `n - 1`.
  2. Initialize `start = 1` if `i % 2 == 0`, else `start = 0`.
  3. Run the inner loop `j` from `0` to `i` (inclusive) to print `i + 1` elements in row `i`.
  4. Print `start` and toggle it via `start = 1 - start` after each print.
- **Step-by-Step Dry Run (`n = 5`):**

```text
i = 0 (even) -> start = 1 | j = 0: prints 1 (flips to 0)
i = 1 (odd)  -> start = 0 | j = 0: prints 0 (flips to 1), j = 1: prints 1 (flips to 0)
i = 2 (even) -> start = 1 | j = 0..2: prints 1 0 1
i = 3 (odd)  -> start = 0 | j = 0..3: prints 0 1 0 1
i = 4 (even) -> start = 1 | j = 0..4: prints 1 0 1 0 1
```

- **Clean Commented C++ Code:**

```cpp
void print11(int n) {
    int start = 1;
    for (int i = 0; i < n; i++) {
        // 0-based: even rows start with 1, odd rows start with 0
        if (i % 2 == 0) start = 1;
        else start = 0;

        for (int j = 0; j <= i; j++) {
            cout << start << " "; // Omit << " " if judge expects contiguous digits
            // Flip between 1 and 0
            start = 1 - start;
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — the inner loop runs `1 + 2 + ... + N = N * (N + 1) / 2` times.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Off-by-one inner loop bound (`j < i` vs `j <= i`):** Using `j < i` skips row `0` completely (printing nothing on the first line) and prints one fewer character per row. Always use `j <= i` for 0-indexed right-angled triangles.

---

## 15. Pattern 12: Number Crown

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print a symmetric number crown of `n` rows where each row `i` (`1`-indexed) prints numbers `1` to `i`, followed by spaces, followed by `i` down to `1`.

- **Sample Input:** `n = 4`
- **Sample Output:**
```text
1      1
12    21
123  321
12344321
```

### Intuition & Pattern Recognition
This pattern mirrors the three-part horizontal structure `[numbers | spaces | numbers]`, similar to Pattern 7's `[spaces | stars | spaces]`. Counting the components per row for `n = 4`:

```text
Row (i) | Left Numbers | Spaces | Right Numbers
   1    |     1        |   6    |     1
   2    |     12       |   4    |     21
   3    |     123      |   2    |     321
   4    |     1234     |   0    |     4321
```

- **Outer loop:** `1` to `n`.
- **Spaces formula:** Starts at `2 * (n - 1)` (e.g., `6` when `n = 4`) and decreases by `2` after each row (`space -= 2`).
- **Left numbers:** `1` up to `i`.
- **Right numbers:** `i` down to `1`.

### Optimal Approach: Three Sequential Inner Loops
- **Thought Process:**
  1. Initialize `space = 2 * (n - 1)` before the outer loop.
  2. For each row `i` from `1` to `n`:
     - Print increasing numbers `1` to `i`.
     - Print `space` spaces.
     - Print decreasing numbers `i` down to `1`.
  3. Print `endl` and decrement `space -= 2`.
- **Step-by-Step Dry Run (`n = 4`):**
  - `i = 1, space = 6`: prints `1`, then 6 spaces, then `1`. `space` becomes `4`.
  - `i = 2, space = 4`: prints `12`, then 4 spaces, then `21`. `space` becomes `2`.
  - `i = 3, space = 2`: prints `123`, then 2 spaces, then `321`. `space` becomes `0`.
  - `i = 4, space = 0`: prints `1234`, then 0 spaces, then `4321`. `space` becomes `-2`.
- **Clean Commented C++ Code:**

```cpp
void print12(int n) {
    int space = 2 * (n - 1);
    for (int i = 1; i <= n; i++) {
        // 1. Left numbers: 1 to i
        for (int j = 1; j <= i; j++) {
            cout << j;
        }

        // 2. Middle spaces
        for (int j = 1; j <= space; j++) {
            cout << " ";
        }

        // 3. Right numbers: i down to 1
        for (int j = i; j >= 1; j--) {
            cout << j;
        }

        cout << endl;
        space -= 2;
    }
}
```

- **Time Complexity:** `O(N^2)` — each row prints `2 * N` characters in total across numbers and spaces.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Initializing `space` with a hardcoded constant:** Always compute `2 * (n - 1)` dynamically rather than hardcoding `6` (for `n = 4`) so the function works for any `n`.
- **Right-side loop termination:** Ensure the decrementing loop checks `j >= 1` (not `j >= 0`).

---

## 16. Pattern 13: Increasing Number Triangle

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print a right-angled triangle of `n` rows filled with consecutive natural numbers starting from `1`.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
1 
2 3 
4 5 6 
7 8 9 10 
11 12 13 14 15 
```

### Intuition & Pattern Recognition
Row `i` (`1`-indexed) contains `i` numbers. Unlike earlier number triangles where each row restarted from `1`, the value continues incrementing across rows. A single persistent counter `num = 1` declared outside the outer loop handles this seamlessly.

### Optimal Approach: Persistent Counter in Right-Angled Triangle
- **Thought Process:**
  1. Declare `int num = 1;` before the outer loop.
  2. Run `i` from `1` to `n` and `j` from `1` to `i`.
  3. Print `num` followed by a space, then execute `num = num + 1;`.
- **Step-by-Step Dry Run (`n = 3`):**
  - `i = 1`: `j = 1` prints `1 ` (`num` -> `2`).
  - `i = 2`: `j = 1..2` prints `2 3 ` (`num` -> `4`).
  - `i = 3`: `j = 1..3` prints `4 5 6 ` (`num` -> `7`).
- **Clean Commented C++ Code:**

```cpp
void print13(int n) {
    int num = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << num << " ";
            num = num + 1;
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Resetting `num` inside the outer loop:** If `int num = 1;` is placed inside the outer `for` loop, every row will restart at `1` (reproducing Pattern 3 instead of Pattern 13).

---

## 17. Pattern 14: Increasing Letter Triangle

### Problem Statement & Constraints
Given an integer `n` (`1 <= n <= 26`), print a right-angled triangle of `n` rows where row `i` (`0`-indexed) prints uppercase English letters starting from `'A'` up to `'A' + i`.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
A 
A B 
A B C 
A B C D 
A B C D E 
```

### Intuition & Pattern Recognition
Characters in C++ are stored as **ASCII** integer values (`'A'` is `65`, `'B'` is `66`, `'C'` is `67`, etc.). Therefore, we can loop directly over a `char` variable `ch` starting at `'A'` and ending at `'A' + i`.
- When `i = 0`: `'A' + 0` is `'A'` -> loops `'A'` to `'A'`.
- When `i = 2`: `'A' + 2` is `'C'` -> loops `'A'` to `'C'`.

### Optimal Approach: Direct Character Looping via ASCII Arithmetic
- **Thought Process:**
  1. Outer loop `i` from `0` to `n - 1`.
  2. Inner loop `char ch = 'A'; ch <= 'A' + i; ch++`.
  3. Print `ch` (with a trailing space) and `endl` after each row.
- **Step-by-Step Dry Run (`n = 3`):**
  - `i = 0`: `ch` runs `'A'` to `'A'` -> `A`
  - `i = 1`: `ch` runs `'A'` to `'B'` -> `A B`
  - `i = 2`: `ch` runs `'A'` to `'C'` -> `A B C`
- **Clean Commented C++ Code:**

```cpp
void print14(int n) {
    for (int i = 0; i < n; i++) {
        // Loop directly over characters using ASCII offsets
        for (char ch = 'A'; ch <= 'A' + i; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Overflowing past `'Z'`:** For `1 <= n <= 26`, `'A' + i` stays within uppercase `'A'..'Z'`.

---

## 18. Pattern 15: Reverse Letter Triangle

### Problem Statement & Constraints
Given an integer `n` (`1 <= n <= 26`), print an inverted right-angled triangle of `n` rows starting from `'A'` up to `'A' + (n - i - 1)` on row `i` (`0`-indexed).

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
A B C D E 
A B C D 
A B C 
A B 
A 
```

### Intuition & Pattern Recognition
In row `0` (for `n = 5`), we print `5` characters (`A` to `E`), which corresponds to `'A' + 4`, **not** `'A' + 5`. In general, the last character on 0-indexed row `i` is `'A' + (n - i - 1)`.

### Optimal Approach: Shrinking ASCII Upper Bound
- **Thought Process:**
  1. Outer loop `i` from `0` to `n - 1`.
  2. Inner loop `char ch = 'A'; ch <= 'A' + (n - i - 1); ch++`.
- **Step-by-Step Dry Run (`n = 5`):**
  - `i = 0`: `'A' + (5 - 0 - 1) = 'A' + 4 = 'E'` -> `A B C D E`
  - `i = 1`: `'A' + (5 - 1 - 1) = 'A' + 3 = 'D'` -> `A B C D`
  - `i = 4`: `'A' + (5 - 4 - 1) = 'A' + 0 = 'A'` -> `A`
- **Clean Commented C++ Code:**

```cpp
void print15(int n) {
    for (int i = 0; i < n; i++) {
        for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Using `'A' + (n - i)` instead of `'A' + (n - i - 1)`:** Because `'A'` itself is counted as the 1st character (`'A' + 0`), adding `n - i` prints `n - i + 1` characters (starting at `A B C D E F` for `n = 5`).

---

## 19. Pattern 16: Alpha-Ramp

### Problem Statement & Constraints
Given an integer `n` (`1 <= n <= 26`), print a right-angled triangle of `n` rows where row `i` (`0`-indexed) repeats the character `'A' + i` a total of `i + 1` times.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
A 
B B 
C C C 
D D D D 
E E E E E 
```

### Intuition & Pattern Recognition
Every element in a single row is identical and depends solely on the row index `i`: `char ch = 'A' + i;`. The inner loop simply repeats `i + 1` times (`j = 0` to `j <= i`).

### Optimal Approach: Row-Fixed Character Repetition
- **Thought Process:**
  1. Loop `i` from `0` to `n - 1`.
  2. Compute `char ch = 'A' + i;`.
  3. Loop `j` from `0` to `i` (inclusive) and print `ch`.
- **Step-by-Step Dry Run (`n = 3`):**
  - `i = 0`: `ch = 'A'`, `j = 0` -> `A`
  - `i = 1`: `ch = 'B'`, `j = 0..1` -> `B B`
  - `i = 2`: `ch = 'C'`, `j = 0..2` -> `C C C`
- **Clean Commented C++ Code:**

```cpp
void print16(int n) {
    for (int i = 0; i < n; i++) {
        char ch = 'A' + i;
        for (int j = 0; j <= i; j++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Using `j < i` instead of `j <= i`:** As demonstrated in the lecture's live run, `j < i` omits `'A'` on row `0` and prints one fewer character on every row.

---

## 20. Pattern 17: Alpha-Hill

### Problem Statement & Constraints
Given an integer `n` (`1 <= n <= 26`), print a centered palindromic alphabet pyramid of `n` rows.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
    A    
   ABA   
  ABCBA  
 ABCDCBA 
ABCDEDCBA
```

### Intuition & Pattern Recognition
This shares the exact `[spaces | characters | spaces]` frame of Pattern 7:
- Leading/trailing spaces per row: `n - i - 1`.
- Total characters in row `i`: `2 * i + 1`.
- **Symmetry Breakpoint:** Characters start at `'A'`, increment (`ch++`) up to the midpoint, and then decrement (`ch--`) back down to `'A'`. Using `1`-based indexing `j = 1` to `2 * i + 1`, the midpoint is `breakpoint = (2 * i + 1) / 2`. For `i = 2` (`5` characters), `breakpoint = 5 / 2 = 2`:
  - `j = 1`: prints `A`, `1 <= 2` -> `ch` becomes `B`
  - `j = 2`: prints `B`, `2 <= 2` -> `ch` becomes `C`
  - `j = 3`: prints `C`, `3 > 2` -> `ch` becomes `B`
  - `j = 4`: prints `B`, `4 > 2` -> `ch` becomes `A`
  - `j = 5`: prints `A`, `5 > 2` -> `ch` becomes `@` (loop ends)

### Optimal Approach: Pyramid Frame with Breakpoint Toggle
- **Thought Process:**
  1. Outer loop `i` from `0` to `n - 1`.
  2. Print `n - i - 1` spaces.
  3. Set `char ch = 'A';` and `int breakpoint = (2 * i + 1) / 2;`.
  4. Loop `j` from `1` to `2 * i + 1`: print `ch`, then if `j <= breakpoint` do `ch++`, else `ch--`.
  5. Print `n - i - 1` spaces and `endl`.
- **Clean Commented C++ Code:**

```cpp
void print17(int n) {
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }

        // 2. Palindromic characters
        char ch = 'A';
        int breakpoint = (2 * i + 1) / 2;
        for (int j = 1; j <= 2 * i + 1; j++) {
            cout << ch;
            if (j <= breakpoint) ch++;
            else ch--;
        }

        // 3. Trailing spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Mixing `0`-based `j` with `breakpoint = (2 * i + 1) / 2`:** Using `1`-based `j = 1` to `2 * i + 1` makes `j <= breakpoint` align cleanly with the exact number of increments needed before the peak.

---

## 21. Pattern 18: Alpha-Triangle

### Problem Statement & Constraints
Given an integer `n` (`1 <= n <= 26`), print a right-angled triangle where each row ends at the `n`-th uppercase letter (`'A' + n - 1`, i.e., `'E'` for `n = 5`) and starts one letter earlier per row.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
E 
D E 
C D E 
B C D E 
A B C D E 
```

### Intuition & Pattern Recognition
On 0-indexed row `i` (with `endChar = 'A' + n - 1`, which is `'E'` when `n = 5`):
- `i = 0`: prints `'E'` to `'E'` (`endChar - 0` to `endChar`)
- `i = 1`: prints `'D'` to `'E'` (`endChar - 1` to `endChar`)
- `i = 2`: prints `'C'` to `'E'` (`endChar - 2` to `endChar`)

In the lecture demo for `n = 5`, Striver writes `'E'` directly; computing `char endChar = 'A' + n - 1;` generalizes the loop to any valid `n`.

### Optimal Approach: Reverse-Offset Character Start
- **Thought Process:**
  1. Compute `char endChar = 'A' + n - 1;`.
  2. Outer loop `i` from `0` to `n - 1`.
  3. Inner loop `char ch = endChar - i; ch <= endChar; ch++`.
- **Step-by-Step Dry Run (`n = 5`, `endChar = 'E'`):**
  - `i = 0`: `ch` runs `'E'` to `'E'` -> `E`
  - `i = 1`: `ch` runs `'D'` to `'E'` -> `D E`
  - `i = 4`: `ch` runs `'A'` to `'E'` -> `A B C D E`
- **Clean Commented C++ Code:**

```cpp
void print18(int n) {
    char endChar = 'A' + n - 1; // 'E' when n = 5
    for (int i = 0; i < n; i++) {
        for (char ch = endChar - i; ch <= endChar; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Hardcoding `'E'`:** Hardcoding `'E' - i` to `'E'` works only for `n = 5` and produces wrong letters (e.g., `E`, `D E`, `C D E` instead of `C`, `B C`, `A B C`) for any other `n`. Use `'A' + n - 1` for general `1 <= n <= 26`.

```diff
- for (char ch = 'E' - i; ch <= 'E'; ch++) { // Breaks when n != 5
+ char endChar = 'A' + n - 1;
+ for (char ch = endChar - i; ch <= endChar; ch++) {
```

---

## 22. Pattern 19: Symmetric-Void Pattern

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print a `2 * n`-row symmetric hollow diamond inside a solid star rectangle.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
**********
****  ****
***    ***
**      **
*        *
*        *
**      **
***    ***
****  ****
**********
```

### Intuition & Pattern Recognition
Because the middle two rows (`*        *`) are identical, the figure splits cleanly into **two symmetric halves** of `n` rows each, where every row follows `[stars | spaces | stars]`:
- **Top Half (`i = 0` to `n - 1`):**
  - Stars: `n - i` (`5, 4, 3, 2, 1`)
  - Spaces (`iniS`): starts at `0`, increases by `2` each row (`0, 2, 4, 6, 8`)
- **Bottom Half (`i = 1` to `n`):**
  - Stars: `i` (`1, 2, 3, 4, 5`)
  - Spaces (`iniS`): starts at `2 * n - 2` (`8` for `n = 5`), decreases by `2` each row (`8, 6, 4, 2, 0`)

### Optimal Approach: Two Symmetric `n`-Row Halves
- **Thought Process:**
  1. Initialize `iniS = 0` and run top half (`i = 0` to `n - 1`): print `n - i` stars, `iniS` spaces, `n - i` stars, then `iniS += 2`.
  2. Re-initialize `iniS = 2 * n - 2` and run bottom half (`i = 1` to `n`): print `i` stars, `iniS` spaces, `i` stars, then `iniS -= 2`.
- **Clean Commented C++ Code:**

```cpp
void print19(int n) {
    // Top half
    int iniS = 0;
    for (int i = 0; i < n; i++) {
        // Stars
        for (int j = 1; j <= n - i; j++) {
            cout << "*";
        }
        // Spaces
        for (int j = 0; j < iniS; j++) {
            cout << " ";
        }
        // Stars
        for (int j = 1; j <= n - i; j++) {
            cout << "*";
        }
        iniS += 2;
        cout << endl;
    }

    // Bottom half
    iniS = 2 * n - 2;
    for (int i = 1; i <= n; i++) {
        // Stars
        for (int j = 1; j <= i; j++) {
            cout << "*";
        }
        // Spaces
        for (int j = 0; j < iniS; j++) {
            cout << " ";
        }
        // Stars
        for (int j = 1; j <= i; j++) {
            cout << "*";
        }
        iniS -= 2;
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — `2 * N` rows, each printing `2 * N` characters.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Hardcoding `iniS = 8` for the bottom half:** As corrected on-screen in the lecture, `iniS` must be `2 * n - 2` (not `8`) so it generalizes beyond `n = 5`.

---

## 23. Pattern 20: Symmetric-Butterfly Pattern

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print a `2 * n - 1`-row butterfly star pattern.

- **Sample Input:** `n = 5`
- **Sample Output:**
```text
*        *
**      **
***    ***
****  ****
**********
****  ****
***    ***
**      **
*        *
```

### Intuition & Pattern Recognition
Unlike Pattern 19, the middle solid row (`**********`) appears **only once**, so there are `2 * n - 1` rows total (`i = 1` to `2 * n - 1`). Just like Pattern 10:
- **Stars per side:** `stars = i` for `i <= n`, and `stars = 2 * n - i` once `i > n`.
- **Spaces in the middle:** Starts at `spaces = 2 * n - 2` (`8` for `n = 5`). After printing row `i`, if `i < n` we decrease `spaces -= 2`, otherwise (`i >= n`) we increase `spaces += 2`.

### Optimal Approach: Single `(2 * n - 1)`-Row Loop with Dynamic Stars & Spaces
- **Thought Process:**
  1. Initialize `int spaces = 2 * n - 2;`.
  2. Loop `i` from `1` to `2 * n - 1`:
     - Set `stars = i; if (i > n) stars = 2 * n - i;`.
     - Print `stars` stars, `spaces` spaces, and `stars` stars.
     - Print `endl`.
     - Update `if (i < n) spaces -= 2; else spaces += 2;`.
- **Step-by-Step Dry Run (`n = 3`, `5` rows):**
  - `i = 1`: `stars = 1, spaces = 4` -> `*    *` (`spaces` -> `2`)
  - `i = 2`: `stars = 2, spaces = 2` -> `**  **` (`spaces` -> `0`)
  - `i = 3`: `stars = 3, spaces = 0` -> `******` (`i < 3` is false, `spaces` -> `2`)
  - `i = 4`: `stars = 6 - 4 = 2, spaces = 2` -> `**  **` (`spaces` -> `4`)
  - `i = 5`: `stars = 6 - 5 = 1, spaces = 4` -> `*    *` (`spaces` -> `6`)
- **Clean Commented C++ Code:**

```cpp
void print20(int n) {
    int spaces = 2 * n - 2;
    for (int i = 1; i <= 2 * n - 1; i++) {
        int stars = i;
        if (i > n) stars = 2 * n - i;

        // Left stars
        for (int j = 1; j <= stars; j++) {
            cout << "*";
        }
        // Middle spaces
        for (int j = 1; j <= spaces; j++) {
            cout << " ";
        }
        // Right stars
        for (int j = 1; j <= stars; j++) {
            cout << "*";
        }

        cout << endl;
        if (i < n) spaces -= 2;
        else spaces += 2;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Inverting `spaces -= 2` and `spaces += 2`:** As seen in the lecture's live dry run, putting `spaces += 2` for `i < n` causes the gap to grow instead of shrink, producing a diamond-like void in the wrong direction.
- **Using `i <= n` instead of `i < n` for space update:** On row `i == n` (`spaces == 0`), we need `spaces` to become `2` for row `n + 1`, so `i < n` must be strict.

---

## 24. Pattern 21: Hollow Square Pattern

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print an `n x n` hollow square of stars where only the outer boundary is filled with `*` and the interior is filled with spaces.

- **Sample Input:** `n = 4`
- **Sample Output:**
```text
****
*  *
*  *
****
```

### Intuition & Pattern Recognition
Think of the `n x n` output as a 2D grid with `0`-indexed coordinates `(i, j)` where `0 <= i, j <= n - 1`. A cell lies on the **boundary** if and only if at least one of these four conditions holds:
- Top border: `i == 0`
- Left border: `j == 0`
- Bottom border: `i == n - 1`
- Right border: `j == n - 1`

All other interior cells print a space `" "`.

### Optimal Approach: Boundary Condition Check in `n x n` Grid
- **Thought Process:**
  1. Run `i` from `0` to `n - 1` and `j` from `0` to `n - 1`.
  2. If `i == 0 || j == 0 || i == n - 1 || j == n - 1`, print `"*"`; else print `" "`.
  3. Print `endl` after each row.
- **Step-by-Step Dry Run (`n = 4`):**

```text
    j=0 j=1 j=2 j=3
i=0  *   *   *   *    (i == 0 -> all *)
i=1  *           *    (j == 0 or j == 3 -> *, else space)
i=2  *           *    (j == 0 or j == 3 -> *, else space)
i=3  *   *   *   *    (i == 3 -> all *)
```

- **Clean Commented C++ Code:**

```cpp
void print21(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 || j == 0 || i == n - 1 || j == n - 1) {
                cout << "*";
            } else {
                cout << " ";
            }
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Printing `endl` inside `else` or omitting the `else` space:** Every interior position `(i, j)` must explicitly print `" "` (not nothing, and not `endl`); otherwise the right border collapses inward against the left border.
- **Minimum Input (`n = 1`):** `i == 0` and `j == 0` both hold for the single cell `(0, 0)`, correctly printing `*`.

---

## 25. Pattern 22: Concentric Square Number Pattern

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print a `(2 * n - 1) x (2 * n - 1)` square matrix of concentric rings where the outermost border has value `n`, the next inner ring has value `n - 1`, and so on down to `1` at the center.

- **Sample Input:** `n = 4`
- **Sample Output:**
```text
4444444
4333334
4322234
4321234
4322234
4333334
4444444
```

### Intuition & Pattern Recognition
At first glance, printing concentric layers of numbers directly looks awkward without a 2D array. The key insight is to **subtract every cell's target value from `n`** (`newCell = n - targetCell`):

```text
Target Matrix (n = 4)         Transformed Matrix (n - target)
4 4 4 4 4 4 4                 0 0 0 0 0 0 0
4 3 3 3 3 3 4                 0 1 1 1 1 1 0
4 3 2 2 2 3 4   -- (4 - x) -> 0 1 2 2 2 1 0
4 3 2 1 2 3 4                 0 1 2 3 2 1 0
4 3 2 2 2 3 4                 0 1 2 2 2 1 0
4 3 3 3 3 3 4                 0 1 1 1 1 1 0
4 4 4 4 4 4 4                 0 0 0 0 0 0 0
```

In this transformed matrix, every cell `(i, j)` in the `(2 * n - 1) x (2 * n - 1)` grid stores its **minimum distance to any of the four borders** (`top`, `left`, `right`, `down`). Once we compute `minDist`, we reverse the transformation via `n - minDist` to obtain the original value to print.

![Pattern 22 concentric ring distance calculation for n=4](./assets/01_pattern22_concentric_rings.svg)

### Optimal Approach: Direct Coordinate Distance Formula
- **Thought Process:**
  1. Iterate `i` from `0` to `2 * n - 2` (rows) and `j` from `0` to `2 * n - 2` (columns).
  2. For each `(i, j)`, compute the four boundary distances:
     - `top = i`
     - `left = j`
     - `right = (2 * n - 2) - j`
     - `down = (2 * n - 2) - i`
  3. Because C++'s two-argument `std::min(a, b)` accepts two values, nest two calls: `min(min(top, down), min(left, right))` (or use `min({top, down, left, right})`).
  4. Print `n - minDist` (or with a space if required by the judge) and emit `endl` after each row.

- **Step-by-Step Dry Run (`n = 4`):**
  Grid size = `2 * 4 - 1 = 7` (`0` to `6`), last index = `2 * 4 - 2 = 6`.

  | Row `i` | Col `j` | `top = i` | `left = j` | `right = 6 - j` | `down = 6 - i` | `minDist` | Printed `n - minDist` |
  | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
  | `0` | `0` | `0` | `0` | `6` | `6` | `0` | `4 - 0 = 4` |
  | `1` | `3` | `1` | `3` | `3` | `5` | `1` | `4 - 1 = 3` |
  | `2` | `4` | `2` | `4` | `2` | `4` | `2` | `4 - 2 = 2` |
  | `3` | `3` | `3` | `3` | `3` | `3` | `3` | `4 - 3 = 1` |
  | `5` | `1` | `5` | `1` | `5` | `1` | `1` | `4 - 1 = 3` |

- **Clean Commented C++ Code:**

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

void print22(int n) {
    // Outer loop for (2*n - 1) rows
    for (int i = 0; i < 2 * n - 1; i++) {
        // Inner loop for (2*n - 1) columns
        for (int j = 0; j < 2 * n - 1; j++) {
            int top = i;
            int left = j;
            int right = (2 * n - 2) - j;
            int down = (2 * n - 2) - i;

            // Find minimum distance to any boundary and subtract from n
            int minDist = min(min(top, down), min(left, right));
            cout << (n - minDist);
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — specifically `(2 * N - 1)^2` iterations, which simplifies to `O(N^2)`.
- **Space Complexity:** `O(1)` auxiliary space — only four integer variables (`top`, `left`, `right`, `down`) are computed per cell; no 2D matrix is allocated.

### Edge Cases & Interview Pitfalls
- **Off-by-One on `right` and `down`:** Since 0-based indexing on a `(2 * n - 1)` grid ends at index `(2 * n - 1) - 1 = 2 * n - 2`, writing `(2 * n - 1) - j` instead of `(2 * n - 2) - j` shifts the symmetry by `1` and breaks the right and bottom borders.

> [!WARNING]
> **Last Index Off-by-One Fix (`2 * n - 2`, not `2 * n - 1`):**
> ```diff
> - int right = (2 * n - 1) - j;
> - int down = (2 * n - 1) - i;
> + int right = (2 * n - 2) - j;
> + int down = (2 * n - 2) - i;
> ```
- **`std::min` Argument Count:** Calling `min(top, down, left, right)` directly causes a compilation error in C++. Use nested `min(min(top, down), min(left, right))` or initializer-list syntax `min({top, down, left, right})`.
- **Minimum Input (`n = 1`):** `2 * 1 - 1 = 1` iteration (`i = 0, j = 0`), `top = left = right = down = 0`, prints `1`.

---

## Overall Complexity Comparison

| Pattern / Category | Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- | :--- |
| Basic Grids & Triangles (Patterns 1–6, 11, 13–16, 18) | Nested Loops (`i`, `j`) | `O(N^2)` | `O(1)` | Optimal; `N^2` or `N * (N + 1) / 2` cells must be printed |
| Centered Pyramids & Alpha-Hill (Patterns 7–9, 17) | Sequential Inner Loops (`spaces`, `symbols`, `spaces`) | `O(N^2)` | `O(1)` | Clean separation of leading spaces and centered symbols |
| Symmetric Diamonds, Crowns & Butterflies (Patterns 10, 12, 19, 20) | Symmetry Split / Dynamic `spaces` Counter | `O(N^2)` | `O(1)` | Single-pass row printing without allocating buffers |
| Hollow Square (Pattern 21) | Coordinate Boundary Check | `O(N^2)` | `O(1)` | Prints `*` on borders and `" "` inside in `O(1)` per cell |
| Concentric Square (Pattern 22 — Matrix) | 2D Matrix Allocation + Layer Filling | `O(N^2)` | `O(N^2)` | Easy to visualize, but wastes `O(N^2)` auxiliary memory |
| Concentric Square (Pattern 22 — Formula) | Direct Boundary-Distance Formula | `O(N^2)` | `O(1)` | Optimal space; computes each cell's value on the fly in `O(1)` per cell |

---

## Common Pitfalls & Edge Cases
- **Reusing the Outer Loop Variable:** Using `i` instead of `j` in the inner loop corrupts the row counter and causes infinite loops or early termination.
- **0-Based vs 1-Based Formula Drift:** Switching between `i = 0..n-1` and `i = 1..n` shifts boundary formulas (`n - i` vs `n - i + 1`, `j <= i` vs `j < i`, and row-parity checks in Pattern 11). Always test row `0` (or `1`) and the last row by hand.
- **Hardcoding Constants Instead of `n`:** Hardcoding `space = 6`, `iniS = 8`, or `'E'` only works for one sample size (`n = 4` or `n = 5`). Express initial spaces (`2 * (n - 1)`, `2 * n - 2`) and ending letters (`'A' + n - 1`) in terms of `n`.
- **Judge Whitespace Sensitivity:** Check whether the platform expects spaces between characters (`"* "` vs `"*"`) or forbids trailing spaces after centered pyramids.
- **Grid Size vs Last Index (Pattern 22):** A grid of size `2 * n - 1` has indices `0` through `2 * n - 2`. Subtract `i` and `j` from `2 * n - 2` (not `2 * n - 1`), and remember to print `n - minDist` rather than `minDist`.

---

## Quick Revision Summary
- **4 Universal Rules:** (1) Outer loop = number of lines/rows; (2) Inner loop = columns expressed in terms of row `i` and `n`; (3) Print inside inner loop + `endl` after inner loop; (4) Observe symmetry when growth reverses mid-pattern.
- **Multi-Segment Rows:** Complex rows (pyramids, crowns, voids, butterflies) decompose cleanly into sequential inner loops such as `[spaces | symbols | spaces]` or `[stars | spaces | stars]`.
- **Symmetry Handling:** Concatenated shapes with a repeated middle row (Patterns 9, 19) split into two loops/functions; shapes with a single middle peak row (Patterns 10, 20) use one `2 * n - 1` outer loop with a symmetry branch at `i > n` / `i < n`.
- **ASCII & State Tricks:** Loop directly over `char` (`'A' + i`) for alphabet patterns, toggle binary parity with `start = 1 - start`, and use a persistent counter outside the outer loop for continuous number sequences.
- **Concentric Matrix Trick (Pattern 22):** Subtract values from `n` to reveal the distance-to-nearest-border grid, then print `n - min(min(i, 2*n - 2 - i), min(j, 2*n - 2 - j))` in `O(1)` auxiliary space.

**Self-Test Q&A:**
1. **When should you split a symmetric pattern into two separate `n`-row loops vs one `(2 * n - 1)`-row loop with an `if (i > n)` branch?**
   <details><summary>Answer</summary>Split into two <code>n</code>-row loops (or compose two functions) when the middle peak row appears twice (e.g., Pattern 9 Diamond and Pattern 19 Symmetric-Void, totaling <code>2 * n</code> rows). Use a single <code>2 * n - 1</code> loop with a symmetry branch when the middle peak row appears only once (e.g., Pattern 10 Half Diamond and Pattern 20 Butterfly).</details>

2. **Why do we subtract `i` and `j` from `2 * n - 2` instead of `2 * n - 1` when calculating `down` and `right` in Pattern 22?**
   <details><summary>Answer</summary>Because the grid has <code>2 * n - 1</code> rows and columns, and under 0-based indexing the last valid row/column index is <code>(2 * n - 1) - 1 = 2 * n - 2</code>. Subtracting from <code>2 * n - 2</code> ensures the bottom and right edges have a boundary distance of <code>0</code>.</details>

3. **For `n = 5` in Pattern 22, what value is printed at cell `(i = 2, j = 6)`?**
   <details><summary>Answer</summary>The last index is <code>2 * 5 - 2 = 8</code>. The distances are <code>top = 2</code>, <code>left = 6</code>, <code>right = 8 - 6 = 2</code>, and <code>down = 8 - 2 = 6</code>. The minimum distance is <code>2</code>, so the printed value is <code>5 - 2 = 3</code>.</details>
