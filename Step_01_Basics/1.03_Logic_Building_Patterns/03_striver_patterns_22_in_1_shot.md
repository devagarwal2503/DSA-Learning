# Solve Any Pattern Question — Logic Building & 22 Patterns in 1 Shot

> **Sources:** [Watch on YouTube](https://youtu.be/tNm_NNSB3_w) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/patterns-logic-building-for-beginners-with-easy-and-medium-problems?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.03 Logic Building (Patterns) | **Type:** Mixed (Concepts + DSA Problems)  
> **Key Topics:** `nested-loops`, `pattern-logic`, `symmetry`, `test-cases`, `dry-runs`

---

## Part 1: 00:00:00 - 00:40:00

### 1. Why Pattern Problems Matter & Interview Relevance

#### Core Intuition & Why It Matters
A **pattern** is an arrangement that follows a deterministic rule. Think of tiling a floor where every black tile is followed by a white tile, or arranging chairs for a school event where row 1 has 1 chair, row 2 has 2 chairs, and row 3 has 3 chairs. Even if part of the floor or seating chart is hidden, the underlying rule lets you predict what belongs at any position.

In programming, pattern problems replace tiles and chairs with characters (like `*`, digits, or letters) printed on a screen. They make a program's repetition and branching decisions immediately visible:
- If you meant to print a growing triangle of height `4` but mistakenly used `n` instead of the row number for the inner bound, row 1 immediately reveals the bug by printing `4` stars instead of `1`.
- They force you to answer two fundamental questions used everywhere in DSA:
  1. **How many times should an action repeat?**
  2. **What should happen on each repetition?**

#### Deep-Dive Breakdown
1. **The Bridge to Core DSA:** Whether you solve problems in Dynamic Programming, Graphs, Trees, Arrays, or Binary Search, one construct appears everywhere: **loops** (especially nested loops). Mastering how loop variables interact, increment, and depend on each other builds the muscle memory needed for real DSA problem solving.
2. **Interview Relevance:**
   - Are star/number pattern questions directly asked in top-tier product company interviews? **No.**
   - Occasionally, service-based companies (e.g., TCS) may ask simple pattern questions in entry-level interviews.
   - Their real value is foundational: building comfort with loop control, index math, and off-by-one debugging before tackling data structures and algorithms.

```text
What Pattern Problems Build
---------------------------
Pattern Problems  --->  Nested Loop Mastery  --->  Core DSA Topics
                         (outer: rows,              (Arrays, Matrices,
                          inner: columns,            DP, Graphs, Trees,
                          bounds & parity)           Binary Search)
```

#### Common Pitfalls & Misconceptions
- **Skipping patterns because they are not asked in interviews:** Skipping directly to arrays or DP without being fluent in nested loops and index relationships leads to constant off-by-one errors and confusion during dry runs.
- **Memorizing code instead of finding the rule:** A rule that depends only on `n` and the current row number `i` works for any input size (`n = 4`, `n = 5`, `n = 100`), whereas hardcoded bounds break immediately.

---

### 2. The 4 Universal Rules for Printing Any Pattern

#### Core Intuition & Why It Matters
Almost every pattern problem follows a 2D grid structure managed by **nested loops**: an **outer loop** that steps through rows (lines) from top to bottom, and one or more **inner loops** that print the elements (spaces, stars, digits) across the columns of that row from left to right.

#### Deep-Dive Breakdown
Apply these four rules systematically to solve virtually any pattern problem:

1. **Rule 1 — Outer Loop = Number of Lines (Rows):**
   Count how many rows exist in the pattern. This directly determines the iteration count of the outer loop (`i`).
2. **Rule 2 — Inner Loop = Columns Connected to Rows:**
   Focus on what happens across the columns (`j`) inside a single row, and express the number of iterations as a **formula in terms of the current row `i` (and total rows `n`)**.
3. **Rule 3 — Print Inside the Inner Loop:**
   Print the required symbol (`*`, number, space, or character) inside the inner `for` loop. Once the inner loop finishes for the current row, emit a newline (`endl` in C++ or `System.out.println()` in Java) inside the outer loop so the next row begins on a new line.
4. **Rule 4 — Observe Symmetry *(Optional)*:**
   Not all patterns need this step, but whenever a pattern mirrors itself vertically or horizontally (such as a diamond or half-diamond), locate the symmetry pivot row and flip the formula past that point.

```text
2D Grid Mapping for Nested Loops
--------------------------------
                    Inner loop (j): columns --->
                 +-----+-----+-----+-----+
Outer loop (i):  |  *  |  *  |  *  |  *  |  --> row 0, then print newline
   rows          +-----+-----+-----+-----+
     |           |  *  |  *  |  *  |  *  |  --> row 1, then print newline
     v           +-----+-----+-----+-----+
                 |  *  |  *  |  *  |  *  |  --> row 2, then print newline
                 +-----+-----+-----+-----+
                 |  *  |  *  |  *  |  *  |  --> row 3, then print newline
                 +-----+-----+-----+-----+
```

#### Common Pitfalls & Misconceptions
- **Reusing the outer loop variable `i` for the inner loop:** Always use a distinct variable (like `j`) for the inner loop; reusing `i` corrupts the outer loop state.
- **Putting `cout << endl;` inside the inner loop:** Printing a newline after every column puts every star on its own line instead of grouping them into rows.

---

### 3. Online Compilers & How Test Cases Work

#### Core Intuition & Why It Matters
When practicing locally in VS Code, you write `int main()`, read input `n`, and call your pattern function. On online coding judges (such as Coding Ninjas / CodeStudio, LeetCode, or GeeksforGeeks), you **only submit the function body** — the platform hides the driver code that runs multiple test cases automatically.

#### Deep-Dive Breakdown
1. **Multiple Test Cases (`t`):** An online judge typically runs your function against dozens or thousands of inputs in a single execution. Its hidden backend looks like this:

```cpp
int main() {
    int t;
    cin >> t;                     // number of test cases (e.g., t = 2)
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;                 // input for test case i (e.g., 3, then 5)
        print1(n);                // invokes your submitted function
    }
}
```

2. **Example Input / Output Trace for `t = 2`, inputs `3` and `5`:**

```text
Input (input.txt)       Output (output.txt)
-----------------       -------------------
2                       * * *
3                       * * *
5                       * * *
                        * * * * *
                        * * * * *
                        * * * * *
                        * * * * *
                        * * * * *
```

3. **Exact Whitespace Matching:** When the first solution (`cout << "*";`) was run on CodeStudio for `N-Forest`, all 5 sample test cases returned **Wrong Answer**. Inspecting the expected output revealed that the judge required a space after every star: `cout << "* ";`.

#### Common Pitfalls & Misconceptions
- **Hardcoding `4` or `5` inside loops:** Always parameterize loops with `n` passed into the function.
- **Ignoring trailing/separator spaces:** Always check the problem statement's exact sample output spacing when submitting to an online judge.

---

### 4. Pattern 1 — Square Star Grid (`N-Forest`)

#### Problem Statement & Constraints
Given an integer `n`, print an `n x n` square grid filled with `*` characters separated by spaces.

- **Input:** `n = 4`
- **Output:**
```text
* * * *
* * * *
* * * *
* * * *
```

#### Intuition & Pattern Recognition
- **Rule 1 (Outer loop):** There are `n` rows (`i` runs from `0` to `n - 1`).
- **Rule 2 (Inner loop):** Every single row prints the exact same count of `n` stars (`0 -> n`, `1 -> n`, `2 -> n`, `3 -> n`). So `j` runs from `0` to `n - 1` regardless of `i`.
- **Rule 3 (Print):** Print `"* "` inside the inner loop, and `endl` after the inner loop ends.
- **Rule 4 (Symmetry):** Not required.

#### Approach (Optimal — Nested Loop)
**Step-by-Step Dry Run (`n = 4`):**

```text
i = 0:  j = 0 -> "*"  | j = 1 -> "*" | j = 2 -> "*" | j = 3 -> "*" | j = 4 (stop) -> endl
i = 1:  j = 0 -> "*"  | j = 1 -> "*" | j = 2 -> "*" | j = 3 -> "*" | j = 4 (stop) -> endl
i = 2:  j = 0 -> "*"  | j = 1 -> "*" | j = 2 -> "*" | j = 3 -> "*" | j = 4 (stop) -> endl
i = 3:  j = 0 -> "*"  | j = 1 -> "*" | j = 2 -> "*" | j = 3 -> "*" | j = 4 (stop) -> endl
i = 4:  condition (4 < 4) is false -> outer loop ends
```

**Clean Commented C++ Code:**
```cpp
void print1(int n) {
    // Outer loop: n rows (0 to n-1)
    for (int i = 0; i < n; i++) {
        // Inner loop: n columns per row
        for (int j = 0; j < n; j++) {
            cout << "* ";
        }
        // Move to the next line after completing one row
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)` — two nested loops each execute `n` times.
- **Space Complexity:** `O(1)` — only loop index variables are used.

#### Edge Cases & Interview Pitfalls
- **Missing space in `"* "`:** Online judges mark the output wrong if formatting does not match character-for-character.
- **Using `i <= n` with `i = 0`:** Runs `n + 1` times (off-by-one error).

---

### 5. Pattern 2 — Right-Angled Star Triangle (`N/2-Forest`)

#### Problem Statement & Constraints
Given an integer `n`, print a lower-left right-angled triangle of height `n` where row `r` (1-indexed) contains `r` stars.

- **Input:** `n = 5`
- **Output:**
```text
*
* *
* * *
* * * *
* * * * *
```

#### Intuition & Pattern Recognition
- **Rule 1 (Outer loop):** `n` rows (`i` from `0` to `n - 1`).
- **Rule 2 (Inner loop connected to row):**
  - `i = 0` -> `1` star (`j = 0`)
  - `i = 1` -> `2` stars (`j = 0, 1`)
  - `i = 2` -> `3` stars (`j = 0, 1, 2`)
  - `i = 3` -> `4` stars (`j = 0, 1, 2, 3`)
  - `i = 4` -> `5` stars (`j = 0, 1, 2, 3, 4`)
  - Connection: `j` runs from `0` up to `i` inclusive (`j <= i`).
- **Rule 3 (Print):** Print `"* "` inside the inner loop, `endl` outside it.

#### Approach (Optimal — Nested Loop)
**Step-by-Step Dry Run (`n = 5`):**

| Row `i` | Inner Loop `j` Values | Output |
| :--- | :--- | :--- |
| `0` | `0` | `* ` |
| `1` | `0, 1` | `* * ` |
| `2` | `0, 1, 2` | `* * * ` |
| `3` | `0, 1, 2, 3` | `* * * * ` |
| `4` | `0, 1, 2, 3, 4` | `* * * * * ` |

**Clean Commented C++ Code:**
```cpp
void print2(int n) {
    // Outer loop: n rows
    for (int i = 0; i < n; i++) {
        // Inner loop: runs (i + 1) times from 0 to i
        for (int j = 0; j <= i; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)` — total prints equal `1 + 2 + ... + n = n * (n + 1) / 2`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Writing `j < i` instead of `j <= i`:** Row `0` prints nothing at all, shifting the triangle height down by 1.

---

### 6. Pattern 3 — Right-Angled Number Triangle (`N-Triangles`)

#### Problem Statement & Constraints
Given an integer `n`, print a triangle where each row prints increasing integers starting from `1` up to the current row number.

- **Input:** `n = 5`
- **Output:**
```text
1
1 2
1 2 3
1 2 3 4
1 2 3 4 5
```

#### Intuition & Pattern Recognition
- Switching to **1-based indexing** makes the logic cleaner because the loop variable matches the printed values directly:
  - Row `1`: prints `1`
  - Row `2`: prints `1 2`
  - Row `3`: prints `1 2 3`
  - Row `4`: prints `1 2 3 4`
  - Row `5`: prints `1 2 3 4 5`
- **Rule 1:** Outer loop runs `i` from `1` to `n`.
- **Rule 2:** Inner loop runs `j` from `1` to `i`.
- **Rule 3:** Print `j` (the inner loop counter) followed by a space.

#### Approach (Optimal — Nested Loop)
**Clean Commented C++ Code:**
```cpp
void print3(int n) {
    // 1-based outer loop: rows 1 through n
    for (int i = 1; i <= n; i++) {
        // Inner loop: print 1 through current row i
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Mixing 0-based loops with 1-based output:** If you use `i = 0, j = 0`, you must print `j + 1`; otherwise the triangle prints `0`, `0 1`, etc. Using 1-based loops removes that clutter.

---

### 7. Pattern 4 — Repeated Row Number Triangle (`Triangle`)

#### Problem Statement & Constraints
Given an integer `n`, print a right-angled triangle where every element in row `i` (1-indexed) equals the row number `i`.

- **Input:** `n = 5`
- **Output:**
```text
1
2 2
3 3 3
4 4 4 4
5 5 5 5 5
```

#### Intuition & Pattern Recognition
The grid shape is identical to Pattern 3 (`i` from `1` to `n`, `j` from `1` to `i`). The only difference is **what stays constant across a row**: instead of printing the incrementing column counter `j`, we print the current row number `i`.

#### Approach (Optimal — Nested Loop)
**Clean Commented C++ Code:**
```cpp
void print4(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            // Print row number i instead of column number j
            cout << i << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Forgetting to update the called function in `main()`:** A common bug during fast iteration is writing `print4` and accidentally leaving `print3(n);` in `main()`.

---

### 8. Pattern 5 — Inverted Right-Angled Star Triangle

#### Problem Statement & Constraints
Given an integer `n`, print an inverted right-angled star triangle starting with `n` stars on the first row down to `1` star on the last row.

- **Input:** `n = 5`
- **Output:**
```text
* * * * *
* * * *
* * *
* *
*
```

#### Intuition & Pattern Recognition
Using 1-based row indexing (`n = 5`):
- Row `1` -> `5` stars
- Row `2` -> `4` stars
- Row `3` -> `3` stars
- Row `4` -> `2` stars
- Row `5` -> `1` star

Notice the exact formula relating columns to the current row `i` and total rows `n`:
`stars = n - i + 1`
Check: for `n = 5`, `i = 1` gives `5 - 1 + 1 = 5`; `i = 2` gives `5 - 2 + 1 = 4`; `i = 5` gives `5 - 5 + 1 = 1`.

#### Approach (Optimal — Nested Loop)
**Clean Commented C++ Code:**
```cpp
void print5(int n) {
    // 1-based outer loop: rows 1 to n
    for (int i = 1; i <= n; i++) {
        // Inner loop: runs (n - i + 1) times
        for (int j = 0; j < n - i + 1; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)` — prints `n + (n - 1) + ... + 1 = n * (n + 1) / 2` stars.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Indexing mismatch in formula:** `n - i + 1` works for 1-based `i` (`1..n`). If your outer loop is 0-based (`0..n-1`), the equivalent formula is `n - i`.

---

### 9. Pattern 6 — Inverted Right-Angled Number Triangle

#### Problem Statement & Constraints
Given an integer `n`, print an inverted triangle where row `i` (1-indexed) displays integers from `1` up to `n - i + 1`.

- **Input:** `n = 5`
- **Output:**
```text
1 2 3 4 5
1 2 3 4
1 2 3
1 2
1
```

#### Intuition & Pattern Recognition
Same exact loop count as Pattern 5 (`n - i + 1` iterations per row). Since we need to print the increasing sequence `1, 2, 3, ...`, switch the inner loop `j` to 1-based (`j = 1; j <= n - i + 1; j++`) and print `j`.

#### Approach (Optimal — Nested Loop)
**Clean Commented C++ Code:**
```cpp
void print6(int n) {
    for (int i = 1; i <= n; i++) {
        // 1-based inner loop from 1 to (n - i + 1)
        for (int j = 1; j <= n - i + 1; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Strict `<` vs inclusive `<=`:** Using `j = 1; j < n - i + 1` stops one element early on every row.

---

### 10. Pattern 7 — Centered Star Pyramid

#### Problem Statement & Constraints
Given an integer `n`, print a centered pyramid of height `n` using stars and spaces.

- **Input:** `n = 5`
- **Output:**
```text
    *
   ***
  *****
 *******
*********
```

#### Intuition & Pattern Recognition
The pyramid spans `2*n - 1` total columns (`9` columns when `n = 5`). Every single row is made of three consecutive segments: **[leading spaces, stars, trailing spaces]**.

Mapping each segment using 0-based row index `i` (`0..n-1`) for `n = 5`:

| Row `i` | Leading Spaces | Stars | Trailing Spaces | Total Width |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `4` | `1` | `4` | `9` |
| `1` | `3` | `3` | `3` | `9` |
| `2` | `2` | `5` | `2` | `9` |
| `3` | `1` | `7` | `1` | `9` |
| `4` | `0` | `9` | `0` | `9` |

Formulas in terms of `i` and `n`:
- **Spaces (both sides):** `n - i - 1`
  - `i = 0`: `5 - 0 - 1 = 4`
  - `i = 4`: `5 - 4 - 1 = 0`
- **Stars (odd sequence):** `2 * i + 1`
  - `i = 0`: `2*0 + 1 = 1`
  - `i = 3`: `2*3 + 1 = 7`

#### Approach (Optimal — Three Sequential Inner Loops)
Inside the outer loop, decompose the row into three simple inner loops: spaces -> stars -> spaces.

**Clean Commented C++ Code:**
```cpp
void print7(int n) {
    // 0-based outer loop: n rows
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces: (n - i - 1)
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        // 2. Stars: (2*i + 1)
        for (int j = 0; j < 2 * i + 1; j++) {
            cout << "*";
        }
        // 3. Trailing spaces: (n - i - 1)
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)` — each of the `n` rows prints a constant width of `2*n - 1` characters.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Trying to cram spaces and stars into one complex `if/else` loop:** Splitting into 3 sequential inner loops makes the code easier to reason about, debug, and verify.
- **Note on trailing spaces:** Printing trailing spaces maintains exact symmetry for judges that compare full lines, though consoles don't visually show them.

---

### 11. Pattern 8 — Inverted Star Pyramid

#### Problem Statement & Constraints
Given an integer `n`, print an upside-down centered pyramid of height `n`.

- **Input:** `n = 5`
- **Output:**
```text
*********
 *******
  *****
   ***
    *
```

#### Intuition & Pattern Recognition
This is the exact vertical flip of Pattern 7. Mapping **[leading spaces, stars, trailing spaces]** with 0-based `i` (`0..n-1`) for `n = 5`:

| Row `i` | Leading Spaces | Stars | Trailing Spaces | Total Width |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `0` | `9` | `0` | `9` |
| `1` | `1` | `7` | `1` | `9` |
| `2` | `2` | `5` | `2` | `9` |
| `3` | `3` | `3` | `3` | `9` |
| `4` | `4` | `1` | `4` | `9` |

Formulas in terms of `i` and `n`:
- **Spaces (both sides):** `i`
- **Stars:** `2*n - (2*i + 1)`
  - `i = 0`: `10 - (0 + 1) = 9`
  - `i = 2`: `10 - (4 + 1) = 5`
  - `i = 4`: `10 - (8 + 1) = 1`

#### Approach (Optimal — Three Sequential Inner Loops)
**Clean Commented C++ Code:**
```cpp
void print8(int n) {
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces: i
        for (int j = 0; j < i; j++) {
            cout << " ";
        }
        // 2. Stars: 2*n - (2*i + 1)
        for (int j = 0; j < 2 * n - (2 * i + 1); j++) {
            cout << "*";
        }
        // 3. Trailing spaces: i
        for (int j = 0; j < i; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)` — `n` rows, each printing `2*n - 1` characters.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **C++ does not support implicit multiplication:** Writing `2n - (2i + 1)` causes a compilation error. Always write explicit `*`: `2 * n - (2 * i + 1)`.

---

### 12. Pattern 9 — Diamond Star Pattern

#### Problem Statement & Constraints
Given an integer `n`, print a full diamond star pattern consisting of an upright pyramid of height `n` directly stacked over an inverted pyramid of height `n`.

- **Input:** `n = 5`
- **Output:**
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

#### Intuition & Pattern Recognition
Observe the structure: the two middle rows both contain `2*n - 1` stars. That means Pattern 9 is literally the **composition of Pattern 7 followed immediately by Pattern 8**. Reusing existing building blocks is smarter and cleaner than rewriting the loops from scratch.

#### Approach (Optimal — Function Composition)
```cpp
// Reuse print7() and print8() directly
void print9(int n) {
    print7(n);   // Upright pyramid (top half)
    print8(n);   // Inverted pyramid (bottom half)
}
```

- **Time Complexity:** `O(n^2)` — two sequential `O(n^2)` passes.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Double-row vs single-peak diamond:** This variant intentionally repeats the middle row of `2*n - 1` stars. Always check whether a problem asks for `2*n` rows (Pattern 7 + Pattern 8) or `2*n - 1` rows (single middle peak, like Pattern 10).

---

### 13. Pattern 10 — Half Diamond Star Pattern

#### Problem Statement & Constraints
Given an integer `n`, print a half-diamond of stars that grows from `1` to `n` stars and then shrinks back to `1` star, with a **single peak row** of `n` stars.

- **Input:** `n = 5`
- **Output:**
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

#### Intuition & Pattern Recognition
Unlike Pattern 9, the middle row of `n` stars appears **only once**. Simply gluing Pattern 2 and Pattern 5 together would duplicate the peak row.

This is where **Rule 4 (Observe Symmetry)** shines:
- **Outer loop:** Total height is `2*n - 1` rows (`i` runs from `1` to `2*n - 1`).
- **Pivot point:** Symmetry folds right after row `n`.
  - For rows `1` to `n`: `stars = i` (`1, 2, 3, 4, 5`).
  - For rows `n + 1` to `2*n - 1`: stars shrink from `n - 1` down to `1`:
    - `i = 6` -> `4` stars (`10 - 6`)
    - `i = 7` -> `3` stars (`10 - 7`)
    - `i = 8` -> `2` stars (`10 - 8`)
    - `i = 9` -> `1` star  (`10 - 9`)
    - Formula after pivot (`i > n`): `stars = 2 * n - i`.

```text
Symmetry Fold for n = 5 (2*n - 1 = 9 rows)
------------------------------------------
Row 1: *        (stars = i = 1)
Row 2: **       (stars = i = 2)
Row 3: ***      (stars = i = 3)
Row 4: ****     (stars = i = 4)
Row 5: *****    (stars = i = 5)  <--- Pivot / Axis of Symmetry (i == n)
--------------------------------
Row 6: ****     (stars = 2*5 - 6 = 4)
Row 7: ***      (stars = 2*5 - 7 = 3)
Row 8: **       (stars = 2*5 - 8 = 2)
Row 9: *        (stars = 2*5 - 9 = 1)
```

#### Approach (Optimal — Single Outer Loop with Symmetry Flip)
**Clean Commented C++ Code:**
```cpp
void print10(int n) {
    // Outer loop: 2*n - 1 total rows (1-based)
    for (int i = 1; i <= 2 * n - 1; i++) {
        int stars = i;
        // Flip the count past the symmetry pivot row n
        if (i > n) {
            stars = 2 * n - i;
        }
        // Print 'stars' asterisks on the current row
        for (int j = 1; j <= stars; j++) {
            cout << "*";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(n^2)` — outer loop runs `2*n - 1` times, inner loop runs at most `n` times.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Using `i >= n` instead of `i > n`:** At `i == n`, both `i` and `2*n - i` happen to equal `n`, so it works identically here, though `i > n` makes the post-pivot branch clearer.
- **Off-by-one on total rows:** Using `i <= 2*n` instead of `i <= 2*n - 1` adds an extra blank line at the bottom where `stars = 0`.

---

### 14. Pattern 11 — Binary Number Triangle *(Introduced, Continues in Part 2)*

#### Problem Statement & Constraints
Given an integer `n`, print a right-angled triangle of alternating `1`s and `0`s where odd-numbered rows (1-indexed) start with `1` and even-numbered rows start with `0`.

- **Input:** `n = 5`
- **Output:**
```text
1
0 1
1 0 1
0 1 0 1
1 0 1 0 1
```

#### Intuition & Initial Setup
- **Rule 1 (Outer loop):** Exactly `n` rows (`for (int i = 0; i < n; i++)`).
- **Reading down the first column (from the blog article):**
  - 1-based rows `1, 3, 5` (0-based even rows `0, 2, 4`) begin with **`1`**.
  - 1-based rows `2, 4` (0-based odd rows `1, 3`) begin with **`0`**.
  - Across each row, each move to the right flips the digit between `1` and `0`.
- *The complete inner loop logic and C++ code continue immediately in Part 2.*

```cpp
void print11(int n) {
    // Outer loop established at the end of Part 1
    for (int i = 0; i < n; i++) {
        // Starting digit & inner loop toggling logic continues in Part 2
    }
}
```

---

## Part 2: 00:40:00 - 01:20:00

### Pattern 11: Binary Number Triangle (Continuation)

*Note: Continuing from Part 1, right where the starting-value rule for each row is being finalized and coded.*

#### Intuition & Pattern Recognition
- **Row-start parity:** Using 0-based row indexing (`i = 0` to `n - 1`):
  - **Even rows** (`0, 2, 4, ...`) start with `1`.
  - **Odd rows** (`1, 3, ...`) start with `0`.
- **Alternating values (Flipping):** Within a row, numbers strictly alternate between `1` and `0`. Instead of writing an `if-else` inside the inner loop, use the arithmetic flip trick:
  - `start = 1 - start`
  - If `start` is `1` -> `1 - 1 = 0`.
  - If `start` is `0` -> `1 - 0 = 1`.

#### Trace / Dry Run (`n = 5`)
| Row `i` | `i % 2 == 0`? | Initial `start` | Elements Printed (`j = 0` to `i`) |
| :--- | :--- | :--- | :--- |
| `0` | Yes | `1` | `1` |
| `1` | No | `0` | `0 1` |
| `2` | Yes | `1` | `1 0 1` |
| `3` | No | `0` | `0 1 0 1` |
| `4` | Yes | `1` | `1 0 1 0 1` |

#### Clean Commented C++ Code
```cpp
void print11(int n) {
    int start = 1;
    // Outer loop for n rows (0-indexed)
    for (int i = 0; i < n; i++) {
        // Even rows start with 1, odd rows start with 0
        if (i % 2 == 0) start = 1;
        else start = 0;

        // Inner loop runs (i + 1) times per row
        for (int j = 0; j <= i; j++) {
            cout << start;
            // Flip between 1 and 0
            start = 1 - start;
        }
        cout << endl;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)` — prints `1 + 2 + ... + n = n * (n + 1) / 2` digits.
- **Space Complexity:** `O(1)` — only uses loop counters and the `start` variable.

#### Edge Cases & Pitfalls
- **Off-by-one loop condition (shown live in video):** Writing `j < i` instead of `j <= i` skips printing row `0` entirely and prints one fewer element on every subsequent row (starting the output with `0`, `10`, `010`, `1010`).

---

### Pattern 12: Number Crown Pattern

#### Problem Statement
Given an integer `n`, print a crown-like number pattern across `n` rows where ascending numbers `1..i` appear on the left and descending numbers `i..1` appear on the right, separated by shrinking spaces.

Sample Output (`n = 4`):
```text
1      1
12    21
123  321
12344321
```

#### Intuition & Pattern Recognition
- Just like **Pattern 7** used `[spaces, stars, spaces]`, this pattern decomposes cleanly into three consecutive inner loops per row:
  `[ascending numbers, spaces, descending numbers]`
- Using **1-based row indexing** (`i = 1` to `n`):
  - **Left numbers:** `1` to `i`.
  - **Right numbers:** `i` down to `1`.
  - **Middle spaces:** Decreases by `2` on every row. Starting value for row `1` is `2 * (n - 1)`.

#### Step-by-Step Dry Run (`n = 4`)
```text
Initial space = 2 * (4 - 1) = 6

Row i | Left (1..i) | Middle Spaces | Right (i..1) | Next space (space - 2)
------+-------------+---------------+--------------+-----------------------
  1   | 1           | 6             | 1            | 4
  2   | 12          | 4             | 21           | 2
  3   | 123         | 2             | 321          | 0
  4   | 1234        | 0             | 4321         | -2
```

#### Clean Commented C++ Code
```cpp
void print12(int n) {
    // Initial spaces between the two number triangles on row 1
    int space = 2 * (n - 1);

    for (int i = 1; i <= n; i++) {
        // 1. Left numbers: ascending from 1 to i
        for (int j = 1; j <= i; j++) {
            cout << j;
        }

        // 2. Middle spaces
        for (int j = 1; j <= space; j++) {
            cout << " ";
        }

        // 3. Right numbers: descending from i down to 1
        for (int j = i; j >= 1; j--) {
            cout << j;
        }

        cout << endl;
        // Spaces decrease by 2 on each subsequent row
        space -= 2;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)` — each of the `n` rows prints exactly `2 * n` characters (digits + spaces).
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- **Single-row input (`n = 1`):** `space` starts at `0`, so no spaces print; output is simply `11`.
- **Initializing `space`:** Do not hardcode `space = 6` (which only works for `n = 4`). Always derive it as `2 * (n - 1)`.

---

### Pattern 13: Increasing Number Triangle Pattern

#### Problem Statement
Print a right-angled triangle of `n` rows filled with consecutive natural numbers starting at `1`.

Sample Output (`n = 5`):
```text
1 
2 3 
4 5 6 
7 8 9 10 
11 12 13 14 15 
```

#### Intuition & Pattern Recognition
- The shape is a standard right-angled triangle (row `i` prints `i` items, for `i = 1` to `n`).
- The values never reset per row — they simply increment continuously. Keep a persistent counter `num = 1` **outside** the outer loop.

#### Clean Commented C++ Code
```cpp
void print13(int n) {
    int num = 1; // Persistent counter across rows
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << num << " ";
            num = num + 1;
        }
        cout << endl;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- Declaring `int num = 1;` **inside** the outer loop would reset every row back to `1` (turning it into Pattern 3 instead of Pattern 13).

---

### Pattern 14: Increasing Letter Triangle Pattern

#### Problem Statement
Print a right-angled triangle of `n` rows where each row prints uppercase English letters starting from `'A'` up to the `i`-th letter.

Sample Output (`n = 5`):
```text
A 
A B 
A B C 
A B C D 
A B C D E 
```

#### Intuition & Pattern Recognition
- In C++, characters are stored internally as integer **ASCII codes** (`'A' = 65`, `'B' = 66`, `'C' = 67`, ...).
- You can loop directly over a `char` variable and add integers to `'A'`:
  - Row `i = 0`: `'A'` to `'A' + 0` -> `A`
  - Row `i = 1`: `'A'` to `'A' + 1` -> `A B`
  - Row `i = 2`: `'A'` to `'A' + 2` -> `A B C`

```text
ASCII Arithmetic Visual:
'A' + 0  -->  'A'
'A' + 1  -->  'B'
'A' + 2  -->  'C'
...
```

#### Clean Commented C++ Code
```cpp
void print14(int n) {
    // 0-indexed outer loop
    for (int i = 0; i < n; i++) {
        // Inner loop iterates directly over characters
        for (char ch = 'A'; ch <= 'A' + i; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- Because the condition uses `<=`, `'A' + i` is included. On `i = 2`, the loop prints `'A'`, `'B'`, and `'C'` (3 characters).

---

### Pattern 15: Reverse Letter Triangle Pattern

#### Problem Statement
Print an inverted right-angled triangle of `n` rows where each row starts at `'A'` and shrinks by one character per row.

Sample Output (`n = 5`):
```text
A B C D E 
A B C D 
A B C 
A B 
A 
```

#### Intuition & Pattern Recognition
- Similar to Pattern 5 (inverted triangle), using 0-based row indexing (`i = 0` to `n - 1`):
  - For `n = 5`:
    - Row `0`: prints `A B C D E` -> ends at `'E' = 'A' + 4` = `'A' + (5 - 0 - 1)`.
    - Row `1`: prints `A B C D` -> ends at `'D' = 'A' + 3` = `'A' + (5 - 1 - 1)`.
    - General upper bound for row `i`: `'A' + (n - i - 1)`.

#### Clean Commented C++ Code
```cpp
void print15(int n) {
    for (int i = 0; i < n; i++) {
        // Ends at 'A' + (n - i - 1) so row 0 prints n characters
        for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- Writing `'A' + (n - i)` instead of `'A' + (n - i - 1)` prints one extra character per row (`A B C D E F` on row `0` for `n = 5`).

---

### Pattern 16: Alpha-Ramp Pattern

#### Problem Statement
Print a right-angled triangle of `n` rows where row `i` (0-indexed) repeats the single letter `'A' + i` exactly `i + 1` times.

Sample Output (`n = 5`):
```text
A 
B B 
C C C 
D D D D 
E E E E E 
```

#### Intuition & Pattern Recognition
- The character stays **constant** for the entire row, determined solely by the outer loop variable `i`: `char ch = 'A' + i;`.
- The inner loop simply prints `ch` for `j = 0` to `i`.

#### Clean Commented C++ Code
```cpp
void print16(int n) {
    for (int i = 0; i < n; i++) {
        char ch = 'A' + i; // Same character for the entire row
        for (int j = 0; j <= i; j++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- Writing `j < i` instead of `j <= i` skips printing row `0` (`A`) and shortens every other row by one character.

---

### Pattern 17: Alpha-Hill Pattern

#### Problem Statement
Print a centered pyramid of `n` rows where each row forms a palindrome of letters starting and ending at `'A'`.

Sample Output (`n = 4`):
```text
   A   
  ABA  
 ABCBA 
ABCDCBA
```

#### Intuition & Pattern Recognition
- Reuses the exact outer frame of **Pattern 7**: `[spaces, characters, spaces]`.
  - Leading/trailing spaces (0-indexed `i`): `n - i - 1`.
  - Total characters on row `i`: `2 * i + 1`.
- **Symmetry / Breakpoint observation:**
  - Start each row with `char ch = 'A';`.
  - Characters increment (`ch++`) up to the center peak, then decrement (`ch--`) back down to `'A'`.
  - With a **1-indexed** inner loop (`j = 1` to `2 * i + 1`), define:
    `int breakpoint = (2 * i + 1) / 2;`
  - Print `ch`, then: `if (j <= breakpoint) ch++; else ch--;`.

#### Step-by-Step Dry Run (Row `i = 2`, total chars = `5`)
```text
breakpoint = (2 * 2 + 1) / 2 = 5 / 2 = 2

Step j | Printed ch | j <= breakpoint (2)? | Action on ch
-------+------------+----------------------+-------------
  1    | 'A'        | Yes (1 <= 2)         | ch++ -> 'B'
  2    | 'B'        | Yes (2 <= 2)         | ch++ -> 'C'
  3    | 'C'        | No  (3 > 2)          | ch-- -> 'B'
  4    | 'B'        | No  (4 > 2)          | ch-- -> 'A'
  5    | 'A'        | No  (5 > 2)          | ch-- -> '@' (loop ends)

Final row output: ABCBA
```

#### Clean Commented C++ Code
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

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- **Mixing 0-based and 1-based indexing:** Using `breakpoint = (2 * i + 1) / 2` with `if (j <= breakpoint)` assumes `j` starts at `1`. If you start `j` at `0`, the condition would need to be `j < breakpoint`.

---

### Pattern 18: Alpha-Triangle Pattern

#### Problem Statement
For `n = 5`, print a right-angled triangle where each row ends at `'E'`, starting one character earlier in the alphabet on each new row.

Sample Output (`n = 5`):
```text
E 
D E 
C D E 
B C D E 
A B C D E 
```

#### Intuition & Pattern Recognition
- The ending character of every row is fixed at `'E'`.
- Using 0-based row indexing (`i = 0` to `n - 1`):
  - Row `0`: `'E' - 0` (`'E'`) to `'E'`
  - Row `1`: `'E' - 1` (`'D'`) to `'E'`
  - Row `2`: `'E' - 2` (`'C'`) to `'E'`
- Start the inner loop at `'E' - i` and increment until `<= 'E'`. *(Note: the code in the lecture hardcodes `'E'` specifically for the `n = 5` problem sample.)*

#### Clean Commented C++ Code
```cpp
void print18(int n) {
    for (int i = 0; i < n; i++) {
        // Starts at 'E' - i and moves forward to 'E' (for n = 5)
        for (char ch = 'E' - i; ch <= 'E'; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- For arbitrary `n` (not just `n = 5`), `'E'` corresponds to `'A' + n - 1`. Keep that in mind if a coding judge tests values of `n` other than `5`.

---

### Pattern 19: Symmetric-Void Pattern

#### Problem Statement
Given `n`, print a symmetric hollow diamond carved out inside a solid `2n x 2n` rectangle of stars.

Sample Output (`n = 5`):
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

#### Intuition & Pattern Recognition
- There is a clean horizontal **line of symmetry** dividing the shape into two exact halves of `n` rows each (total `2 * n` rows):
  - **Upper half** (`i = 0` to `n - 1`): `[n - i stars, iniS spaces, n - i stars]`, starting with `iniS = 0` and doing `iniS += 2` each row.
  - **Lower half** (`i = 1` to `n`): `[i stars, iniS spaces, i stars]`, starting with `iniS = 2 * n - 2` and doing `iniS -= 2` each row.

#### Dry Run Table (`n = 5`)
```text
Half   | i | Left Stars | Spaces (iniS) | Right Stars
-------+---+------------+---------------+------------
Upper  | 0 | 5          | 0             | 5
Upper  | 1 | 4          | 2             | 4
Upper  | 2 | 3          | 4             | 3
Upper  | 3 | 2          | 6             | 2
Upper  | 4 | 1          | 8             | 1
-------+---+------------+---------------+------------
Lower  | 1 | 1          | 8             | 1
Lower  | 2 | 2          | 6             | 2
Lower  | 3 | 3          | 4             | 3
Lower  | 4 | 4          | 2             | 4
Lower  | 5 | 5          | 0             | 5
```

#### Clean Commented C++ Code
```cpp
void print19(int n) {
    // Upper half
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

    // Lower half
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

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)` — prints `2 * n` rows, each with `2 * n` characters.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- **Generalizing lower-half initial spaces (corrected during video):** During the lecture `iniS = 8` was temporarily typed for `n = 5`; it must be `iniS = 2 * n - 2` so it works for every `n`.

---

### Pattern 20: Symmetric-Butterfly Pattern

#### Problem Statement
Given `n`, print a butterfly pattern across `2 * n - 1` rows where stars expand from the sides to meet in a single solid middle line, then shrink back to the sides.

Sample Output (`n = 5`):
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

#### Intuition & Pattern Recognition
- Unlike Pattern 19, the middle line (`**********`) appears **only once**, so we cannot simply mirror two separate `n`-row loops.
- Instead, reuse the **Pattern 10** technique with a single 1-indexed outer loop running `2 * n - 1` times:
  - `stars = i` for the first `n` rows (`i <= n`), and `stars = 2 * n - i` after crossing `n` (`i > n`).
  - `spaces` starts at `2 * n - 2`:
    - While `i < n`, `spaces -= 2` (shrinking toward `0` at row `n`).
    - When `i >= n`, `spaces += 2` (expanding back outward after row `n`).

#### Clean Commented C++ Code
```cpp
void print20(int n) {
    int spaces = 2 * n - 2;

    for (int i = 1; i <= 2 * n - 1; i++) {
        // Compute star count for the current row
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
        // Shrink spaces before the middle row, expand afterwards
        if (i < n) spaces -= 2;
        else spaces += 2;
    }
}
```

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)` — `2 * n - 1` rows, each with `2 * n` characters.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- **Inverted space update bug (shown live in video):** Writing `if (i < n) spaces += 2; else spaces -= 2;` makes the spaces grow in the first half and shrink in the second half instead of closing in on the middle line. It must be `-=` while `i < n` and `+=` otherwise.

---

### Pattern 21: Hollow Rectangle Pattern

#### Problem Statement
Given an integer `n`, print a hollow square of size `n x n` where stars only appear along the outer border and the interior consists of spaces. *(The lecture notes the image on the blog page was momentarily wrong, referencing the corrected Coding Ninjas problem statement.)*

Sample Output (`n = 4`):
```text
****
*  *
*  *
****
```

#### Intuition & Pattern Recognition
- Visualize the pattern as an `n x n` grid with 0-based coordinates `(i, j)` where `0 <= i < n` and `0 <= j < n`:
```text
  j=0 j=1 j=2 j=3
i=0 *   *   *   *   <-- i == 0 (top border)
i=1 *           *
i=2 *           *
i=3 *   *   *   *   <-- i == n - 1 (bottom border)
    ^           ^
  j == 0     j == n - 1
  (left)      (right)
```
- A cell belongs to the border if and only if:
  `i == 0 || j == 0 || i == n - 1 || j == n - 1`.

#### Clean Commented C++ Code
```cpp
void print21(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // Print star only on the four boundaries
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

#### Time & Space Complexity
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Pitfalls
- Printing `"*"` instead of `" "` in the `else` branch produces a solid square (brief typo caught and fixed during the video).
- For `n = 1`, `i == 0` is true for the sole cell `(0, 0)`, so it prints a single `*`.

---

### Pattern 22: The Number Pattern (Part 1 — Intuition & Formulas)

*Note: This problem begins at 01:15:40 and the remaining implementation/verification continues in Part 3.*

#### Problem Statement
Given an integer `n`, print a `(2n - 1) x (2n - 1)` grid of concentric square rings where the outermost border contains `n`, moving inward down to `1` at the center.

Sample Output (`n = 4`, grid size `7 x 7`):
```text
4 4 4 4 4 4 4
4 3 3 3 3 3 4
4 3 2 2 2 3 4
4 3 2 1 2 3 4
4 3 2 2 2 3 4
4 3 3 3 3 3 4
4 4 4 4 4 4 4
```

#### Intuition & Matrix Transformation Trick
1. **Subtract every value from `n`:** Compute `newVal = n - curVal`. For `n = 4`, the target matrix becomes:
```text
0 0 0 0 0 0 0
0 1 1 1 1 1 0
0 1 2 2 2 1 0
0 1 2 3 2 1 0
0 1 2 2 2 1 0
0 1 1 1 1 1 0
0 0 0 0 0 0 0
```
2. **Distance-to-border observation:** In this transformed matrix, the value at any cell `(i, j)` is simply the **minimum distance** from `(i, j)` to any of the four borders (top, left, right, bottom).
3. **Deriving the four distances (0-indexed):**
   - Total rows = total columns = `2 * n - 1`.
   - Last valid index in each dimension = `(2 * n - 1) - 1 = 2 * n - 2`.
   - For cell `(i, j)`:
     - `top = i`
     - `left = j`
     - `right = (2 * n - 2) - j` (written in the video as `(2 * n - 1) - 1 - j`)
     - `bottom = (2 * n - 2) - i` (written in the video as `(2 * n - 1) - 1 - i`)
4. **Recovering the original value:** Since `newVal = n - curVal`, rearranging gives `curVal = n - newVal` (i.e., `n - min(top, bottom, left, right)`).

*(The coding of the `min` expression and output loop begins right at the 01:20:00 mark in Part 3.)*

---

## Part 3: 01:20:00 - 01:22:00

### Pattern 22: The Concentric Number Square (Continued — Formula Finalization & C++ Implementation)

#### Intuition & Pattern Recognition
To generate the concentric number grid of side length `2 * n - 1` (for example, `7 x 7` when `n = 4`), we rely on the **reverse-mapping / border-distance symmetry** insight developed right before this segment:

- First, transform every cell in the target matrix by subtracting its value from `n`: `transformed_val = n - original_val`.
  - Outer border (`4`s for `n = 4`) becomes `0`s.
  - Second ring (`3`s) becomes `1`s.
  - Third ring (`2`s) becomes `2`s.
  - Center cell (`1`) becomes `3`.
- In this transformed matrix, the value at any cell `(i, j)` (0-indexed from `0` to `2 * n - 2`) is simply its **minimum distance to the four edges** of the grid:
  - `top = i` (distance to row `0`)
  - `left = j` (distance to column `0`)
  - `right = (2 * n - 1) - 1 - j = (2 * n - 2) - j` (distance to last column)
  - `down = (2 * n - 1) - 1 - i = (2 * n - 2) - i` (distance to last row)
- Once we have the transformed value `cur_val = min(min(top, down), min(left, right))`, we invert the transformation by subtracting it from `n` again to print the original pattern value:
  - `output_val = n - cur_val`

#### Approach: Optimal (Direct Mathematical Distance Formula)

##### Thought Process
Instead of trying to partition the grid into four quadrants or maintaining a 2D array to fill layer-by-layer, iterate over every coordinate `(i, j)` in a single pair of nested loops running from `0` to `2 * n - 2` (i.e., `i < 2 * n - 1` and `j < 2 * n - 1`). At each cell:
1. Compute the four border distances: `top`, `left`, `right`, and `down`.
2. Find the minimum of all four distances using nested `min()` calls (since the standard two-parameter `std::min(a, b)` overload only accepts two arguments).
3. Subtract that minimum distance from `n` and print the result immediately.
4. Print a newline (`endl`) after each row finishes.

##### Step-by-Step Dry Run (`n = 4`)
Grid dimensions: `(2 * 4 - 1) x (2 * 4 - 1) = 7 x 7`, valid indices `0..6`, last index `2 * n - 2 = 6`.

```text
Transformed Matrix (min distance to any border):
    j=0 j=1 j=2 j=3 j=4 j=5 j=6
i=0  0   0   0   0   0   0   0
i=1  0   1   1   1   1   1   0
i=2  0   1   2   2   2   1   0
i=3  0   1   2   3   2   1   0
i=4  0   1   2   2   2   1   0
i=5  0   1   1   1   1   1   0
i=6  0   0   0   0   0   0   0

Subtract each value from n = 4 (n - min_dist):
    j=0 j=1 j=2 j=3 j=4 j=5 j=6
i=0  4   4   4   4   4   4   4
i=1  4   3   3   3   3   3   4
i=2  4   3   2   2   2   3   4
i=3  4   3   2   1   2   3   4
i=4  4   3   2   2   2   3   4
i=5  4   3   3   3   3   3   4
i=6  4   4   4   4   4   4   4
```

Spot-check trace for key coordinates (`n = 4`, last index `6`):

| `(i, j)` | `top = i` | `left = j` | `right = 6 - j` | `down = 6 - i` | `min_dist` | Printed (`4 - min_dist`) |
| --- | --- | --- | --- | --- | --- | --- |
| `(0, 0)` | `0` | `0` | `6` | `6` | `0` | `4` |
| `(0, 3)` | `0` | `3` | `3` | `6` | `0` | `4` |
| `(2, 1)` | `2` | `1` | `5` | `4` | `1` | `3` |
| `(2, 3)` | `2` | `3` | `3` | `4` | `2` | `2` |
| `(3, 3)` | `3` | `3` | `3` | `3` | `3` | `1` |
| `(5, 5)` | `5` | `5` | `1` | `1` | `1` | `3` |
| `(6, 4)` | `6` | `4` | `2` | `0` | `0` | `4` |

##### Clean Commented C++ Code
```cpp
#include <algorithm>
#include <iostream>
using namespace std;

void print22(int n) {
    // Grid has (2*n - 1) rows and (2*n - 1) columns (0-indexed: 0 to 2*n - 2)
    for (int i = 0; i < 2 * n - 1; i++) {
        for (int j = 0; j < 2 * n - 1; j++) {
            // Compute distance from the current cell (i, j) to each of the 4 borders
            int top = i;
            int left = j;
            int right = (2 * n - 2) - j; // equivalent to ((2*n - 1) - 1) - j
            int down = (2 * n - 2) - i;  // equivalent to ((2*n - 1) - 1) - i

            // std::min(a, b) accepts two arguments, so nest calls for four values.
            // Subtract minimum border distance from n to restore the original pattern value.
            cout << (n - min(min(top, down), min(left, right)));
        }
        // Move to the next line after finishing all columns in the current row
        cout << endl;
    }
}

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
        print22(n);
    }
    return 0;
}
```

**Sample Input (`input.txt`):**
```text
1
4
```

**Verified Output (`output.txt`):**
```text
4444444
4333334
4322234
4321234
4322234
4333334
4444444
```

##### Time & Space Complexity
- **Time Complexity:** `O(n^2)` — Both outer and inner loops run `2 * n - 1` times, doing `O(1)` arithmetic and printing per cell: `(2n - 1)^2 = O(n^2)`.
- **Space Complexity:** `O(1)` — Only a constant number of integer variables (`top`, `left`, `right`, `down`, loop counters) are used; no 2D matrix is stored in memory.

#### Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| --- | --- | --- | --- |
| Border-Distance Formula (Optimal, on-the-fly print) | `O(n^2)` | `O(1)` | Simplest logic, zero extra memory, directly prints each cell in a single double loop. |

#### Edge Cases & Interview Pitfalls
- **Off-by-one error on `right` and `down`:** Since the grid size is `2 * n - 1`, the maximum valid 0-based index is `(2 * n - 1) - 1 = 2 * n - 2`. Using `(2 * n - 1) - j` instead of `(2 * n - 2) - j` shifts the right and bottom border distances up by 1 and breaks symmetry.
- **Row vs. Column variable swap:** Notice `top` and `down` depend on row index `i`, while `left` and `right` depend on column index `j`. Mixing `i` and `j` still happens to produce a symmetric square here, but conceptually keeping `top`/`down` tied to `i` and `left`/`right` tied to `j` avoids bugs in non-square grid problems.
- **Multi-argument `std::min` mistake:** Calling `min(top, down, left, right)` directly causes a compile error in C++ because the basic overload takes only two arguments. Nest them as `min(min(top, down), min(left, right))` (or pass an initializer list `min({top, down, left, right})` in C++11+).
- **Small input `n = 1`:** Loop runs `2 * 1 - 1 = 1` time for `i = 0, j = 0`. All four distances (`top`, `left`, `right`, `down`) equal `0`, so `1 - 0 = 1` is printed—handling the base case cleanly.
- **Formatting spaces between numbers:** Online judges vary on whether digits should be separated by spaces (e.g., `4 4 4` vs `444`). This implementation prints them adjacent (`cout << val;`), matching the Coding Ninjas problem statement shown at 81:12 (`4444444`). Always double-check output spacing requirements.

### Course Checkpoint: Completing 22/22 Patterns
At 81:14, Striver checks off the final pattern (**Pattern 22**) on the takeUforward *Must do Pattern Problems before starting DSA* sheet (`22/22` completed), concluding the foundational nested-loops and logic-building lecture.

---

## Overall Complexity Comparison

| Problem / Algorithm (Covered in This Final Chunk) | Time Complexity | Space Complexity | Key Technique |
| --- | --- | --- | --- |
| Pattern 22: Concentric Number Square (`print22`) | `O(n^2)` | `O(1)` | Reverse transformation (`n - val`) + minimum distance to 4 borders |

## Common Pitfalls & Edge Cases
- **Forgetting `-1` when converting size to last index:** For a grid of length `2 * n - 1`, 0-based indices stop at `2 * n - 2`. Subtracting `i` or `j` from `2 * n - 1` introduces an off-by-one error.
- **Incorrect `std::min` usage in C++:** The two-argument `min(a, b)` cannot take four comma-separated arguments directly; nest it or use an initializer list.
- **Allocating an unnecessary 2D matrix:** Pattern problems like Pattern 22 only ask you to print the result. Computing each cell directly from `(i, j)` keeps auxiliary space at `O(1)` instead of `O(n^2)`.
- **Mismatched output formatting:** Verify whether the judge expects digits with no separator (`4444444`) or space-separated digits (`4 4 4 4 4 4 4`).
- **Testing boundary case `n = 1`:** Always verify formulas at `n = 1` to ensure loop bounds (`i < 2 * n - 1`) and subtraction (`n - 0 = 1`) work without underflow or empty output.

## Quick Revision Summary
- Grid size for Pattern 22 is `(2 * n - 1) x (2 * n - 1)` with 0-based indices `0` to `2 * n - 2`.
- Transform the target pattern conceptually via `n - val` so the outer frame becomes `0` and inner rings increment by `1`.
- For any cell `(i, j)`, compute its 4 border distances: `top = i`, `left = j`, `right = (2 * n - 2) - j`, `down = (2 * n - 2) - i`.
- Print `n - min(min(top, down), min(left, right))` at each cell; no extra array is needed (`O(n^2)` time, `O(1)` space).

### Self-Test Q&A

**Q1. Why do we subtract `min(min(top, down), min(left, right))` from `n` instead of printing the minimum directly?**
<details><summary>Answer</summary>
The minimum distance to the four borders equals `0` on the outermost ring, `1` on the second ring, `2` on the third ring, and `n - 1` at the center. The target pattern is the exact inverse (`n` on the outermost ring down to `1` at the center). Subtracting the distance from `n` (`n - min_dist`) reverses the `n - val` transformation and produces the required values.
</details>

**Q2. For `n = 5`, what is the formula for `right` and `down` using 0-based indexing, and what is printed at the center cell?**
<details><summary>Answer</summary>
For `n = 5`, the grid side length is `2 * 5 - 1 = 9`, so the last valid index is `2 * 5 - 2 = 8`. Thus `right = 8 - j` and `down = 8 - i`. At the center cell `(4, 4)`, all four distances equal `4`, so the printed value is `5 - 4 = 1`.
</details>

**Q3. Why does Striver nest `min()` calls as `min(min(top, down), min(left, right))` in C++?**
<details><summary>Answer</summary>
The standard two-argument `std::min(a, b)` overload accepts only two parameters. Nesting two-argument calls compares all four distances in `O(1)` time without needing a temporary container or initializer list.
</details>