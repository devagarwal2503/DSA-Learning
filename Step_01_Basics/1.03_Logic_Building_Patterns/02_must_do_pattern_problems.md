# Must-Do Pattern Problems & Nested Loop Logic (Part 1)

> **Sources:** [Watch on YouTube](https://youtu.be/tNm_NNSB3_w) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/patterns-logic-building-for-beginners-with-hard-problems?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.03 Logic Building (Patterns) | **Type:** Mixed (Theory + DSA Problems)  
> **Key Topics:** `nested-loops`, `patterns`, `symmetry`, `dry-run`, `test-cases`

---

## Part 1: 00:00:00 - 00:40:00

### Why Pattern Problems Matter Before DSA

#### 1. Core Intuition & Why It Matters
A **pattern** is a structured arrangement that follows a deterministic rule. Think of chairs arranged for a school event: if the first row has 1 chair, the second has 2, and the third has 3, the rule immediately tells you that the fourth row will have 4 chairs. In programming, stars (`*`), digits, or characters replace chairs, and your loops decide what to print at every `(row, column)` position.

Across almost every major DSA topic—**Dynamic Programming**, **Graphs**, **Trees**, **Arrays**, and **Binary Search**—one construct appears universally: **loops**. If you cannot improvise with nested loops and trace how outer and inner loop variables interact, implementing algorithms in DSA becomes a major bottleneck.

#### 2. Deep-Dive Breakdown
1. **Interview Relevance:** Top-tier product-based companies rarely ask pattern-printing questions directly in interviews (though service-based companies like TCS occasionally do). Their real purpose is **muscle memory for loop control**.
2. **Breaking Hard Patterns Down:** When multiple rules interact in a single shape (e.g., stars on both sides with a growing space gap in the middle), looking at the whole shape at once is overwhelming. Comparing **two neighboring rows** and accounting for every character position (including blank spaces) reveals the exact mathematical rule.

---

### The 4-Step Universal Framework for Any Pattern

#### 1. Core Intuition & Why It Matters
Almost every pattern in the world can be solved systematically using **nested loops** (an outer loop controlling rows and one or more inner loops controlling columns). Instead of guessing loop bounds by trial and error, follow a repeatable 4-step checklist.

#### 2. Deep-Dive Breakdown

```text
Outer Loop (i)  ---> Controls the ROWS (lines top to bottom)
   |
   +--> Inner Loop(s) (j) ---> Controls the COLUMNS (characters left to right)
``` 

1. **Step 1 — Outer Loop (Count the Lines):** Count the total number of rows (lines) in the pattern. This directly determines the bounds of your outer `for` loop (`i`).
2. **Step 2 — Inner Loop (Connect Columns to Rows):** Focus on what happens in each column of a single row, and express the number of iterations (or printed values) as a function of the row index `i` and total size `N`.
3. **Step 3 — Print Inside the Inner Loop & Break Line:** Print the target character (`*`, number, space, or letter) inside the inner `for` loop. Right after the inner loop finishes (still inside the outer loop), print a newline (`cout << endl;`).
4. **Step 4 — Observe Symmetry (Optional):** For symmetric shapes (diamonds, half-diamonds, butterflies), identify the midpoint row where the growth rule flips into a shrinking rule. Many symmetric shapes can also be decomposed into an upper half and a lower half.

#### 3. Common Pitfalls & Misconceptions
- **Reusing the loop variable:** Always use a distinct variable (`j`) for the inner loop; reusing `i` corrupts the outer loop.
- **Forgetting `endl` after the inner loop:** Without a newline at the end of each outer-loop iteration, all rows collapse onto a single line.
- **Ignoring blank spaces:** Leading spaces are not "empty"; they are characters printed by their own inner loop before the stars/numbers.

---

### Online Compilers, Test Cases (`t`), and Formatting Rules

#### 1. Core Intuition & Why It Matters
In local editors (like VS Code), you write `int main()` and read `n` once. On online coding platforms (CodeStudio, LeetCode, GeeksforGeeks), `int main()` is hidden in the backend and runs your function against **multiple test cases**.

#### 2. Deep-Dive Breakdown
When an online judge executes your code, its hidden driver typically reads `t` (number of test cases) and calls your function `t` times with different values of `n`:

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

- **Input Example:**
```text
2
3
5
```
  Here `t = 2`, meaning the judge expects the `N = 3` pattern followed immediately by the `N = 5` pattern.
- **Formatting Sensitivity:** Online judges compare your `stdout` character-by-character against expected output. If the problem specifies `* ` (star followed by a space) instead of `*`, omitting the space causes a `Wrong Answer` even if the shape looks right.

---

### Pattern 1: Rectangular Star Pattern (`N-Forest`)

#### 1. Problem Statement & Constraints
Given an integer `N`, print an `N x N` grid filled with `*` (each star followed by a space on online judges like CodeStudio).
- **Sample Input:** `N = 4`
- **Sample Output:**
```text
* * * *
* * * *
* * * *
* * * *
```

#### 2. Intuition & Pattern Recognition
- **Outer loop (Rule 1):** `N` rows (`i = 0` to `N - 1`).
- **Inner loop (Rule 2):** Every single row prints `N` stars regardless of `i` (`0 -> 4`, `1 -> 4`, `2 -> 4`, `3 -> 4`). So `j` runs from `0` to `N - 1`.

#### 3. Optimal Approach
- **Step-by-Step Dry Run (`N = 4`):**
  - `i = 0`: `j` runs `0, 1, 2, 3` -> prints `* * * *`, then `endl`.
  - `i = 1`: `j` runs `0, 1, 2, 3` -> prints `* * * *`, then `endl`.
  - `i = 2`: `j` runs `0, 1, 2, 3` -> prints `* * * *`, then `endl`.
  - `i = 3`: `j` runs `0, 1, 2, 3` -> prints `* * * *`, then `endl`.
  - `i = 4`: outer loop terminates.

```cpp
void print1(int n) {
    // Outer loop for N rows
    for (int i = 0; i < n; i++) {
        // Inner loop for N columns per row
        for (int j = 0; j < n; j++) {
            cout << "* ";
        }
        // Move to the next line after completing one row
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — `N` rows with `N` operations each.
- **Space Complexity:** `O(1)` — no extra data structures used.

#### 4. Edge Cases & Interview Pitfalls
- Hardcoding `4` instead of `n` fails when the online judge tests `N = 3`, `N = 5`, etc.

---

### Pattern 2: Right-Angled Triangle Star Pattern (`N/2-Forest`)

#### 1. Problem Statement & Constraints
Given an integer `N`, print a lower-left right-angled triangle of `*` of height `N`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
*
* *
* * *
* * * *
* * * * *
```

#### 2. Intuition & Pattern Recognition
Connect columns to 0-based row index `i`:
- Row `0` -> `1` star (`j = 0` to `0`)
- Row `1` -> `2` stars (`j = 0` to `1`)
- Row `2` -> `3` stars (`j = 0` to `2`)
- Row `i` -> `i + 1` stars (`j = 0` to `i` inclusive)

#### 3. Optimal Approach
```cpp
void print2(int n) {
    for (int i = 0; i < n; i++) {
        // Print (i + 1) stars in row i
        for (int j = 0; j <= i; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — total stars printed is `1 + 2 + ... + N = N * (N + 1) / 2`.
- **Space Complexity:** `O(1)`.

---

### Pattern 3: Right-Angled Number Pyramid (`N-Triangles`)

#### 1. Problem Statement & Constraints
Given `N`, print `N` rows where row `i` (1-indexed) prints integers from `1` to `i`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1
1 2
1 2 3
1 2 3 4
1 2 3 4 5
```

#### 2. Intuition & Pattern Recognition
Using 1-based indexing simplifies number patterns:
- Outer loop `i` goes from `1` to `N`.
- Inner loop `j` goes from `1` to `i`.
- Notice that the value printed in each column is the column counter `j` itself (`1`, `2`, ..., `i`).

#### 3. Optimal Approach
```cpp
void print3(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 4: Right-Angled Number Pyramid - II (`Triangle`)

#### 1. Problem Statement & Constraints
Given `N`, print `N` rows where row `i` (1-indexed) prints the row number `i`, repeated `i` times.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1
2 2
3 3 3
4 4 4 4
5 5 5 5 5
```

#### 2. Intuition & Pattern Recognition
Identical loop structure to Pattern 3 (`i = 1` to `n`, `j = 1` to `i`), except the printed value is constant across a row and equals the row number `i` instead of `j`.

#### 3. Optimal Approach
```cpp
void print4(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << i << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 5: Inverted Right Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print an inverted right-angled triangle of `*` starting with `N` stars on the first row down to `1` star on the `N`-th row.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
* * * * *
* * * *
* * *
* *
*
```

#### 2. Intuition & Pattern Recognition
Connect columns to 1-based row index `i` (`N = 5`):
- Row `1` -> `5` stars (`5 - 1 + 1`)
- Row `2` -> `4` stars (`5 - 2 + 1`)
- Row `3` -> `3` stars (`5 - 3 + 1`)
- Row `4` -> `2` stars (`5 - 4 + 1`)
- Row `5` -> `1` star (`5 - 5 + 1`)

Formula for iterations in row `i`: `n - i + 1`.

#### 3. Optimal Approach
```cpp
void print5(int n) {
    for (int i = 1; i <= n; i++) {
        // Run inner loop (n - i + 1) times
        for (int j = 0; j < n - i + 1; j++) {
            cout << "* ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — prints `N + (N - 1) + ... + 1 = N * (N + 1) / 2` stars.
- **Space Complexity:** `O(1)`.

---

### Pattern 6: Inverted Numbered Right Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print `N` rows where row `i` (1-indexed) prints numbers from `1` to `N - i + 1`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1 2 3 4 5
1 2 3 4
1 2 3
1 2
1
```

#### 2. Intuition & Pattern Recognition
Same inverted iteration count (`n - i + 1`) as Pattern 5, but start `j` at `1` (`j = 1` to `n - i + 1`) and print `j`.

#### 3. Optimal Approach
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
- **Space Complexity:** `O(1)`.

---

### Pattern 7: Star Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print a centered pyramid of stars of height `N`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
    *    
   ***   
  *****  
 ******* 
*********
```

#### 2. Intuition & Pattern Recognition
For `N = 5`, the widest row has `9` columns. Every row `i` (0-indexed from `0` to `N - 1`) is composed of three sequential parts: `[leading spaces, stars, trailing spaces]`:

| Row `i` | Leading Spaces (`n - i - 1`) | Stars (`2 * i + 1`) | Trailing Spaces (`n - i - 1`) |
| :--- | :---: | :---: | :---: |
| `0` | `4` | `1` | `4` |
| `1` | `3` | `3` | `3` |
| `2` | `2` | `5` | `2` |
| `3` | `1` | `7` | `1` |
| `4` | `0` | `9` | `0` |

- **Rule:** Inside the outer loop, run **three consecutive inner loops**: one for leading spaces, one for stars, and one for trailing spaces.

#### 3. Optimal Approach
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

- **Time Complexity:** `O(N^2)` — each of the `N` rows prints `2 * N - 1` characters.
- **Space Complexity:** `O(1)`.

---

### Pattern 8: Inverted Star Pyramid

#### 1. Problem Statement & Constraints
Given `N`, print an inverted centered pyramid of stars of height `N`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
*********
 ******* 
  *****  
   ***   
    *    
```

#### 2. Intuition & Pattern Recognition
Using 0-based row index `i` (`0` to `N - 1`) for `N = 5`:

| Row `i` | Leading Spaces (`i`) | Stars (`2 * n - (2 * i + 1)`) | Trailing Spaces (`i`) |
| :--- | :---: | :---: | :---: |
| `0` | `0` | `9` (`10 - 1`) | `0` |
| `1` | `1` | `7` (`10 - 3`) | `1` |
| `2` | `2` | `5` (`10 - 5`) | `2` |
| `3` | `3` | `3` (`10 - 7`) | `3` |
| `4` | `4` | `1` (`10 - 9`) | `4` |

Since Pattern 7 had `2 * i + 1` stars increasing from `1`, subtracting `2 * i + 1` from `2 * n` reverses the star count cleanly.

#### 3. Optimal Approach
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
- **Space Complexity:** `O(1)`.

---

### Pattern 9: Diamond Star Pattern

#### 1. Problem Statement & Constraints
Given `N`, print a `2 * N` row diamond formed by an upright pyramid of height `N` stacked directly above an inverted pyramid of height `N`.
- **Sample Input:** `N = 5`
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

#### 2. Intuition & Pattern Recognition
Notice that the middle two rows (row 5 and row 6) both have `2 * N - 1` stars—the exact same width. Therefore, this pattern is literally **Pattern 7 followed by Pattern 8**. Instead of rewriting all loops from scratch, you can compose `print7(n)` and `print8(n)`.

#### 3. Optimal Approach
```cpp
void print9(int n) {
    // Top half: upright pyramid
    print7(n);
    // Bottom half: inverted pyramid
    print8(n);
}
```

- **Time Complexity:** `O(N^2)` — two sequential `O(N^2)` calls.
- **Space Complexity:** `O(1)`.

---

### Pattern 10: Half Diamond Star Pattern

#### 1. Problem Statement & Constraints
Given `N`, print a half-diamond of `2 * N - 1` rows where stars increase from `1` to `N`, then decrease back to `1`.
- **Sample Input:** `N = 5`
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

#### 2. Intuition & Pattern Recognition
Unlike Pattern 9, the peak row (`5` stars) is **not repeated**—there is only one row of length `N`. This is where **Rule 4 (Observe Symmetry)** shines:
- Total rows: `2 * N - 1` (1-indexed `i = 1` to `2 * N - 1`).
- Symmetry pivot at `i = N`:
  - For `i <= N`: `stars = i` (`1, 2, 3, 4, 5`).
  - For `i > N`: `stars = 2 * N - i` (`4, 3, 2, 1`).

| Row `i` (`N = 5`) | Condition | `stars` |
| :---: | :---: | :---: |
| `1..5` | `i <= 5` | `1, 2, 3, 4, 5` |
| `6` | `i > 5` | `10 - 6 = 4` |
| `7` | `i > 5` | `10 - 7 = 3` |
| `8` | `i > 5` | `10 - 8 = 2` |
| `9` | `i > 5` | `10 - 9 = 1` |

#### 3. Optimal Approach
```cpp
void print10(int n) {
    // Outer loop runs for 2*n - 1 rows
    for (int i = 1; i <= 2 * n - 1; i++) {
        int stars = i;
        // Flip star count after crossing the midpoint row n
        if (i > n) stars = 2 * n - i;
        for (int j = 1; j <= stars; j++) {
            cout << "*";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` — prints `N^2` total stars across `2 * N - 1` rows.
- **Space Complexity:** `O(1)`.

---

### Pattern 11: Binary Number Triangle Pattern (Setup)

#### 1. Problem Statement & Constraints
Given `N`, print a right-angled triangle of `N` rows consisting of alternating `1`s and `0`s.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1
0 1
1 0 1
0 1 0 1
1 0 1 0 1
```

#### 2. Initial Setup (Continued in Part 2)
- **Outer loop (Rule 1):** `N` rows (`i = 0` to `N - 1`).
- **Observation:** Even-indexed rows (`0, 2, 4`) start with `1`, while odd-indexed rows (`1, 3`) start with `0`, and each subsequent column flips the bit (`1 -> 0` or `0 -> 1`).

```cpp
void print11(int n) {
    for (int i = 0; i < n; i++) {
        // Inner toggling logic is covered in Part 2
    }
}
```

---

## Part 2: 00:40:00 - 01:20:00

### Pattern 11 (Continuation): Binary Number Triangle

#### Intuition & Pattern Recognition
Picking up from the row-index observation in the binary triangle (`1`s and `0`s):
- **0th row** starts with `1`.
- **1st row** starts with `0`.
- **2nd row** starts with `1`.
- **3rd row** starts with `0`.
- **4th row** starts with `1`.

All **even-indexed rows** (`i % 2 == 0` in 0-based indexing) start with `1`, and all **odd-indexed rows** start with `0`. Within each row, every subsequent element simply flips between `1` and `0` using `start = 1 - start` (`1 - 1 = 0`, `1 - 0 = 1`).

```text
i = 0 (even): 1
i = 1 (odd) : 0 1
i = 2 (even): 1 0 1
i = 3 (odd) : 0 1 0 1
i = 4 (even): 1 0 1 0 1
```

#### Optimal Approach
- **Thought Process:**
  1. Run the outer loop `i` from `0` to `n - 1`.
  2. Determine `start`: if `i % 2 == 0`, set `start = 1`; else set `start = 0`.
  3. Run the inner loop `j` from `0` to `i` (inclusive) to match the right-angled triangle shape.
  4. Print `start` and toggle it with `start = 1 - start`.

```cpp
void print11(int n) {
    int start = 1;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) start = 1;
        else start = 0;

        for (int j = 0; j <= i; j++) {
            cout << start << " ";
            start = 1 - start;
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)` (prints `1 + 2 + ... + N = N * (N + 1) / 2` values).
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Off-by-one loop condition:** Using `j < i` instead of `j <= i` skips printing the 0th row (`1`) and shifts all subsequent rows.

---

### Pattern 12: Number Crown Pattern

#### Problem Statement & Constraints
Given an integer `n`, print a symmetric number crown of `n` rows.

**Sample Output (`n = 4`):**
```text
1      1
12    21
123  321
12344321
```

#### Intuition & Pattern Recognition
Each row follows the structure `[numbers, spaces, numbers]`:
- Left numbers increase from `1` to `i`.
- Middle spaces decrease by `2` on every row, starting from `2 * (n - 1)` on row `1` and reaching `0` on row `n`.
- Right numbers mirror the left side, decreasing from `i` down to `1`.

#### Optimal Approach
- **Dry Run (`n = 4`):**

| Row (`i`) | Left Numbers (`1..i`) | Middle Spaces (`space`) | Right Numbers (`i..1`) |
| :--- | :--- | :--- | :--- |
| `1` | `1` | `6` (`2 * (4 - 1)`) | `1` |
| `2` | `12` | `4` (`6 - 2`) | `21` |
| `3` | `123` | `2` (`4 - 2`) | `321` |
| `4` | `1234` | `0` (`2 - 2`) | `4321` |

```cpp
void print12(int n) {
    int space = 2 * (n - 1);
    for (int i = 1; i <= n; i++) {
        // Left numbers
        for (int j = 1; j <= i; j++) {
            cout << j;
        }
        // Middle spaces
        for (int j = 1; j <= space; j++) {
            cout << " ";
        }
        // Right numbers
        for (int j = i; j >= 1; j--) {
            cout << j;
        }
        cout << endl;
        space -= 2;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 13: Increasing Number Triangle

#### Problem Statement & Constraints
Given `n`, print a right-angled triangle of `n` rows where numbers increase continuously starting from `1`.

**Sample Output (`n = 5`):**
```text
1
2 3
4 5 6
7 8 9 10
11 12 13 14 15
```

#### Intuition & Pattern Recognition
Row `i` (1-based) contains `i` elements, just like a standard right-angled triangle. Instead of resetting the printed value on each row, maintain a persistent counter `num = 1` outside the outer loop and increment it after every print.

#### Optimal Approach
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
- **Space Complexity:** `O(1)`.

---

### Pattern 14: Increasing Letter Triangle

#### Problem Statement & Constraints
Given `n`, print `n` rows of uppercase alphabets starting from `'A'` on every row.

**Sample Output (`n = 5`):**
```text
A
A B
A B C
A B C D
A B C D E
```

#### Intuition & Pattern Recognition
Characters in C++ can be incremented and compared directly via their **ASCII** values (`'A' + 0 == 'A'`, `'A' + 2 == 'C'`). Using 0-based row indexing `i = 0` to `n - 1`, the inner loop runs a `char` variable `ch` from `'A'` up to `'A' + i`.

#### Optimal Approach
```cpp
void print14(int n) {
    for (int i = 0; i < n; i++) {
        for (char ch = 'A'; ch <= 'A' + i; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 15: Reverse Letter Triangle

#### Problem Statement & Constraints
Given `n`, print an inverted right-angled triangle of uppercase alphabets starting from `'A'`.

**Sample Output (`n = 5`):**
```text
A B C D E
A B C D
A B C
A B
A
```

#### Intuition & Pattern Recognition
For `n = 5`:
- Row `i = 0`: prints `'A'` to `'E'` (`'A' + 4`, i.e., `'A' + (5 - 0 - 1)`).
- Row `i = 1`: prints `'A'` to `'D'` (`'A' + 3`, i.e., `'A' + (5 - 1 - 1)`).

In general, row `i` loops `ch` from `'A'` to `'A' + (n - i - 1)`.

#### Optimal Approach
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
- **Space Complexity:** `O(1)`.

---

### Pattern 16: Alpha-Ramp Pattern

#### Problem Statement & Constraints
Given `n`, print a right-angled triangle where every element in row `i` (0-based) is the character `'A' + i`.

**Sample Output (`n = 5`):**
```text
A
B B
C C C
D D D D
E E E E E
```

#### Intuition & Pattern Recognition
Compute the row character once per row (`char ch = 'A' + i;`) and print it `i + 1` times (`j = 0` to `j <= i`).

#### Optimal Approach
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
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- Writing `j < i` instead of `j <= i` leaves the first row (`A`) blank.

---

### Pattern 17: Alpha-Hill Pattern

#### Problem Statement & Constraints
Given `n`, print a centered palindrome pyramid of alphabets.

**Sample Output (`n = 5`):**
```text
    A    
   ABA   
  ABCBA  
 ABCDCBA 
ABCDEDCBA
```

#### Intuition & Pattern Recognition
This shares the exact `[space, characters, space]` layout of Pattern 7:
- Leading and trailing spaces per row `i` (0-based): `n - i - 1`.
- Total characters per row: `2 * i + 1`.
- **Symmetry Breakpoint:** Characters start at `'A'`, increment up to the middle character, and decrement back to `'A'`. For `2 * i + 1` characters (1-indexed `j = 1` to `2 * i + 1`), the midpoint is `breakpoint = (2 * i + 1) / 2`.
  - Example (`i = 2`, `5` chars): `breakpoint = 5 / 2 = 2`.
    - `j = 1`: print `'A'`, `1 <= 2` -> `ch++` (`'B'`)
    - `j = 2`: print `'B'`, `2 <= 2` -> `ch++` (`'C'`)
    - `j = 3`: print `'C'`, `3 > 2` -> `ch--` (`'B'`)
    - `j = 4`: print `'B'`, `4 > 2` -> `ch--` (`'A'`)
    - `j = 5`: print `'A'`, `5 > 2` -> `ch--`

#### Optimal Approach
```cpp
void print17(int n) {
    for (int i = 0; i < n; i++) {
        // Leading spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }

        // Characters
        char ch = 'A';
        int breakpoint = (2 * i + 1) / 2;
        for (int j = 1; j <= 2 * i + 1; j++) {
            cout << ch;
            if (j <= breakpoint) ch++;
            else ch--;
        }

        // Trailing spaces
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

---

### Pattern 18: Alpha-Triangle Pattern

#### Problem Statement & Constraints
Given `n` (e.g., `n = 5`), print a right-angled triangle starting from `'E'` and stepping backward by one letter per row.

**Sample Output (`n = 5`):**
```text
E
D E
C D E
B C D E
A B C D E
```

#### Intuition & Pattern Recognition
In 0-based row indexing (`i = 0` to `n - 1`):
- Row `0`: `'E'` to `'E'` (`'E' - 0` to `'E'`)
- Row `1`: `'D'` to `'E'` (`'E' - 1` to `'E'`)
- Row `2`: `'C'` to `'E'` (`'E' - 2` to `'E'`)

Each row starts at `'E' - i` and increments `ch++` up to `'E'`.

#### Optimal Approach
```cpp
void print18(int n) {
    for (int i = 0; i < n; i++) {
        for (char ch = 'E' - i; ch <= 'E'; ch++) {
            cout << ch << " ";
        }
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- Hardcoding `'E'` assumes `n = 5`. If `n` varies, replace `'E'` with `('A' + n - 1)` so the starting character adapts dynamically.

---

### Pattern 19: Symmetric-Void Pattern

#### Problem Statement & Constraints
Given `n`, print a `2 * n`-row hollow diamond frame of stars.

**Sample Output (`n = 5`):**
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
The pattern splits cleanly into two symmetric halves of `n` rows each, where every row has `[stars, spaces, stars]`:
- **Top Half (`i = 0` to `n - 1`):** Stars per side = `n - i`. Spaces start at `iniS = 0` and increase by `2` each row (`0, 2, 4, 6, 8`).
- **Bottom Half (`i = 1` to `n`):** Stars per side = `i`. Spaces start at `iniS = 2 * n - 2` (e.g., `8` for `n = 5`) and decrease by `2` each row (`8, 6, 4, 2, 0`).

#### Optimal Approach
```cpp
void print19(int n) {
    // Top half
    int iniS = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 1; j <= n - i; j++) cout << "*";
        for (int j = 0; j < iniS; j++) cout << " ";
        for (int j = 1; j <= n - i; j++) cout << "*";
        iniS += 2;
        cout << endl;
    }

    // Bottom half
    iniS = 2 * n - 2;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) cout << "*";
        for (int j = 0; j < iniS; j++) cout << " ";
        for (int j = 1; j <= i; j++) cout << "*";
        iniS -= 2;
        cout << endl;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- Hardcoding `iniS = 8` for the bottom half only works for `n = 5`; always use `iniS = 2 * n - 2`.

---

### Pattern 20: Symmetric-Butterfly Pattern

#### Problem Statement & Constraints
Given `n`, print a `2 * n - 1`-row butterfly pattern.

**Sample Output (`n = 5`):**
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
Unlike Pattern 19, the middle row (`**********`) appears **only once**, so there are `2 * n - 1` rows (`i = 1` to `2 * n - 1`), just like Pattern 10:
- **Stars per side:** `stars = i` when `i <= n`; once `i > n`, `stars = 2 * n - i`.
- **Middle Spaces:** Start at `spaces = 2 * n - 2`.
  - While `i < n`, `spaces -= 2`.
  - Once `i >= n`, `spaces += 2`.

#### Optimal Approach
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
        if (i < n) spaces -= 2;
        else spaces += 2;
    }
}
```

- **Time Complexity:** `O(N^2)`.
- **Space Complexity:** `O(1)`.

#### Edge Cases & Interview Pitfalls
- **Reversed space update:** Updating `spaces += 2` when `i < n` and `spaces -= 2` when `i >= n` expands the gap on the top half instead of closing it toward the middle row.

---

### Pattern 21: Hollow Rectangle / Square Pattern

#### Problem Statement & Constraints
Given `n`, print an `n x n` hollow square of stars.

**Sample Output (`n = 4`):**
```text
****
*  *
*  *
****
```

#### Intuition & Pattern Recognition
Think of the `n x n` output as a 2D grid with `0 <= i < n` and `0 <= j < n`. Stars appear **only on the four boundaries**:
- Top row: `i == 0`
- Bottom row: `i == n - 1`
- Left column: `j == 0`
- Right column: `j == n - 1`

All interior cells print a space `" "`.

#### Optimal Approach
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
- **Space Complexity:** `O(1)`.

---

### Pattern 22 (In Progress): The Number Pattern

#### Problem Statement & Constraints
Given `n`, print concentric square rings of numbers decreasing from `n` on the outer border to `1` at the center.

**Sample Output (`n = 4`):**
```text
4 4 4 4 4 4 4
4 3 3 3 3 3 4
4 3 2 2 2 3 4
4 3 2 1 2 3 4
4 3 2 2 2 3 4
4 3 3 3 3 3 4
4 4 4 4 4 4 4
```

#### Intuition & Pattern Recognition
1. **Grid Dimensions:** Both rows and columns run from `0` to `2 * n - 2` (total `2 * n - 1` rows and `2 * n - 1` columns; for `n = 4`, a `7 x 7` matrix).
2. **Subtraction Transformation Trick:** Subtract every cell value from `n` (`newM = n - curVal`). For `n = 4`, this converts the matrix into:

```text
0 0 0 0 0 0 0
0 1 1 1 1 1 0
0 1 2 2 2 1 0
0 1 2 3 2 1 0
0 1 2 2 2 1 0
0 1 1 1 1 1 0
0 0 0 0 0 0 0
```

Once we compute `newM` at any cell `(i, j)`, we recover the original value as `curVal = n - newM`.

3. **Distance-from-Border Derivation (in progress at 01:20:00):** Notice that `newM` at cell `(i, j)` is the **minimum distance** from `(i, j)` to any of the four borders of the `(2 * n - 1) x (2 * n - 1)` matrix:
   - `top = i`
   - `left = j`
   - `right = (2 * n - 1) - 1 - j`
   - `bottom = (2 * n - 1) - 1 - i`

*(The final `min` expression and C++ implementation continue in Part 3.)*

---

## Part 3: 01:20:00 - 01:22:00

### Pattern 22: Concentric Number Square (Continued)

#### Intuition & Pattern Recognition (Distance Transformation)

Picking up from the whiteboard derivation, instead of trying to print the concentric rings (`n` down to `1`) directly with complex conditionals, we transform the problem into finding the **minimum distance to any of the four boundaries** of the `(2*n - 1) x (2*n - 1)` grid:

1. For any cell `(i, j)` in a `0`-indexed grid of size `(2*n - 1) x (2*n - 1)`, the last valid row/column index is `(2*n - 1) - 1 = 2*n - 2`.
2. Compute the four boundary distances:
   - `top = i`
   - `left = j`
   - `right = (2*n - 2) - j`
   - `down = (2*n - 2) - i`
3. Taking `curr_val = min(top, down, left, right)` produces a transformed matrix where the outermost border is `0`, the next inner ring is `1`, and the center is `n - 1`.
4. Subtracting this distance from `n` (`n - curr_val`) maps `0 -> n`, `1 -> n - 1`, ..., `n - 1 -> 1`, yielding the exact target pattern.

#### Optimal Approach: Boundary Distance Calculation

##### Step-by-Step Dry Run (`n = 4`)

For `n = 4`, the grid size is `2*4 - 1 = 7` (indices `0` through `6`, so `2*n - 2 = 6`).

```text
Transformed Matrix (min distance)        Final Output (n - min distance)
      j: 0 1 2 3 4 5 6                         j: 0 1 2 3 4 5 6
i=0:     0 0 0 0 0 0 0                   i=0:     4 4 4 4 4 4 4
i=1:     0 1 1 1 1 1 0                   i=1:     4 3 3 3 3 3 4
i=2:     0 1 2 2 2 1 0        n - val    i=2:     4 3 2 2 2 3 4
i=3:     0 1 2 3 2 1 0       ========>   i=3:     4 3 2 1 2 3 4
i=4:     0 1 2 2 2 1 0                   i=4:     4 3 2 2 2 3 4
i=5:     0 1 1 1 1 1 0                   i=5:     4 3 3 3 3 3 4
i=6:     0 0 0 0 0 0 0                   i=6:     4 4 4 4 4 4 4
```

Sample cell trace for `(i = 2, j = 3)`:
- `top = 2`
- `left = 3`
- `right = 6 - 3 = 3`
- `down = 6 - 2 = 4`
- `min(min(2, 4), min(3, 3)) = min(2, 3) = 2`
- Printed value: `4 - 2 = 2`

##### Clean Commented C++ Code

```cpp
#include <algorithm>
#include <iostream>
using namespace std;

void print22(int n) {
    // Grid has (2*n - 1) rows and (2*n - 1) columns
    for (int i = 0; i < 2 * n - 1; i++) {
        for (int j = 0; j < 2 * n - 1; j++) {
            // Distances from the 4 boundaries (last index is 2*n - 2)
            int top = i;
            int left = j;
            int right = (2 * n - 2) - j;
            int down = (2 * n - 2) - i;

            // std::min takes 2 arguments, so nest calls to get the minimum of 4
            int minDist = min(min(top, down), min(left, right));

            // Subtract from n to invert the distance matrix into the target pattern
            cout << (n - minDist);
        }
        cout << endl;
    }
}
```

##### Time & Space Complexity
- **Time Complexity:** `O((2*n - 1)^2)` which simplifies to `O(N^2)`, since every cell in the `(2*n - 1) x (2*n - 1)` grid is visited once with `O(1)` work per cell.
- **Space Complexity:** `O(1)` auxiliary space, as no extra 2D matrix is stored in memory; values are computed on the fly.

#### Edge Cases & Interview Pitfalls
- **Off-by-one boundary index:** Using `2*n - 1` instead of `2*n - 2` when computing `right` and `down` will shift the distances by 1 and break symmetry. Remember that `2*n - 1` is the *count* of rows/columns, so the maximum `0`-based index is `(2*n - 1) - 1 = 2*n - 2`.
- **C++ `std::min` argument limit:** `std::min(a, b)` only accepts two arguments (unless using an initializer list `min({top, down, left, right})`). Nesting `min(min(top, down), min(left, right))` avoids compilation errors across all C++ standards.
- **Small input (`n = 1`):** When `n = 1`, `2*n - 1 = 1` and `2*n - 2 = 0`. For `(0, 0)`, all four distances are `0`, and `1 - 0 = 1`, correctly printing a single `1`.

---

## Overall Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| --- | --- | --- | --- |
| Pattern 22: Boundary Distance Formula | `O(N^2)` | `O(1)` | Computes each cell on the fly in `O(1)` without allocating a `(2*n - 1) x (2*n - 1)` matrix |

---

## Common Pitfalls & Edge Cases

- **Confusing Grid Size with Last Index:** In `0`-based indexing, a grid of dimension `2*n - 1` has valid indices from `0` to `2*n - 2`. Always subtract the current index `i` or `j` from `2*n - 2`.
- **Trying to Hardcode Ring Conditions:** Writing `if/else` branches for each concentric layer does not scale for arbitrary `n`. Transforming the grid into a minimum-distance problem keeps the logic `O(1)` per cell.
- **Missing Newline Between Rows:** Forgetting `cout << endl;` after the inner `j` loop collapses the entire `2D` pattern into a single line.

---

## Quick Revision Summary

- **Grid Dimension:** Concentric square patterns of value `n` down to `1` always have size `(2*n - 1) x (2*n - 1)`.
- **4-Way Boundary Formula:** `top = i`, `left = j`, `right = (2*n - 2) - j`, `down = (2*n - 2) - i`.
- **Value Mapping:** Compute `minDist = min(min(top, down), min(left, right))`, then print `n - minDist`.
- **Zero Extra Memory:** Never allocate a 2D array for pattern printing when the value at `(i, j)` can be derived mathematically in `O(1)`.

**Self-Test Q&A:**

1. Why do we subtract `(i, j)` from `2*n - 2` instead of `2*n - 1` when calculating `down` and `right`?
<details><summary>Answer</summary>Because the grid has <code>2*n - 1</code> rows/columns, so in <code>0</code>-based indexing the last valid index is <code>(2*n - 1) - 1 = 2*n - 2</code>. Subtracting from <code>2*n - 2</code> ensures the bottom and right borders have a distance of <code>0</code>.</details>

2. What happens if you print `min(min(top, down), min(left, right))` directly without subtracting from `n`?
<details><summary>Answer</summary>It prints the inverted concentric square where the outermost border is <code>0</code> and the center is <code>n - 1</code>, instead of <code>n</code> on the outside and <code>1</code> at the center.</details>