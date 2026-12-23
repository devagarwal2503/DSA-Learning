# Pattern Problems & Logic Building (Part 1: Rules & Patterns 1–10)

> **Sources:** [Watch on YouTube](https://www.youtube.com/watch?v=tNm_NNSB3_w&list=PLgUwDviBIf0oF6QL8m22w1hIDC1vJ_BHz&index=4) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/patterns-logic-building-for-beginners-with-easy-and-medium-problems?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1.3 | **Module:** Logic Building (Patterns) | **Type:** Mixed (Concept + DSA Problems)  
> **Key Topics:** `nested-loops`, `pattern-printing`, `logic-building`, `symmetry`, `test-cases`

---

## Part 1: 00:00:00 - 00:40:00

### Concept 1: Why Pattern Problems Matter in DSA

#### 1. Core Intuition & Why It Matters
A **pattern** is an arrangement that follows a predictable rule. Think of two relatable real-world examples:
* **Tiled Floor:** Every black tile is followed by a white tile, and every white tile is followed by a black tile. Even if part of the floor is covered, the rule lets you predict the next tile.
* **School Event Chairs:** The first row has `1` chair, the second has `2`, the third has `3`. Each new row adds one more chair than the previous row. Finding a rule that generalizes beyond the sample input is the core of logic building.

In Data Structures and Algorithms (DSA), whether you are solving **Dynamic Programming, Graphs, Trees, Arrays, or Binary Search**, one fundamental skill is universal: **mastery over loops**. Pattern problems make a program's loop decisions immediately visible on screen.

#### 2. Deep-Dive Breakdown
Every pattern problem forces you to answer two critical programming questions:
1. **How many times should an action repeat?** (Controlled by loop bounds)
2. **What should happen each time?** (Controlled by the loop body and row/column relationships)

```text
Pattern Thinking  --->  Mastery of Nested Loops  --->  Confident in DSA
                                                        (Arrays, DP, Graphs, Trees)
```

**What Pattern Problems Actually Teach:**
* **Nested Loops:** Each loop has a single, clear responsibility — the outer loop selects the row, and the inner loop handles printing across that row.
* **Using the Row Number:** The row index drives both *how many* items are printed and *what value* is printed (for example, choosing a starting digit `1` vs `0` based on odd/even rows).
* **Breaking Problems Down:** Complex shapes become trivial when decomposed into segments per row (e.g., `[spaces, stars, spaces]`).

#### 3. Common Pitfalls & Misconceptions
* **Interview Myth:** *Are pattern problems asked in top-tier product company interviews?* **No.** You will almost never be asked to print a star pyramid in a FAANG/top-tier interview (though service-based companies like TCS occasionally ask basic ones). They are strictly **training wheels for nested loops and logical thinking**.
* **Hardcoding Size:** A common beginner mistake is printing a fixed number of rows/columns (e.g., `4 x 4`) instead of parameterizing with `n`.
* **Using Total Rows Instead of Current Row:** Printing a rectangle (`4` stars on every row) when the problem asks for a triangle (`1` star on row 1, `2` on row 2, etc.) happens when the inner loop wrongly depends on total height `n` instead of the current row `i`.

---

### Concept 2: The 4 Universal Rules for Printing Any Pattern

#### 1. Core Intuition & Why It Matters
Almost every pattern problem in the world uses **nested loops** — typically two loops: an **outer loop** and an **inner loop**. Rather than guessing loop limits by trial and error, follow this deterministic 4-step framework.

#### 2. Deep-Dive Breakdown

```text
               Outer Loop (i) -> controls ROWS (lines)
                     |
                     v
        Row 0:   *   *   *   *
        Row 1:   *   *   *   *
        Row 2:   *   *   *   *
        Row 3:   *   *   *   *
                 ^   ^   ^   ^
                 |   |   |   |
               Inner Loop (j) -> controls COLUMNS (connected to i)
```

1. **Rule 1 (Outer Loop — Rows):** Count the total number of **lines (rows)**. This directly determines how many times the outer loop runs.
2. **Rule 2 (Inner Loop — Columns):** Focus on the **columns** for each row and **connect them somehow to the rows** (find a formula in terms of `i` and `n`).
3. **Rule 3 (Print Inside Inner Loop):** Print whatever symbol/value is required (e.g., `'*'`, numbers, alphabets) **inside the inner `for` loop**. Move to a new line (`cout << endl;`) right after the inner loop finishes.
4. **Rule 4 (Observe Symmetry — Optional):** For certain diamond or mirrored patterns, identify where the pattern flips symmetrically and adjust the formula or loop logic accordingly. *(Mandatory: Rules 1–3. Optional: Rule 4.)*

#### 3. Online Compilers & Multiple Test Cases
In coding interviews and online assessments (like Coding Ninjas CodeStudio), you **do not** write `int main()` or handle `cin`/`cout` input boilerplate. The platform hides the backend driver code, which typically looks like this:

```cpp
int main() {
    int t;          // number of test cases
    cin >> t;
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
        printPattern(n); // Only this function body is written by you!
    }
    return 0;
}
```

* Your function is executed across **hundreds or thousands of hidden test cases** (`t` times).
* **Watch Exact Formatting:** On online judges, missing a trailing space (printing `"*"` instead of `"* "`) causes **Wrong Answer** even when the shape looks correct.

---

### Problem 1: Rectangular Star Pattern (N-Forest)

#### 1. Problem Statement & Constraints
Given an integer `N`, print an `N x N` grid filled with `'*'` characters separated by spaces.

**Sample I/O (`N = 4`):**
```text
* * * *
* * * *
* * * *
* * * *
```

#### 2. Intuition & Pattern Recognition
Applying the 4 Rules for `N = 4` (0-based indexing):
* **Rule 1 (Rows):** `4` lines -> outer loop `i` runs from `0` to `n - 1`.
* **Rule 2 (Columns):**
  * Row `0` -> `4` stars
  * Row `1` -> `4` stars
  * Row `2` -> `4` stars
  * Row `3` -> `4` stars
  * Relation: Every row prints `n` columns -> inner loop `j` runs from `0` to `n - 1`.
* **Rule 3 (Print):** Print `"* "` inside the inner loop; print `endl` after the inner loop.
* **Rule 4 (Symmetry):** Not needed.

#### 3. Approach & Dry Run
**Trace Table (`N = 4`):**

| `i` (row) | `j` values visited | Output printed for row |
| :--- | :--- | :--- |
| `0` | `0, 1, 2, 3` | `* * * *` |
| `1` | `0, 1, 2, 3` | `* * * *` |
| `2` | `0, 1, 2, 3` | `* * * *` |
| `3` | `0, 1, 2, 3` | `* * * *` |
| `4` | Loop terminates (`4 < 4` is false) | — |

```cpp
void print1(int n) {
    // Outer loop for n rows
    for (int i = 0; i < n; i++) {
        // Inner loop for n columns in every row
        for (int j = 0; j < n; j++) {
            cout << "* ";
        }
        // Move to the next line after completing one row
        cout << endl;
    }
}
```
* **Time Complexity:** `O(N^2)` — two nested loops each running `N` times.
* **Space Complexity:** `O(1)` — no extra data structures used.

#### 4. Edge Cases & Interview Pitfalls
* **Reusing Outer Loop Variable:** Never use `i` as the inner loop variable (`for (int i = 0; ...)` inside another `i` loop); always use a distinct variable like `j`.
* **Missing Newline:** Forgetting `cout << endl;` after the inner loop prints all `N^2` stars on a single line.
* **Missing Space Between Stars:** Online judges like CodeStudio expect `"* "`, not `"*"`.

---

### Problem 2: Right-Angled Triangle Star Pattern (N/2-Forest)

#### 1. Problem Statement & Constraints
Given an integer `N`, print a right-angled triangle of stars with `N` rows.

**Sample I/O (`N = 5`):**
```text
*
* *
* * *
* * * *
* * * * *
```

#### 2. Intuition & Pattern Recognition
Applying the 4 Rules (0-based indexing):
* **Rule 1 (Rows):** `n` rows -> `i` from `0` to `n - 1`.
* **Rule 2 (Columns connected to rows):**
  * Row `0` -> `1` star
  * Row `1` -> `2` stars
  * Row `2` -> `3` stars
  * Row `3` -> `4` stars
  * Row `4` -> `5` stars
  * Relation: Each row `i` prints `i + 1` stars -> `j` runs from `0` to `j <= i`.
* **Rule 3 (Print):** Print `"* "` inside inner loop, `endl` outside.

#### 3. Approach & Dry Run
```cpp
void print2(int n) {
    for (int i = 0; i < n; i++) {
        // Number of columns equals (current row index + 1)
        for (int j = 0; j <= i; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```
* **Dry Run (`N = 3`):**
  * `i = 0`: `j = 0` -> `* `
  * `i = 1`: `j = 0, 1` -> `* * `
  * `i = 2`: `j = 0, 1, 2` -> `* * * `
* **Time Complexity:** `O(N^2)` — total prints = `1 + 2 + ... + N = N*(N+1)/2`.
* **Space Complexity:** `O(1)`.

---

### Problem 3: Right-Angled Number Pyramid (N-Triangles)

#### 1. Problem Statement & Constraints
Given `N`, print numbers from `1` to the current row number on each row.

**Sample I/O (`N = 5`):**
```text
1
1 2
1 2 3
1 2 3 4
1 2 3 4 5
```

#### 2. Intuition & Pattern Recognition
Using **1-based indexing** makes this super intuitive:
* **Row `i`** runs from `1` to `n`.
* **Column `j`** runs from `1` to `i`.
* Notice what is printed on each row: `1, 2, 3, ..., i` — which is literally the **inner loop variable `j`**!

#### 3. Approach & C++ Code
```cpp
void print3(int n) {
    // 1-based indexing simplifies printing numbers directly
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}
```
* **Time Complexity:** `O(N^2)`.
* **Space Complexity:** `O(1)`.

---

### Problem 4: Right-Angled Number Pyramid – II (Triangle)

#### 1. Problem Statement & Constraints
Given `N`, print `N` rows where row `i` prints the row number `i` repeated `i` times.

**Sample I/O (`N = 5`):**
```text
1
2 2
3 3 3
4 4 4 4
5 5 5 5 5
```

#### 2. Intuition & Pattern Recognition
Identical loop structure to Problem 3! The only difference is *what* gets printed: instead of printing column `j`, every position in row `i` prints the **row number `i`**.

#### 3. Approach & C++ Code
```cpp
void print4(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            // Print outer loop variable (row number) instead of j
            cout << i << " ";
        }
        cout << endl;
    }
}
```
* **Time Complexity:** `O(N^2)`.
* **Space Complexity:** `O(1)`.

---

### Problem 5: Inverted Right Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print an inverted right-angled triangle of stars with `N` rows.

**Sample I/O (`N = 5`):**
```text
* * * * *
* * * *
* * *
* *
*
```

#### 2. Intuition & Pattern Recognition
Using **1-based row indexing** (`i` from `1` to `n`) for `N = 5`:

| Row `i` | Stars Printed | Formula: `n - i + 1` |
| :--- | :--- | :--- |
| `1` | `5` | `5 - 1 + 1 = 5` |
| `2` | `4` | `5 - 2 + 1 = 4` |
| `3` | `3` | `5 - 3 + 1 = 3` |
| `4` | `2` | `5 - 4 + 1 = 2` |
| `5` | `1` | `5 - 5 + 1 = 1` |

* Note: If you use 0-based indexing for `i` (`0` to `n - 1`), the formula is simply `n - i`.

#### 3. Approach & C++ Code
```cpp
void print5(int n) {
    for (int i = 1; i <= n; i++) {
        // Number of columns decreases as row increases: (n - i + 1)
        for (int j = 0; j < n - i + 1; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```
* **Time Complexity:** `O(N^2)`.
* **Space Complexity:** `O(1)`.

---

### Problem 6: Inverted Numbered Right Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print `N` rows where row `i` (1-based) displays numbers from `1` to `N - i + 1`.

**Sample I/O (`N = 5`):**
```text
1 2 3 4 5
1 2 3 4
1 2 3
1 2
1
```

#### 2. Intuition & Pattern Recognition
Same inverted structure as Problem 5, using 1-based `j` running from `1` to `n - i + 1`, and printing `j` instead of `"* "`.

#### 3. Approach & C++ Code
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
* **Time Complexity:** `O(N^2)`.
* **Space Complexity:** `O(1)`.

---

### Problem 7: Star Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print a centered pyramid of stars with `N` rows.

**Sample I/O (`N = 5`):**
```text
    *    
   ***   
  *****  
 ******* 
*********
```

#### 2. Intuition & Pattern Recognition
Think of every row as having **3 distinct inner sections**: `[space, star, space]`. Total width per row is `2*n - 1` (`9` columns for `N = 5`).

With **0-based indexing** (`i` from `0` to `n - 1`, `N = 5`):

| Row `i` | Leading Spaces | Stars | Trailing Spaces |
| :--- | :--- | :--- | :--- |
| `0` | `4` | `1` | `4` |
| `1` | `3` | `3` | `3` |
| `2` | `2` | `5` | `2` |
| `3` | `1` | `7` | `1` |
| `4` | `0` | `9` | `0` |
| **Formula** | `n - i - 1` | `2*i + 1` | `n - i - 1` |

#### 3. Approach & C++ Code
Instead of one complex inner loop with `if-else`, break it cleanly into **three sequential inner loops**:
```cpp
void print7(int n) {
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces: n - i - 1
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        // 2. Stars: 2*i + 1
        for (int j = 0; j < 2 * i + 1; j++) {
            cout << "*";
        }
        // 3. Trailing spaces: n - i - 1
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```
* **Time Complexity:** `O(N^2)` — each of the `N` rows prints `2*N - 1` characters.
* **Space Complexity:** `O(1)`.

---

### Problem 8: Inverted Star Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print an inverted centered pyramid of stars with `N` rows.

**Sample I/O (`N = 5`):**
```text
*********
 ******* 
  *****  
   ***   
    *    
```

#### 2. Intuition & Pattern Recognition
Again decompose every row into `[space, star, space]` with **0-based indexing** (`N = 5`):

| Row `i` | Leading Spaces | Stars | Trailing Spaces |
| :--- | :--- | :--- | :--- |
| `0` | `0` | `9` | `0` |
| `1` | `1` | `7` | `1` |
| `2` | `2` | `5` | `2` |
| `3` | `3` | `3` | `3` |
| `4` | `4` | `1` | `4` |
| **Formula** | `i` | `2*n - (2*i + 1)` | `i` |

* **Formula Check:**
  * `i = 0`: `2*5 - (0 + 1) = 9` stars, `0` spaces.
  * `i = 2`: `2*5 - (4 + 1) = 5` stars, `2` spaces.
  * `i = 4`: `2*5 - (8 + 1) = 1` star, `4` spaces.

#### 3. Approach & C++ Code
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
* **Time Complexity:** `O(N^2)`.
* **Space Complexity:** `O(1)`.

---

### Problem 9: Diamond Star Pattern

#### 1. Problem Statement & Constraints
Given `N`, print a full diamond of `2*N` rows composed of a pyramid directly stacked on top of an inverted pyramid.

**Sample I/O (`N = 5`):**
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

#### 2. Intuition & Pattern Recognition
Don't reinvent the wheel! Observe that **Pattern 9 is simply Pattern 7 followed immediately by Pattern 8** (the middle line of `2*N - 1` stars repeats twice). Be smart and **compose functions** when possible.

#### 3. Approach & C++ Code
```cpp
void print9(int n) {
    print7(n); // Upper pyramid (N rows)
    print8(n); // Lower inverted pyramid (N rows)
}
```
* **Time Complexity:** `O(N^2)`.
* **Space Complexity:** `O(1)`.

---

### Problem 10: Half Diamond Star Pattern

#### 1. Problem Statement & Constraints
Given `N`, print a right-facing half diamond with `2*N - 1` rows (the middle row of `N` stars appears **only once**, unlike Pattern 9).

**Sample I/O (`N = 5`):**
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

#### 2. Intuition & Pattern Recognition
This is the **first problem that uses Rule 4 (Observe Symmetry)**!
Because the peak row appears only once, we cannot blindly stack two identical triangles. Instead:
* **Outer Loop (Rows):** Runs `2*n - 1` times (`i` from `1` to `2*n - 1`).
* **Symmetry Point:** Row `n` (`i == 5` when `n = 5`).

| Row `i` (`N = 5`) | Stars Needed | Formula |
| :--- | :--- | :--- |
| `1..5` (`i <= n`) | `1, 2, 3, 4, 5` | `stars = i` |
| `6` (`i > n`) | `4` | `2*5 - 6 = 4` |
| `7` (`i > n`) | `3` | `2*5 - 7 = 3` |
| `8` (`i > n`) | `2` | `2*5 - 8 = 2` |
| `9` (`i > n`) | `1` | `2*5 - 9 = 1` |

* **Key Insight:** `stars = i`; whenever `i > n`, flip to `stars = 2*n - i`.

#### 3. Approach & C++ Code
```cpp
void print10(int n) {
    for (int i = 1; i <= 2 * n - 1; i++) {
        int stars = i;
        // After the middle row (symmetry point), mirror the star count
        if (i > n) {
            stars = 2 * n - i;
        }
        for (int j = 1; j <= stars; j++) {
            cout << "*";
        }
        cout << endl;
    }
}
```
* **Time Complexity:** `O(N^2)` — `2*N - 1` rows with peak width `N`.
* **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
* **Forgetting `if (i > n)`:** Prints an expanding triangle of height `2*n - 1` instead of flipping back down.
* **Using `2*n` vs `2*n - 1` for Total Rows:** Use `2*n - 1` so the peak row appears once, not twice.

---

### Problem 11: Binary Number Triangle Pattern *(Introduced at 00:39:25)*

#### 1. Problem Statement & Constraints
Given `N`, print a right-angled triangle of alternating `1`s and `0`s with `N` rows.

**Sample I/O (`N = 5`):**
```text
1
0 1
1 0 1
0 1 0 1
1 0 1 0 1
```

#### 2. Setup Started in This Segment
* **Outer Loop:** `for (int i = 0; i < n; i++)` (`n` rows).
* Initial observation: Starting digit alternates by row parity — even rows (1-based rows `2, 4`) start with `0`, while odd rows (1-based rows `1, 3, 5`) start with `1`. *(Complete logic & dry run continued in Part 2.)*

---

## Part 2: 00:40:00 - 01:20:00

---

### Pattern 11: Binary Number Triangle (Continuation)

#### 1. Intuition & Pattern Recognition
This is a right-angled triangle (`0`-based rows `0` to `n-1`) alternating between `1` and `0`:
- Even rows (`i % 2 == 0`, i.e., rows `0, 2, 4...`) **start with `1`**.
- Odd rows (`i % 2 != 0`, i.e., rows `1, 3...`) **start with `0`**.
- Across columns within any row, the digit flips back and forth (`1 -> 0 -> 1 -> ...`). Instead of using an `if/else` toggle, we use the arithmetic flip formula: `start = 1 - start`.

```
For n = 5:
Row 0 (even -> starts 1): 1
Row 1 (odd  -> starts 0): 0 1
Row 2 (even -> starts 1): 1 0 1
Row 3 (odd  -> starts 0): 0 1 0 1
Row 4 (even -> starts 1): 1 0 1 0 1
```

#### 2. Approach
**Thought Process:**
1. Outer loop `i` runs from `0` to `n - 1`.
2. Before the inner loop, initialize `start = 1` if `i % 2 == 0`, else `start = 0`.
3. Inner loop `j` runs from `0` to `i` (inclusive).
4. Print `start`, then flip it using `start = 1 - start` (`1 - 1 = 0`, `1 - 0 = 1`).

**Dry Run (`n = 5`):**

| Row `i` | `i % 2 == 0` | Initial `start` | Inner iterations (`j = 0..i`) & Flips | Output |
|---|---|---|---|---|
| `0` | Yes | `1` | `j=0`: print `1` -> `0` | `1` |
| `1` | No | `0` | `j=0`: print `0` -> `1`, `j=1`: print `1` -> `0` | `0 1` |
| `2` | Yes | `1` | `j=0`: `1`, `j=1`: `0`, `j=2`: `1` | `1 0 1` |
| `3` | No | `0` | `j=0`: `0`, `j=1`: `1`, `j=2`: `0`, `j=3`: `1` | `0 1 0 1` |
| `4` | Yes | `1` | `j=0`: `1`, `j=1`: `0`, `j=2`: `1`, `j=3`: `0`, `j=4`: `1` | `1 0 1 0 1` |

**Clean Commented C++ Code:**
```cpp
void print11(int n) {
    int start = 1;
    for (int i = 0; i < n; i++) {
        // Even rows start with 1, odd rows start with 0
        if (i % 2 == 0) start = 1;
        else start = 0;

        for (int j = 0; j <= i; j++) {
            cout << start << " ";
            // Flip between 1 and 0 using math: 1 -> 0, 0 -> 1
            start = 1 - start;
        }
        cout << endl;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)` (total prints = `n * (n + 1) / 2`).
- **Space Complexity:** `O(1)`.

#### 3. Edge Cases & Interview Pitfalls
- **Off-by-one inner loop condition (`j < i` vs `j <= i`):** In the live demo, using `j < i` skipped printing row `0` completely and shifted all rows to start with `0` instead of `1`. Always double-check `j <= i` with `0`-based indexing.

---

### Pattern 12: Number Crown Pattern

#### 1. Problem Statement & Constraints
Given an integer `n`, print `n` rows where each row has:
1. Ascending numbers from `1` to `i`.
2. Spaces in the middle decreasing by `2` each row down to `0`.
3. Descending numbers from `i` back to `1`.

```
Sample for n = 4:
1      1
12    21
123  321
12344321
```

#### 2. Intuition & Pattern Recognition
Similar to Pattern 7 (`[space, star, space]`), this pattern splits into three parts per row: **`[numbers, space, numbers]`**.
- Using `1`-based indexing (`i = 1` to `n`):
  - **Left numbers:** `1` to `i` (`i` digits).
  - **Right numbers:** `i` down to `1` (`i` digits).
  - **Middle spaces:** Starts at `2 * (n - 1)` in row `1` and decreases by `2` each row (`6, 4, 2, 0` for `n = 4`).

#### 3. Approach
**Dry Run (`n = 4`, initial `space = 2 * (4 - 1) = 6`):**

| Row `i` | Left (`1..i`) | Middle Spaces | Right (`i..1`) | Next `space` (`space -= 2`) |
|---|---|---|---|---|
| `1` | `1` | `6` spaces | `1` | `4` |
| `2` | `12` | `4` spaces | `21` | `2` |
| `3` | `123` | `2` spaces | `321` | `0` |
| `4` | `1234` | `0` spaces | `4321` | `-2` (loop ends) |

**Clean Commented C++ Code:**
```cpp
void print12(int n) {
    // Initial spaces between the two halves for row 1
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
        space -= 2; // Reduce spaces by 2 for the next row
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)` (each row prints `2 * n` characters).
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- **Space formula derivation:** For `n = 4`, total width is `2 * n = 8`. On row `1`, `2` positions are filled by digits, leaving `2 * n - 2 = 2 * (n - 1) = 6` spaces.
- Avoid hardcoding the initial space value; always compute it in terms of `n`.

---

### Pattern 13: Increasing Number Triangle

#### 1. Problem Statement & Constraints
Given `n`, print a right-angled triangle of `n` rows filled with consecutive natural numbers starting from `1`.

```
Sample for n = 5:
1
2 3
4 5 6
7 8 9 10
11 12 13 14 15
```

#### 2. Intuition & Pattern Recognition
Row `i` (`1`-based) prints exactly `i` numbers. The only difference from a standard number triangle is that the value **persists and increments across rows**, so we maintain a counter variable `num = 1` outside the outer loop.

#### 3. Approach
**Clean Commented C++ Code:**
```cpp
void print13(int n) {
    int num = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << num << " ";
            num = num + 1; // Continuously increment across rows
        }
        cout << endl;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- Resetting `num = 1` inside the outer loop would repeat `1 2 3...` on every row instead of continuing globally.

---

### Pattern 14: Increasing Letter Triangle

#### 1. Problem Statement & Constraints
Given `n`, print a right-angled triangle of `n` rows where row `i` (`0`-based) prints uppercase letters starting from `'A'` up to the `(i + 1)`-th letter.

```
Sample for n = 5:
A
A B
A B C
A B C D
A B C D E
```

#### 2. Intuition & Pattern Recognition
Characters in C++ are stored numerically using **ASCII** values (`'A' = 65`, `'B' = 66`, `'C' = 67`, ...). Adding an integer `i` to `'A'` moves `i` positions forward in the alphabet:
- `'A' + 0` -> `'A'`
- `'A' + 1` -> `'B'`
- `'A' + 2` -> `'C'`

Thus, we can loop directly using a `char` variable: `for (char ch = 'A'; ch <= 'A' + i; ch++)`.

#### 3. Approach
**Clean Commented C++ Code:**
```cpp
void print14(int n) {
    for (int i = 0; i < n; i++) {
        // Inner loop iterates directly on characters using ASCII arithmetic
        for (char ch = 'A'; ch <= 'A' + i; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 15: Reverse Letter Triangle

#### 1. Problem Statement & Constraints
Given `n`, print an inverted right-angled triangle starting from `'A'` on every row, shrinking by one character per row.

```
Sample for n = 5:
A B C D E
A B C D
A B C
A B
A
```

#### 2. Intuition & Pattern Recognition
For `0`-based row `i`:
- Row `0` prints `5` chars: `'A'` to `'A' + 4` (`'E'`).
- Row `1` prints `4` chars: `'A'` to `'A' + 3` (`'D'`).
- General upper bound: **`'A' + (n - i - 1)`**.

#### 3. Approach
**Dry Run (`n = 5`):**

| Row `i` | `n - i - 1` | End Char (`'A' + (n - i - 1)`) | Output |
|---|---|---|---|
| `0` | `4` | `'E'` | `A B C D E` |
| `1` | `3` | `'D'` | `A B C D` |
| `2` | `2` | `'C'` | `A B C` |
| `3` | `1` | `'B'` | `A B` |
| `4` | `0` | `'A'` | `A` |

**Clean Commented C++ Code:**
```cpp
void print15(int n) {
    for (int i = 0; i < n; i++) {
        // Upper bound shrinks by 1 character each row
        for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- Writing `'A' + (n - i)` instead of `'A' + (n - i - 1)` causes an off-by-one error printing `A B C D E F` on row `0`.

---

### Pattern 16: Alpha-Ramp Pattern

#### 1. Problem Statement & Constraints
Given `n`, print a right-angled triangle where every element in row `i` (`0`-based) is the same character `'A' + i`.

```
Sample for n = 5:
A
B B
C C C
D D D D
E E E E E
```

#### 2. Intuition & Pattern Recognition
Compute `char ch = 'A' + i;` once per row before the inner loop, then print `ch` exactly `i + 1` times (`j = 0` to `i`).

#### 3. Approach
**Clean Commented C++ Code:**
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

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- Using `j < i` instead of `j <= i` skips printing `'A'` on row `0` (also encountered and fixed live in the lecture).

---

### Pattern 17: Alpha-Hill Pattern

#### 1. Problem Statement & Constraints
Given `n`, print a centered palindromic alphabet pyramid of `n` rows.

```
Sample for n = 5:
    A    
   ABA   
  ABCBA  
 ABCDCBA 
ABCDEDCBA
```

#### 2. Intuition & Pattern Recognition
Each row follows `[space, characters, space]` just like Pattern 7:
- **Leading spaces:** `n - i - 1`.
- **Total characters:** `2 * i + 1` (`1, 3, 5, 7, 9...`).
- **Trailing spaces:** `n - i - 1`.
- **Symmetry / Breakpoint:** Starting at `ch = 'A'`, characters increment up to the exact midpoint and decrement afterward.
  - Using `1`-based inner loop `j = 1` to `2 * i + 1`:
  - `breakpoint = (2 * i + 1) / 2`.
  - On iteration `j`: print `ch`, then if `j <= breakpoint` do `ch++`, else do `ch--`.

#### 3. Approach
**Dry Run for Row `i = 2` (`2*2 + 1 = 5` chars, `breakpoint = 5 / 2 = 2`):**

| `j` | Print `ch` | `j <= breakpoint (2)`? | Update `ch` |
|---|---|---|---|
| `1` | `A` | Yes | `B` (`ch++`) |
| `2` | `B` | Yes | `C` (`ch++`) |
| `3` | `C` | No | `B` (`ch--`) |
| `4` | `B` | No | `A` (`ch--`) |
| `5` | `A` | No | `@` (loop ends) |

Output for row `2`: `ABCBA`.

**Clean Commented C++ Code:**
```cpp
void print17(int n) {
    for (int i = 0; i < n; i++) {
        // 1. Leading spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }

        // 2. Characters with midpoint reversal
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

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 18: Alpha-Triangle Pattern

#### 1. Problem Statement & Constraints
Given `n = 5`, print a right-angled triangle starting from `'E'` on row `0`, stepping backward in start character each row while always ending at `'E'`.

```
Sample for n = 5:
E
D E
C D E
B C D E
A B C D E
```

#### 2. Intuition & Pattern Recognition
For `0`-based row `i`:
- **Starting character:** `'E' - i`.
- **Ending character:** `'E'`.

```
Row 0: 'E' - 0 .. 'E'  -> E
Row 1: 'E' - 1 .. 'E'  -> D E
Row 2: 'E' - 2 .. 'E'  -> C D E
Row 3: 'E' - 3 .. 'E'  -> B C D E
Row 4: 'E' - 4 .. 'E'  -> A B C D E
```

#### 3. Approach
**Clean Commented C++ Code:**
```cpp
void print18(int n) {
    for (int i = 0; i < n; i++) {
        // Starts from 'E' - i and walks up to 'E'
        for (char ch = 'E' - i; ch <= 'E'; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- Hardcoding `'E'` matches the problem statement for `n = 5`. For a generalized `n`, the ending letter would be `('A' + n - 1)` instead of `'E'`.

---

### Pattern 19: Symmetric-Void Pattern

#### 1. Problem Statement & Constraints
Given `n`, print a `2*n` row diamond-void rectangle using `[stars, spaces, stars]`.

```
Sample for n = 5:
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

#### 2. Intuition & Pattern Recognition
The pattern has exact horizontal symmetry across the center line (`2` identical middle rows `*        *`). Split into two separate `n`-row halves:
- **Upper Half (`i = 0` to `n - 1`):**
  - Stars on each side: `n - i` (`5, 4, 3, 2, 1`).
  - Spaces: Starts at `iniS = 0`, increases by `2` each row (`0, 2, 4, 6, 8`).
- **Lower Half (`i = 1` to `n`):**
  - Stars on each side: `i` (`1, 2, 3, 4, 5`).
  - Spaces: Starts at `iniS = 2 * n - 2`, decreases by `2` each row (`8, 6, 4, 2, 0`).

#### 3. Approach
**Clean Commented C++ Code:**
```cpp
void print19(int n) {
    // Upper half
    int iniS = 0;
    for (int i = 0; i < n; i++) {
        // Left stars
        for (int j = 1; j <= n - i; j++) cout << "*";
        // Middle spaces
        for (int j = 0; j < iniS; j++) cout << " ";
        // Right stars
        for (int j = 1; j <= n - i; j++) cout << "*";
        iniS += 2;
        cout << endl;
    }

    // Lower half (initial spaces = 2*n - 2, NOT hardcoded 8)
    iniS = 2 * n - 2;
    for (int i = 1; i <= n; i++) {
        // Left stars
        for (int j = 1; j <= i; j++) cout << "*";
        // Middle spaces
        for (int j = 0; j < iniS; j++) cout << " ";
        // Right stars
        for (int j = 1; j <= i; j++) cout << "*";
        iniS -= 2;
        cout << endl;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)` (`2*n` rows, each printing `2*n` chars).
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- **Hardcoding `iniS = 8` for lower half:** Initially typed during the lecture for `n = 5`, later corrected during Pattern 20 to `iniS = 2 * n - 2` so it works for any `n`.

---

### Pattern 20: Symmetric-Butterfly Pattern

#### 1. Problem Statement & Constraints
Given `n`, print a `2*n - 1` row butterfly pattern with a single shared middle row.

```
Sample for n = 5:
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

#### 2. Intuition & Pattern Recognition
Unlike Pattern 19, there is only **one** middle row of `2*n` stars (`**********`), so we cannot split into two identical `n`-row halves. Instead, combine the Pattern 10 technique with a dynamic space counter in a single loop `i = 1` to `2 * n - 1`:
- **Stars per side:** `stars = i`; once `i > n`, flip formula to `stars = 2 * n - i`.
- **Spaces:** Initialize `spaces = 2 * n - 2`. Print `spaces` characters.
- **Space update after printing each row:** If `i < n`, `spaces -= 2` (shrinking toward row `n`), else `spaces += 2` (expanding after row `n`).

#### 3. Approach
**Dry Run (`n = 5`, `2*n - 1 = 9` rows, initial `spaces = 8`):**

| Row `i` | `stars` | `spaces` printed | Update rule | Next `spaces` |
|---|---|---|---|---|
| `1` | `1` | `8` | `i < 5` -> `spaces -= 2` | `6` |
| `2` | `2` | `6` | `i < 5` -> `spaces -= 2` | `4` |
| `3` | `3` | `4` | `i < 5` -> `spaces -= 2` | `2` |
| `4` | `4` | `2` | `i < 5` -> `spaces -= 2` | `0` |
| `5` | `5` | `0` | `i >= 5` -> `spaces += 2` | `2` |
| `6` | `2*5-6 = 4` | `2` | `i >= 5` -> `spaces += 2` | `4` |
| `7` | `2*5-7 = 3` | `4` | `i >= 5` -> `spaces += 2` | `6` |
| `8` | `2*5-8 = 2` | `6` | `i >= 5` -> `spaces += 2` | `8` |
| `9` | `2*5-9 = 1` | `8` | `i >= 5` -> `spaces += 2` | `10` |

**Clean Commented C++ Code:**
```cpp
void print20(int n) {
    int spaces = 2 * n - 2;
    for (int i = 1; i <= 2 * n - 1; i++) {
        int stars = i;
        if (i > n) stars = 2 * n - i;

        // Left stars
        for (int j = 1; j <= stars; j++) cout << "*";
        // Middle spaces
        for (int j = 1; j <= spaces; j++) cout << " ";
        // Right stars
        for (int j = 1; j <= stars; j++) cout << "*";

        cout << endl;
        // Shrink spaces until middle row (i < n), then expand
        if (i < n) spaces -= 2;
        else spaces += 2;
    }
}
```

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- **Swapped `spaces += 2` / `spaces -= 2`:** Accidentally adding spaces before row `n` creates a distorted diamond-like shape (live-debugged and fixed in the video). Also make sure the condition is strict `i < n` so that on the middle row (`i == n`, where `spaces == 0`), it switches to `spaces += 2` for row `n + 1`.

---

### Pattern 21: Hollow Rectangle Pattern

#### 1. Problem Statement & Constraints
*(Note: The image shown on the takeUforward sheet had a formatting typo; the correct target from Coding Ninjas is a hollow square of size `n`.)*
Given `n`, print an `n x n` square with `*` on the borders and spaces strictly inside.

```
Sample for n = 4:
****
*  *
*  *
****
```

#### 2. Intuition & Pattern Recognition
A cell `(i, j)` in a `0`-based `n x n` grid lies on the **boundary** if and only if:
- Top row: `i == 0`
- Bottom row: `i == n - 1`
- Left column: `j == 0`
- Right column: `j == n - 1`

Print `*` on boundary cells and `" "` everywhere else.

#### 3. Approach
**Clean Commented C++ Code:**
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

**Complexity:**
- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

#### 4. Edge Cases & Interview Pitfalls
- **Typo in `else` branch:** Printing `"*"` instead of `" "` in the `else` branch yields a solid square (caught and corrected on first run).

---

### Pattern 22: The Number Pattern (Setup & Matrix Transformation)

#### 1. Problem Statement & Constraints
Given `n`, print a `(2*n - 1) x (2*n - 1)` matrix of concentric number rings starting with `n` on the outer border and decreasing to `1` at the center.

```
Sample for n = 4 (size 7 x 7):
4 4 4 4 4 4 4
4 3 3 3 3 3 4
4 3 2 2 2 3 4
4 3 2 1 2 3 4
4 3 2 2 2 3 4
4 3 3 3 3 3 4
4 4 4 4 4 4 4
```

#### 2. Intuition & Pattern Recognition (Matrix Transformation Trick)
Instead of generating the values directly, **subtract every element from `n`**: `new_val = n - val`.

```
Original (n = 4):       Transformed (n - val):
4 4 4 4 4 4 4           0 0 0 0 0 0 0
4 3 3 3 3 3 4           0 1 1 1 1 1 0
4 3 2 2 2 3 4    ==>    0 1 2 2 2 1 0
4 3 2 1 2 3 4           0 1 2 3 2 1 0
4 3 2 2 2 3 4           0 1 2 2 2 1 0
4 3 3 3 3 3 4           0 1 1 1 1 1 0
4 4 4 4 4 4 4           0 0 0 0 0 0 0
```

Now notice what each cell `(i, j)` in the transformed matrix represents! It is simply the **minimum distance from that cell to any of the four borders** of the `(2*n - 1) x (2*n - 1)` grid:
- **Top distance:** `top = i`
- **Left distance:** `left = j`
- **Right distance:** `right = (2 * n - 1) - 1 - j`
- **Bottom distance:** `bottom = (2 * n - 1) - 1 - i`

Once you have the minimum of these four distances (`new_val = min(min(top, bottom), min(left, right))`), reversing the transformation recovers the exact target cell: `val = n - new_val`.

*(Implementation continues at the start of Part 3.)*

---

### Summary Table of Patterns Covered in Part 2

| Approach | Time Complexity | Space Complexity | Trade-offs |
|---|---|---|---|
| Pattern 11 (Binary Triangle) | `O(n^2)` | `O(1)` | Simple arithmetic flip `start = 1 - start` |
| Pattern 12 (Number Crown) | `O(n^2)` | `O(1)` | Track `space = 2 * (n - 1)` decrementing by `2` |
| Pattern 13 (Increasing Numbers) | `O(n^2)` | `O(1)` | Global counter persisting outside outer loop |
| Pattern 14 (Increasing Letters) | `O(n^2)` | `O(1)` | Direct `char` loop using ASCII `'A' + i` |
| Pattern 15 (Reverse Letters) | `O(n^2)` | `O(1)` | Upper bound shrinks: `'A' + (n - i - 1)` |
| Pattern 16 (Alpha-Ramp) | `O(n^2)` | `O(1)` | Single `ch = 'A' + i` repeated `i + 1` times |
| Pattern 17 (Alpha-Hill) | `O(n^2)` | `O(1)` | Midpoint `breakpoint = (2 * i + 1) / 2` flips `ch++`/`ch--` |
| Pattern 18 (Alpha-Triangle) | `O(n^2)` | `O(1)` | Backward start character `'E' - i` up to `'E'` |
| Pattern 19 (Symmetric-Void) | `O(n^2)` | `O(1)` | Two symmetric `n`-row halves; dynamic `iniS = 2 * n - 2` |
| Pattern 20 (Symmetric-Butterfly) | `O(n^2)` | `O(1)` | Single `2*n - 1` loop with `stars` & `spaces` pivot at `n` |
| Pattern 21 (Hollow Square) | `O(n^2)` | `O(1)` | Boundary check: `i==0 || j==0 || i==n-1 || j==n-1` |

---

## Part 3: 01:20:00 - 01:22:00

### Pattern 22: Concentric Number Square (Code Implementation & Verification)

*(Continuing directly from the distance-matrix derivation in Part 2.)*

#### Intuition & Pattern Recognition

The core insight is **border-distance symmetry**. Instead of printing the concentric rings directly using complex nested conditionals, transform the target matrix by subtracting every cell's value from `n`:

- The resulting grid stores each cell's **minimum distance to any of the four boundaries** (`top`, `left`, `right`, `down`).
- For a given `n`, the grid has dimensions `(2*n - 1) x (2*n - 1)` using `0`-based indexing from `0` to `2*n - 2`.
- Once we know the minimum distance `d` from the nearest border for cell `(i, j)`, the original pattern value is simply `n - d`.

#### Optimal Approach: Four-Border Minimum Distance

##### Thought Process

For any cell at row `i` and column `j` in a `(2*n - 1) x (2*n - 1)` matrix:

1. **Top distance:** number of rows above the current cell -> `top = i`
2. **Left distance:** number of columns to the left of the current cell -> `left = j`
3. **Right distance:** distance from the last column index `(2*n - 1) - 1 = 2*n - 2` -> `right = (2*n - 2) - j`
4. **Bottom (down) distance:** distance from the last row index `(2*n - 1) - 1 = 2*n - 2` -> `down = (2*n - 2) - i`

Take the minimum of all four distances, subtract it from `n`, and print the result immediately without allocating a 2D array.

##### Step-by-Step Dry Run (`n = 4`)

Grid size: `2*4 - 1 = 7` rows and `7` columns (valid indices `0` through `6`, last index `2*4 - 2 = 6`).

```text
Step 1: Minimum Distance Matrix (d = min(top, down, left, right))

      j=0  1  2  3  4  5  6
i=0 |  0   0  0  0  0  0  0
i=1 |  0   1  1  1  1  1  0
i=2 |  0   1  2  2  2  1  0
i=3 |  0   1  2  3  2  1  0
i=4 |  0   1  2  2  2  1  0
i=5 |  0   1  1  1  1  1  0
i=6 |  0   0  0  0  0  0  0

Step 2: Final Output Matrix (val = n - d, where n = 4)

4444444
4333334
4322234
4321234
4322234
4333334
4444444
```

Sample cell checks:

| Cell `(i, j)` | `top = i` | `left = j` | `right = 6 - j` | `down = 6 - i` | `minDist` | Output `n - minDist` |
| --- | --- | --- | --- | --- | --- | --- |
| `(0, 3)` | `0` | `3` | `3` | `6` | `0` | `4 - 0 = 4` |
| `(2, 2)` | `2` | `2` | `4` | `4` | `2` | `4 - 2 = 2` |
| `(2, 5)` | `2` | `5` | `1` | `4` | `1` | `4 - 1 = 3` |
| `(3, 3)` | `3` | `3` | `3` | `3` | `3` | `4 - 3 = 1` |

##### Clean Commented C++ Code

```cpp
#include <algorithm>
#include <iostream>
using namespace std;

void print22(int n) {
    // Grid has (2*n - 1) rows and (2*n - 1) columns
    for (int i = 0; i < 2 * n - 1; i++) {
        for (int j = 0; j < 2 * n - 1; j++) {
            // Distance from all four borders of the square grid
            int top = i;
            int left = j;
            int right = (2 * n - 2) - j;
            int down = (2 * n - 2) - i;

            // std::min takes 2 arguments by default, so nest calls for 4 values
            int minDist = min(min(top, down), min(left, right));

            // Subtract minimum distance from n to restore the original pattern value
            cout << (n - minDist);
        }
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

Verified sample run (`input.txt` -> `output.txt`):

```text
Input:
1
4

Output:
4444444
4333334
4322234
4321234
4322234
4333334
4444444
```

##### Time & Space Complexity

- **Time Complexity:** `O((2*n - 1)^2)` = `O(n^2)` because we iterate through every cell in the `(2*n - 1) x (2*n - 1)` grid exactly once and do `O(1)` work per cell.
- **Space Complexity:** `O(1)` auxiliary space because every value is computed on the fly and printed directly without storing a matrix.

#### Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| --- | --- | --- | --- |
| Border-Distance Formula (Optimal) | `O(n^2)` | `O(1)` | Cleanest logic, zero extra memory, handles any `n >= 1` directly without branching |

#### Edge Cases & Interview Pitfalls

1. **Off-by-one last index error:** A grid of size `2*n - 1` has `0`-based indices from `0` to `(2*n - 1) - 1 = 2*n - 2`. Subtracting `j` or `i` from `2*n - 1` instead of `2*n - 2` shifts `right` and `down` distances by `+1` and breaks the right/bottom borders.
2. **Swapping `top`/`left` vs `i`/`j`:** Remember that row index `i` measures vertical distance (`top` and `down`), while column index `j` measures horizontal distance (`left` and `right`). In the video's quick whiteboard recap `top` and `left` were briefly labeled swapped, then corrected properly in code (`top = i`, `left = j`).
3. **`std::min` argument limit in C++:** Calling `min(top, down, left, right)` directly will fail to compile because the standard two-argument overload only accepts 2 values. Either nest calls `min(min(top, down), min(left, right))` or pass an initializer list `min({top, down, left, right})`.
4. **Boundary case `n = 1`:** `2*n - 1 = 1` and `2*n - 2 = 0`. For `(0, 0)`, all four distances equal `0`, so the output is correctly a single `1`.

---

## Overall Complexity Comparison

| Problem / Pattern Covered in This Segment | Grid / Output Dimensions | Time Complexity | Space Complexity |
| --- | --- | --- | --- |
| Pattern 22: Concentric Number Square | `(2*n - 1) x (2*n - 1)` | `O(n^2)` | `O(1)` |

---

## Common Pitfalls & Edge Cases

- **Last index calculation:** Always distinguish between grid **size** (`2*n - 1`) and **last valid index** (`2*n - 2`) when working with `0`-based loops.
- **Row vs. column distance mapping:** `i` controls vertical distances (`top`, `down`) and `j` controls horizontal distances (`left`, `right`).
- **C++ `std::min` usage:** Nest `min(min(a, b), min(c, d))` when comparing four scalars without an initializer list.
- **Forgetting to invert back:** Computing `minDist` gives the inner-to-outer `0..n-1` distance matrix; always print `n - minDist` to get the concentric `n..1` pattern.

---

## Quick Revision Summary

- **Core trick for concentric grids:** Think in terms of each cell's shortest distance to the four edges (`top`, `left`, `right`, `down`).
- **Exact formulas for `0`-based `(2*n - 1) x (2*n - 1)` grid:** `top = i`, `left = j`, `right = (2*n - 2) - j`, `down = (2*n - 2) - i`.
- **Final cell value:** `n - min(min(top, down), min(left, right))`.
- **Complexity:** `O(n^2)` time to print all `(2*n - 1)^2` cells and `O(1)` auxiliary space.
- **Milestone achieved:** All `22/22` foundational pattern problems in Striver's A2Z DSA Sheet are complete.

### Self-Test Q&A

1. **Why do we subtract `i` and `j` from `2*n - 2` instead of `2*n - 1`?**
   <details><summary>Answer</summary>Because the grid has `2*n - 1` rows and columns using `0`-based indexing, so the last valid row/column index is `(2*n - 1) - 1 = 2*n - 2`. At the bottom/right edge (`i` or `j` equals `2*n - 2`), the distance to that edge must be `0`.</details>

2. **What happens if you print `min(min(top, down), min(left, right))` directly without subtracting from `n`?**
   <details><summary>Answer</summary>You get an inverted concentric square where the outermost border consists of `0`s and the center element is `n - 1` instead of the outermost border being `n` and the center being `1`.</details>

3. **Why is the space complexity of `print22(int n)` equal to `O(1)` even though it prints a 2D pattern?**
   <details><summary>Answer</summary>Each cell's value is computed mathematically from `(i, j, n)` and streamed straight to `cout`. No 2D array or extra data structure proportional to `n` is allocated in memory.</details>