# Pattern 4: Repeated Number Right-Angled Triangle

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-4?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `pattern-printing`, `triangular-numbers`, `control-flow`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a left-aligned right-angled number triangle containing `n` rows.

- Row `1` contains `1` printed `1` time (`1`).
- Row `2` contains `2` printed `2` times (`22`).
- Row `3` contains `3` printed `3` times (`333`).
- In general, row `i` contains the integer `i` repeated `i` times, with **no spaces** between the numbers.
- Each row must be printed on a new line.

### Constraints
- `1 <= n <= 1000` (typical competitive programming constraint; if `n <= 0`, nothing is printed).
- Output must be streamed directly or printed cleanly without trailing spaces.

### Sample I/O

**Example 1:**
- **Input:** `n = 4`
- **Output:**
```text
1
22
333
4444
```
- **Explanation:** Row 1 has one `1`, row 2 has two `2`s, row 3 has three `3`s, and row 4 has four `4`s.

**Example 2:**
- **Input:** `n = 2`
- **Output:**
```text
1
22
```
- **Explanation:** Row 1 has one `1`, and row 2 has two `2`s.

**Example 3 (Minimum Valid Input):**
- **Input:** `n = 1`
- **Output:**
```text
1
```
- **Explanation:** Only the first row is printed, containing the number `1` once.

---

## 2. Intuition & Pattern Recognition

When solving any 2D grid or triangle pattern problem, break the problem down into two independent questions:
1. **How many rows are there?** -> `n` rows (controlled by outer loop `i` from `1` to `n`).
2. **What happens inside row `i`?** -> Both the **value to print** and the **number of repetitions** depend solely on the current row number `i`.

### Key Insight: Pattern 3 vs. Pattern 4
- In **Pattern 3**, each row prints the **column counter `j`** (`1`, `12`, `123`, `1234`). The value changes across columns.
- In **Pattern 4**, each row prints the **row counter `i`** (`1`, `22`, `333`, `4444`). The value stays **constant** across the entire row, while `j` only acts as a repetition counter.

```text
Row (i) | Repetitions (j = 1..i) | Value Printed | Output
--------+------------------------+---------------+-------
  i = 1 | j = 1                  | i (1)         | 1
  i = 2 | j = 1, 2               | i (2)         | 22
  i = 3 | j = 1, 2, 3            | i (3)         | 333
  i = 4 | j = 1, 2, 3, 4         | i (4)         | 4444
```

---

## 3. Approaches

### Approach 1: Row-String Buffering (Alternative)

#### Thought Process
Instead of streaming one number at a time inside an inner loop, we can build each row's string in memory by converting `i` to a string and appending it `i` times, then printing the entire row at once. While this reduces the number of `cout` calls, it allocates extra memory for the row string.

#### Step-by-Step Dry Run (`n = 3`)
1. `i = 1`: `token =