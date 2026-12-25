# Must-Do Pattern Problems & Nested Loop Logic

> **Sources:** [Watch on YouTube](https://youtu.be/tNm_NNSB3_w) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/patterns-logic-building-for-beginners-with-hard-problems?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.03 Logic Building (Patterns) | **Type:** Mixed (Theory + DSA Problems)  
> **Key Topics:** `nested-loops`, `patterns`, `symmetry`, `dry-run`, `test-cases`  
> **Chapters:** `00:00` Why Patterns | `01:43` 4-Step Framework | `04:10` P1 & Online Compilers | `14:18` P2 | `17:32` P3 | `19:50` P4 | `21:00` P5 | `23:38` P6 | `24:33` P7 | `31:10` P8 | `34:16` P9 | `35:10` P10 | `39:21` P11 | `42:15` P12 | `46:52` P13 | `48:42` P14 | `50:57` P15 | `53:03` P16 | `54:43` P17 | `59:44` P18 | `01:01:28` P19 | `01:06:37` P20 | `01:12:27` P21 | `01:15:39` P22

---

## 1. Why Pattern Problems Matter Before DSA

### Core Intuition & Why It Matters
A **pattern** is a structured arrangement that follows a deterministic rule. Think of chairs arranged for a school event: if the first row has 1 chair, the second has 2, and the third has 3, the rule immediately tells you that the fourth row will have 4 chairs. In programming, stars (`*`), digits, or characters replace chairs, and your loops decide what to print at every `(row, column)` position.

Across almost every major DSA topic—**Dynamic Programming**, **Graphs**, **Trees**, **Arrays**, and **Binary Search**—one construct appears universally: **loops**. If you cannot improvise with nested loops and trace how outer and inner loop variables interact, implementing algorithms in DSA becomes a major bottleneck.

### Deep-Dive Breakdown
1. **Interview Relevance:** Top-tier product-based companies rarely ask pattern-printing questions directly in interviews (though service-based companies like TCS occasionally do). Their real purpose is **muscle memory for loop control**.
2. **Breaking Hard Patterns Down:** When multiple rules interact in a single shape (e.g., stars on both sides with a growing space gap in the middle), looking at the whole shape at once is overwhelming. Comparing **two neighboring rows** and accounting for every character position—including blank spaces, because total row width stays fixed—reveals the exact mathematical rule.

> [!IMPORTANT]
> To crack hard symmetric patterns quickly: pick **one** row, count every character including blanks (`[left | gap | right]`), and verify the **first row**, a **middle row** (checking whether the center repeats across two rows or occurs once), and the **last row**.

---

## 2. The 4-Step Universal Framework for Any Pattern

### Core Intuition & Why It Matters
Almost every pattern in the world can be solved systematically using **nested loops** (an outer loop controlling rows and one or more inner loops controlling columns). Instead of guessing loop bounds by trial and error, follow a repeatable 4-step checklist.

### Deep-Dive Breakdown

```mermaid
flowchart TD
    S1["1. Outer Loop (i): Count Total Rows"] --> S2["2. Inner Loop(s) (j): Link Columns to Row i and N"]
    S2 --> S3["3. Print Inside Inner Loop + endl After Row"]
    S3 --> S4{"4. Symmetry Needed?"}
    S4 -- "Repeated Middle Row" --> HALF["Split into Two N-Row Halves (P9, P19)"]
    S4 -- "Single Middle Peak" --> PEAK["One (2*N - 1) Loop + Branch at Row N (P10, P20)"]
```

1. **Step 1 — Outer Loop (Count the Lines):** Count the total number of rows (lines) in the pattern. This directly determines the bounds of your outer `for` loop (`i`).
2. **Step 2 — Inner Loop (Connect Columns to Rows):** Focus on what happens in each column of a single row, and express the number of iterations (or printed values) as a function of the row index `i` and total size `N`.
3. **Step 3 — Print Inside the Inner Loop & Break Line:** Print the target character (`*`, number, space, or letter) inside the inner `for` loop. Right after the inner loop finishes (still inside the outer loop), print a newline (`cout << endl;`).
4. **Step 4 — Observe Symmetry (Optional):** For symmetric shapes (diamonds, half-diamonds, butterflies), identify the midpoint row where the growth rule flips into a shrinking rule. Many symmetric shapes can also be decomposed into an upper half and a lower half.

### Common Pitfalls & Misconceptions
- **Reusing the loop variable:** Always use a distinct variable (`j`) for the inner loop; reusing `i` corrupts the outer loop.
- **Forgetting `endl` after the inner loop:** Without a newline at the end of each outer-loop iteration, all rows collapse onto a single line.
- **Ignoring blank spaces:** Leading and middle spaces are not "empty"; they are characters printed by their own inner loop.

---

## 3. Online Compilers, Test Cases (`t`), and Formatting Rules

### Core Intuition & Why It Matters
In local editors (like VS Code), you write `int main()` and read `n` once. On online coding platforms (CodeStudio, LeetCode, GeeksforGeeks), `int main()` is hidden in the backend and runs your function against **multiple test cases**.

### Deep-Dive Breakdown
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

## 4. Pattern 1: Rectangular Star Pattern (`N-Forest`)

### Problem Statement & Constraints
Given an integer `N` (`N >= 1`), print an `N x N` grid filled with `*` (each star followed by a space on online judges like CodeStudio).
- **Sample Input:** `N = 4`
- **Sample Output:**
```text
* * * *
* * * *
* * * *
* * * *
```

### Intuition & Pattern Recognition
- **Outer loop (Rule 1):** `N` rows (`i = 0` to `N - 1`).
- **Inner loop (Rule 2):** Every single row prints `N` stars regardless of `i` (`0 -> 4`, `1 -> 4`, `2 -> 4`, `3 -> 4`). So `j` runs from `0` to `N - 1`.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- Hardcoding `4` instead of `n` fails when the online judge tests `N = 3`, `N = 5`, etc.

---

## 5. Pattern 2: Right-Angled Triangle Star Pattern (`N/2-Forest`)

### Problem Statement & Constraints
Given an integer `N` (`N >= 1`), print a lower-left right-angled triangle of `*` of height `N`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
*
* *
* * *
* * * *
* * * * *
```

### Intuition & Pattern Recognition
Connect columns to 0-based row index `i`:
- Row `0` -> `1` star (`j = 0` to `0`)
- Row `1` -> `2` stars (`j = 0` to `1`)
- Row `2` -> `3` stars (`j = 0` to `2`)
- Row `i` -> `i + 1` stars (`j = 0` to `i` inclusive)

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 6. Pattern 3: Right-Angled Number Pyramid (`N-Triangles`)

### Problem Statement & Constraints
Given `N` (`N >= 1`), print `N` rows where row `i` (1-indexed) prints integers from `1` to `i`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1
1 2
1 2 3
1 2 3 4
1 2 3 4 5
```

### Intuition & Pattern Recognition
Using 1-based indexing simplifies number patterns:
- Outer loop `i` goes from `1` to `N`.
- Inner loop `j` goes from `1` to `i`.
- Notice that the value printed in each column is the column counter `j` itself (`1`, `2`, ..., `i`).

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 7. Pattern 4: Right-Angled Number Pyramid - II (`Triangle`)

### Problem Statement & Constraints
Given `N` (`N >= 1`), print `N` rows where row `i` (1-indexed) prints the row number `i`, repeated `i` times.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1
2 2
3 3 3
4 4 4 4
5 5 5 5 5
```

### Intuition & Pattern Recognition
Identical loop structure to Pattern 3 (`i = 1` to `n`, `j = 1` to `i`), except the printed value is constant across a row and equals the row number `i` instead of `j`.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 8. Pattern 5: Inverted Right Pyramid

### Problem Statement & Constraints
Given `N` (`N >= 1`), print an inverted right-angled triangle of `*` starting with `N` stars on the first row down to `1` star on the `N`-th row.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
* * * * *
* * * *
* * *
* *
*
```

### Intuition & Pattern Recognition
Connect columns to 1-based row index `i` (`N = 5`):
- Row `1` -> `5` stars (`5 - 1 + 1`)
- Row `2` -> `4` stars (`5 - 2 + 1`)
- Row `3` -> `3` stars (`5 - 3 + 1`)
- Row `4` -> `2` stars (`5 - 4 + 1`)
- Row `5` -> `1` star (`5 - 5 + 1`)

Formula for iterations in row `i`: `n - i + 1`.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 9. Pattern 6: Inverted Numbered Right Pyramid

### Problem Statement & Constraints
Given `N` (`N >= 1`), print `N` rows where row `i` (1-indexed) prints numbers from `1` to `N - i + 1`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1 2 3 4 5
1 2 3 4
1 2 3
1 2
1
```

### Intuition & Pattern Recognition
Same inverted iteration count (`n - i + 1`) as Pattern 5, but start `j` at `1` (`j = 1` to `n - i + 1`) and print `j`.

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

## 10. Pattern 7: Star Pyramid

### Problem Statement & Constraints
Given `N` (`N >= 1`), print a centered pyramid of stars of height `N`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
    *    
   ***   
  *****  
 ******* 
*********
```

### Intuition & Pattern Recognition
For `N = 5`, the widest row has `9` columns. Every row `i` (0-indexed from `0` to `N - 1`) is composed of three sequential parts: `[leading spaces, stars, trailing spaces]`:

| Row `i` | Leading Spaces (`n - i - 1`) | Stars (`2 * i + 1`) | Trailing Spaces (`n - i - 1`) |
| :--- | :---: | :---: | :---: |
| `0` | `4` | `1` | `4` |
| `1` | `3` | `3` | `3` |
| `2` | `2` | `5` | `2` |
| `3` | `1` | `7` | `1` |
| `4` | `0` | `9` | `0` |

- **Rule:** Inside the outer loop, run **three consecutive inner loops**: one for leading spaces, one for stars, and one for trailing spaces.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 11. Pattern 8: Inverted Star Pyramid

### Problem Statement & Constraints
Given `N` (`N >= 1`), print an inverted centered pyramid of stars of height `N`.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
*********
 ******* 
  *****  
   ***   
    *    
```

### Intuition & Pattern Recognition
Using 0-based row index `i` (`0` to `N - 1`) for `N = 5`:

| Row `i` | Leading Spaces (`i`) | Stars (`2 * n - (2 * i + 1)`) | Trailing Spaces (`i`) |
| :--- | :---: | :---: | :---: |
| `0` | `0` | `9` (`10 - 1`) | `0` |
| `1` | `1` | `7` (`10 - 3`) | `1` |
| `2` | `2` | `5` (`10 - 5`) | `2` |
| `3` | `3` | `3` (`10 - 7`) | `3` |
| `4` | `4` | `1` (`10 - 9`) | `4` |

Since Pattern 7 had `2 * i + 1` stars increasing from `1`, subtracting `2 * i + 1` from `2 * n` reverses the star count cleanly.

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
Given `N` (`N >= 1`), print a `2 * N` row diamond formed by an upright pyramid of height `N` stacked directly above an inverted pyramid of height `N`.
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

### Intuition & Pattern Recognition
Notice that the middle two rows (row 5 and row 6) both have `2 * N - 1` stars—the exact same width. Therefore, this pattern is literally **Pattern 7 followed by Pattern 8**. Instead of rewriting all loops from scratch, you can compose `print7(n)` and `print8(n)`.

### Optimal Approach
```cpp
void print9(int n) {
    // Top half: upright pyramid
    print7(n);
    // Bottom half: inverted pyramid
    print8(n);
}
```

- **Time Complexity:** `O(N^2)` — two sequential `O(N^2)` calls.
- **Space Complexity:** `O(1)` auxiliary space.

---

## 13. Pattern 10: Half Diamond Star Pattern

### Problem Statement & Constraints
Given `N` (`N >= 1`), print a half-diamond of `2 * N - 1` rows where stars increase from `1` to `N`, then decrease back to `1`.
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

### Intuition & Pattern Recognition
Unlike Pattern 9, the peak row (`5` stars) is **not repeated**—there is only one row of length `N`. This is where **Step 4 (Observe Symmetry)** shines:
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

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 14. Pattern 11: Binary Number Triangle Pattern

### Problem Statement & Constraints
Given `N` (`N >= 1`), print a right-angled triangle of `N` rows consisting of alternating `1`s and `0`s.
- **Sample Input:** `N = 5`
- **Sample Output:**
```text
1
0 1
1 0 1
0 1 0 1
1 0 1 0 1
```

### Intuition & Pattern Recognition
Looking down the first column under 0-based row indexing (`i = 0, 1, 2, ...`):
- **Even-indexed rows** (`i = 0, 2, 4`) start with `1`.
- **Odd-indexed rows** (`i = 1, 3`) start with `0`.
*(Note: under 1-based row numbering, odd rows start with `1` and even rows start with `0`.)*

Within any row, every subsequent element flips between `1` and `0` using `start = 1 - start` (`1 - 1 = 0`, `1 - 0 = 1`).

```text
i = 0 (even): 1
i = 1 (odd) : 0 1
i = 2 (even): 1 0 1
i = 3 (odd) : 0 1 0 1
i = 4 (even): 1 0 1 0 1
```

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Off-by-one loop condition:** Using `j < i` instead of `j <= i` skips printing the 0th row (`1`) and shifts all subsequent rows.

---

## 15. Pattern 12: Number Crown Pattern

### Problem Statement & Constraints
Given an integer `n` (`n >= 1`), print a symmetric number crown of `n` rows.

**Sample Output (`n = 4`):**
```text
1      1
12    21
123  321
12344321
```

### Intuition & Pattern Recognition
Each row follows the structure `[numbers, spaces, numbers]`:
- Left numbers increase from `1` to `i`.
- Middle spaces decrease by `2` on every row, starting from `2 * (n - 1)` on row `1` and reaching `0` on row `n`.
- Right numbers mirror the left side, decreasing from `i` down to `1`.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 16. Pattern 13: Increasing Number Triangle

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a right-angled triangle of `n` rows where numbers increase continuously starting from `1`.

**Sample Output (`n = 5`):**
```text
1
2 3
4 5 6
7 8 9 10
11 12 13 14 15
```

### Intuition & Pattern Recognition
Row `i` (1-based) contains `i` elements, just like a standard right-angled triangle. Instead of resetting the printed value on each row, maintain a persistent counter `num = 1` outside the outer loop and increment it after every print.

### Optimal Approach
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

---

## 17. Pattern 14: Increasing Letter Triangle

### Problem Statement & Constraints
Given `n` (`1 <= n <= 26`), print `n` rows of uppercase alphabets starting from `'A'` on every row.

**Sample Output (`n = 5`):**
```text
A
A B
A B C
A B C D
A B C D E
```

### Intuition & Pattern Recognition
Characters in C++ can be incremented and compared directly via their **ASCII** values (`'A' + 0 == 'A'`, `'A' + 2 == 'C'`). Using 0-based row indexing `i = 0` to `n - 1`, the inner loop runs a `char` variable `ch` from `'A'` up to `'A' + i`.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 18. Pattern 15: Reverse Letter Triangle

### Problem Statement & Constraints
Given `n` (`1 <= n <= 26`), print an inverted right-angled triangle of uppercase alphabets starting from `'A'`.

**Sample Output (`n = 5`):**
```text
A B C D E
A B C D
A B C
A B
A
```

### Intuition & Pattern Recognition
For `n = 5`:
- Row `i = 0`: prints `'A'` to `'E'` (`'A' + 4`, i.e., `'A' + (5 - 0 - 1)`).
- Row `i = 1`: prints `'A'` to `'D'` (`'A' + 3`, i.e., `'A' + (5 - 1 - 1)`).

In general, row `i` loops `ch` from `'A'` to `'A' + (n - i - 1)`.

### Optimal Approach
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

---

## 19. Pattern 16: Alpha-Ramp Pattern

### Problem Statement & Constraints
Given `n` (`1 <= n <= 26`), print a right-angled triangle where every element in row `i` (0-based) is the character `'A' + i`.

**Sample Output (`n = 5`):**
```text
A
B B
C C C
D D D D
E E E E E
```

### Intuition & Pattern Recognition
Compute the row character once per row (`char ch = 'A' + i;`) and print it `i + 1` times (`j = 0` to `j <= i`).

### Optimal Approach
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
- Writing `j < i` instead of `j <= i` leaves the first row (`A`) blank.

---

## 20. Pattern 17: Alpha-Hill Pattern

### Problem Statement & Constraints
Given `n` (`1 <= n <= 26`), print a centered palindrome pyramid of alphabets.

**Sample Output (`n = 5`):**
```text
    A    
   ABA   
  ABCBA  
 ABCDCBA 
ABCDEDCBA
```

### Intuition & Pattern Recognition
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

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

---

## 21. Pattern 18: Alpha-Triangle Pattern

### Problem Statement & Constraints
Given `n` (`1 <= n <= 26`), print a right-angled triangle where each row ends at `'A' + n - 1` (`'E'` when `n = 5`) and steps backward by one letter per row.

**Sample Output (`n = 5`):**
```text
E
D E
C D E
B C D E
A B C D E
```

### Intuition & Pattern Recognition
Setting `endChar = 'A' + n - 1` (for `n = 5`, `endChar = 'E'`) with 0-based row indexing (`i = 0` to `n - 1`):
- Row `0`: `endChar - 0` to `endChar` -> `'E'`
- Row `1`: `endChar - 1` to `endChar` -> `'D'`, `'E'`
- Row `2`: `endChar - 2` to `endChar` -> `'C'`, `'D'`, `'E'`

Each row starts at `endChar - i` and increments `ch++` up to `endChar`.

### Optimal Approach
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
- Hardcoding `'E'` only passes when `n = 5` and breaks for other test cases (`n = 3`, `n = 4`).

```diff
- for (char ch = 'E' - i; ch <= 'E'; ch++) { // Fails if n != 5
+ char endChar = 'A' + n - 1;
+ for (char ch = endChar - i; ch <= endChar; ch++) {
```

---

## 22. Pattern 19: Symmetric-Void Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a `2 * n`-row hollow diamond frame of stars inside a `2 * n`-wide rectangle.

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

### Intuition & Pattern Recognition
Every row is `2 * n` characters wide and splits into `[left stars, middle spaces, right stars]`. Comparing neighboring rows shows that each step down the top half loses 1 star per side and adds `2` middle spaces. Crucially, its horizontal center falls **between** rows `n` and `n + 1`—both rows (`*        *`) are identical, so the shape splits cleanly into two symmetric `n`-row halves:
- **Top Half (`i = 0` to `n - 1`):** Stars per side = `n - i`. Spaces start at `iniS = 0` and increase by `2` each row (`0, 2, 4, 6, 8`).
- **Bottom Half (`i = 1` to `n`):** Stars per side = `i`. Spaces start at `iniS = 2 * n - 2` (`8` for `n = 5`) and decrease by `2` each row (`8, 6, 4, 2, 0`).

![Pattern 19 repeated middle row vs Pattern 20 single peak row](./assets/02_hard_patterns_symmetry_and_width.svg)

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- Hardcoding `iniS = 8` for the bottom half only works for `n = 5`; always initialize `iniS = 2 * n - 2`.

---

## 23. Pattern 20: Symmetric-Butterfly Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print a `2 * n - 1`-row butterfly pattern.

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

### Intuition & Pattern Recognition
Unlike Pattern 19, the middle solid row (`**********`) appears **only once**, so there are `2 * n - 1` rows (`i = 1` to `2 * n - 1`), just like Pattern 10:
- **Stars per side:** `stars = i` when `i <= n`; once `i > n`, `stars = 2 * n - i`.
- **Middle Spaces:** Start at `spaces = 2 * n - 2`.
  - While `i < n`, `spaces -= 2`.
  - Once `i >= n`, `spaces += 2`.

### Optimal Approach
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
- **Space Complexity:** `O(1)` auxiliary space.

### Edge Cases & Interview Pitfalls
- **Reversed space update:** Updating `spaces += 2` when `i < n` and `spaces -= 2` when `i >= n` expands the gap on the top half instead of closing it toward the middle row.
- **Strict `i < n` transition:** At row `i == n`, `spaces` is `0` and must start increasing (`+= 2`) for row `n + 1`, so the branch condition must be `i < n` (not `i <= n`).

---

## 24. Pattern 21: Hollow Rectangle / Square Pattern

### Problem Statement & Constraints
Given `n` (`n >= 1`), print an `n x n` hollow square of stars.

**Sample Output (`n = 4`):**
```text
****
*  *
*  *
****
```

### Intuition & Pattern Recognition
Think of the `n x n` output as a 2D grid with `0 <= i < n` and `0 <= j < n`. Stars appear **only on the four boundaries**:
- Top row: `i == 0`
- Bottom row: `i == n - 1`
- Left column: `j == 0`
- Right column: `j == n - 1`

All interior cells print a space `" "`.

### Optimal Approach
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

---

## 25. Pattern 22: Concentric Number Square

### Problem Statement & Constraints
Given `n` (`n >= 1`), print concentric square rings of numbers decreasing from `n` on the outer border to `1` at the center.

**Sample Output (`n = 4`):**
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
Instead of printing concentric rings (`n` down to `1`) directly with complex conditionals, subtract every value from `n` (`n - curVal`). This transforms the problem into finding the **minimum distance from `(i, j)` to any of the four boundaries** of the `(2 * n - 1) x (2 * n - 1)` grid:

1. For any cell `(i, j)` in a `0`-indexed grid of size `(2 * n - 1) x (2 * n - 1)`, the last valid row/column index is `(2 * n - 1) - 1 = 2 * n - 2`.
2. Compute the four boundary distances:
   - `top = i`
   - `left = j`
   - `right = (2 * n - 2) - j`
   - `down = (2 * n - 2) - i`
3. Taking `minDist = min(min(top, down), min(left, right))` yields `0` on the outermost border, `1` on the next ring, and `n - 1` at the center.
4. Subtracting this distance back from `n` (`n - minDist`) maps `0 -> n`, `1 -> n - 1`, ..., `n - 1 -> 1`.

![Pattern 22 min-distance grid to final concentric square for cell (2, 3)](./assets/02_pattern22_distance_transform.svg)

### Optimal Approach: Boundary Distance Calculation

#### Step-by-Step Dry Run (`n = 4`)
For `n = 4`, grid size is `2 * 4 - 1 = 7` (indices `0..6`, so `2 * n - 2 = 6`). Tracing sample cell `(i = 2, j = 3)`:
- `top = 2`, `left = 3`, `right = 6 - 3 = 3`, `down = 6 - 2 = 4`
- `minDist = min(min(2, 4), min(3, 3)) = min(2, 3) = 2`
- Printed value: `4 - 2 = 2`

#### Clean Commented C++ Code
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

- **Time Complexity:** `O((2 * N - 1)^2)` -> simplifies to `O(N^2)`, visiting each cell once with `O(1)` work.
- **Space Complexity:** `O(1)` auxiliary space — no 2D array is allocated.

### Edge Cases & Interview Pitfalls
- **Off-by-one boundary index:** Using `2 * n - 1` instead of `2 * n - 2` when computing `right` and `down` shifts distances by `1` and breaks right/bottom symmetry.

> [!WARNING]
> **Last Valid Index Fix:**
> ```diff
> - int right = (2 * n - 1) - j;
> - int down = (2 * n - 1) - i;
> + int right = (2 * n - 2) - j;
> + int down = (2 * n - 2) - i;
> ```
- **C++ `std::min` argument limit:** Calling `min(top, down, left, right)` fails to compile unless braced as an initializer list `min({top, down, left, right})`; nesting two-arg `min(...)` calls works across every C++ standard.
- **Small input (`n = 1`):** `2 * 1 - 1 = 1` cell (`i = 0, j = 0`), all distances are `0`, prints `1`.

---

## Overall Complexity Comparison

| Pattern Category | Technique | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :---: | :---: | :--- |
| Basic Squares & Triangles (P1–P6, P11, P13–P16, P18) | Nested Loops (`i`, `j`) | `O(N^2)` | `O(1)` | Optimal; `N^2` or `N * (N + 1) / 2` prints required |
| Centered Pyramids & Alpha-Hill (P7–P9, P17) | Sequential Inner Loops (`spaces`, `symbols`, `spaces`) | `O(N^2)` | `O(1)` | Separates leading spaces, symbols, and trailing spaces cleanly |
| Symmetric Crowns, Voids & Butterflies (P10, P12, P19, P20) | Two `N`-Row Halves or `(2*N - 1)` Toggle | `O(N^2)` | `O(1)` | Handles repeated middle rows (P9, P19) vs single peak rows (P10, P20) |
| Hollow Square (P21) | Boundary Condition (`i/j == 0` or `n - 1`) | `O(N^2)` | `O(1)` | Constant-time border check with explicit `" "` for interior |
| Concentric Square (P22 — Matrix vs Formula) | Boundary-Distance Formula (`n - minDist`) | `O(N^2)` | `O(1)` | Saves `O(N^2)` matrix memory by computing each ring on the fly |

---

## Common Pitfalls & Edge Cases

- **Reusing Outer Variable `i` in Inner Loops:** Always use distinct loop counters (`j`, `ch`) so inner loops never overwrite the row counter.
- **0-Based vs 1-Based Index Drift:** Switching indexing flips formulas (`j <= i` vs `j < i`, `n - i` vs `n - i + 1`, and even/odd parity in Pattern 11). Always trace row `0` (or `1`), a middle row, and the last row.
- **Hardcoding Sample Constants:** Replacing `n` with sample literals (`iniS = 8`, `space = 6`, or `'E'` in Pattern 18) passes `n = 4` or `5` locally and fails hidden test cases `t`.
- **Confusing Grid Size with Last Index (P22):** A `(2 * n - 1)`-sized grid has `0`-based indices `0` through `2 * n - 2`; subtract `i` and `j` from `2 * n - 2` (not `2 * n - 1`).
- **Missing Newline or Blank Characters:** Omitting `cout << endl;` or omitting `" "` inside interior/gap loops collapses columns onto the wrong positions.

---

## Quick Revision Summary

> [!TIP]
> **Golden Habit:** Before writing loops for any hard pattern, keep row width fixed (counting spaces), compare two neighboring rows to derive deltas (`-1` star/side -> `+2` spaces), and check whether the center row repeats or occurs once.

- **4-Step Blueprint:** (1) Outer loop = lines; (2) Inner loop(s) = columns linked to `i` and `n`; (3) Print inside inner loop + `endl` after row; (4) Check symmetry.
- **Multi-Segment Rows:** Complex symmetric shapes decompose into `[left | middle gap | right]` sequential inner loops keeping total row width fixed.
- **Repeated vs Single Middle Row:** Two identical center rows (`P9`, `P19`) split naturally into two `n`-row loops; a single peak row (`P10`, `P20`) uses one `2 * n - 1` loop with `i > n` / `i < n` toggles.
- **Concentric Formula (`P22`):** Compute `minDist = min(min(i, 2 * n - 2 - i), min(j, 2 * n - 2 - j))` and print `n - minDist` in `O(1)` auxiliary space.

### Self-Test Q&A

1. **How do you decide whether to split a symmetric `2*N`-wide pattern into two `N`-row loops (P19) or one `(2*N - 1)`-row loop (P20)?**
   <details><summary>Answer</summary>Check the center of the pattern. When two identical middle rows mirror across a seam between rows <code>N</code> and <code>N + 1</code> (e.g., Pattern 19's <code>*        *</code> pairs), split cleanly into two <code>N</code>-row loops. When a single peak row appears only once (Pattern 20's solid row <code>**********</code>), use one <code>2*N - 1</code> loop and flip the star/space rules around row <code>N</code>.</details>

2. **Why do we subtract `(i, j)` from `2 * n - 2` instead of `2 * n - 1` when calculating `down` and `right` in Pattern 22?**
   <details><summary>Answer</summary>Because the grid has <code>2 * n - 1</code> rows and columns, so in <code>0</code>-based indexing the last valid index is <code>(2 * n - 1) - 1 = 2 * n - 2</code>. Subtracting from <code>2 * n - 2</code> ensures the bottom and right borders have a distance of <code>0</code>.</details>

3. **What happens if `print18` uses `'E' - i` up to `'E'` when an online judge passes `n = 3`?**
   <details><summary>Answer</summary>It prints <code>E</code>, <code>D E</code>, <code>C D E</code> instead of <code>C</code>, <code>B C</code>, <code>A B C</code>. Always compute <code>char endChar = 'A' + n - 1;</code> so the ending letter scales with <code>n</code>.</details>
