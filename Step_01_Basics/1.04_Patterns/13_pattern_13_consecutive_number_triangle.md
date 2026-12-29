# Pattern 13: Consecutive Number Triangle (Floyd's Triangle)

> **Sources:** [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-13?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Learn the Basics | **Module:** 1.04 Patterns | **Type:** DSA Problem  
> **Key Topics:** `nested-loops`, `state-persistence`, `floyds-triangle`, `pattern-printing`

---

## 1. Problem Statement & Constraints

Given an integer `n`, print a left-aligned right-angled triangle containing `n` rows of consecutive positive integers starting from `1`.

- Row `1` contains `1` number.
- Row `2` contains `2` numbers.
- In general, row `i` (`1 <= i <= n`) contains `i` numbers.
- The number sequence is continuous across rows and **does not restart** on a new line.
- **Formatting Rule:** Print a single space `" "` after **every** number, including a trailing space after the last number in each row. Place each row on a new line.

### Constraints
- `1 <= n <= 100` (typical competitive programming / sheet constraints; note that total numbers printed is `n * (n + 1) / 2`).

### Sample Input & Output

**Example 1:**
```text
Input: n = 4
Output:
1 
2 3 
4 5 6 
7 8 9 10 
```
*Explanation:* The 4 rows contain `1, 2, 3, 4` numbers respectively. The numbers increase continuously from `1` to `10`. After row 3 ends with `6`, row 4 resumes at `7` and prints `7 8 9 10`.

**Example 2:**
```text
Input: n = 2
Output:
1 
2 3 
```
*Explanation:* Row 1 prints `1 `. Row 2 continues the sequence by printing `2 3 `.

---

## 2. Intuition & Pattern Recognition

This pattern is classically known as **Floyd's Triangle**. To solve any 2D grid/triangle pattern, break it down into two independent questions:

1. **Shape (How many items per row?):**  
   Row `1` has `1` item, row `2` has `2` items, ..., row `i` has `i` items.  
   This is the exact same left-aligned triangular structure as **Pattern 2** and **Pattern 3**:
   - Outer loop `i` runs from `1` to `n` (controls rows).
   - Inner loop `j` runs from `1` to `i` (controls columns/count of numbers in row `i`).

2. **Content (What value goes at position `(i, j)`?):**  
   Unlike Pattern 3 (which prints `j`, restarting at `1` on every row) or Pattern 4 (which prints `i`), Pattern 13 requires a **global running counter** that remembers its state across row boundaries.

```text
Pattern 3 (Reset per row)      Pattern 13 (Persistent state)
Row 1: 1                       Row 1: 1
Row 2: 1 2                     Row 2: 2 3      <-- continues from 1 + 1 = 2
Row 3: 1 2 3                   Row 3: 4 5 6    <-- continues from 3 + 1 = 4
Row 4: 1 2 3 4                 Row 4: 7 8 9 10 <-- continues from 6 + 1 = 7
```

**Key Insight:** Initializing a variable `num = 1` **outside** (before) the outer loop decouples the value being printed from the loop indices `i` and `j`. Each inner loop iteration simply prints `num` and increments it (`num = num + 1`), allowing the sequence to flow seamlessly across line breaks.

---

## 3. Approaches

### Approach 1: Stateless Formula Calculation (Alternative)

#### Thought Process
Instead of maintaining a persistent counter `num`, you can compute the exact value at row `i` and column `j` (`1`-indexed) mathematically:
- Before row `i` begins, the previous `i - 1` rows have already printed `1 + 2 + ... + (i - 1) = (i - 1) * i / 2` numbers.
- Therefore, the `j`-th number in row `i` is simply `((i - 1) * i) / 2 + j`.

While this works without an external state variable, it performs unnecessary multiplications and divisions on every inner-loop iteration and is less intuitive than a simple counter.

#### Step-by-Step Dry Run (`n = 3`)
| Row `i` | Previous Count `(i - 1) * i / 2` | Col `j` | Formula Value `prev + j` | Output |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `0 * 1 / 2 = 0` | `1` | `0 + 1 = 1` | `1 ` |
| `2` | `1 * 2 / 2 = 1` | `1` | `1 + 1 = 2` | `2 ` |
| `2` | `1 * 2 / 2 = 1` | `2` | `1 + 2 = 3` | `2 3 ` |
| `3` | `2 * 3 / 2 = 3` | `1` | `3 + 1 = 4` | `4 ` |
| `3` | `2 * 3 / 2 = 3` | `2` | `3 + 2 = 5` | `4 5 ` |
| `3` | `2 * 3 / 2 = 3` | `3` | `3 + 3 = 6` | `4 5 6 ` |

#### Clean Commented C++ Code
```cpp
#include <iostream>
using namespace std;

class Solution {
public:
    void pattern13Formula(int n) {
        // Outer loop for rows 1 to n
        for (int i = 1; i <= n; i++) {
            int prevCount = (i - 1) * i / 2;
            // Inner loop for columns 1 to i
            for (int j = 1; j <= i; j++) {
                cout << (prevCount + j) << " ";
            }
            cout << "\n";
        }
    }
};
```

#### Complexity
- **Time Complexity:** `O(N^2)` — Total iterations across both loops is `N * (N + 1) / 2`.
- **Space Complexity:** `O(1)` — Only a few integer variables are used.

---

### Approach 2: Persistent Counter with Nested Loops (Optimal)

#### Thought Process
1. Initialize `num = 1` **before** the outer loop so its value persists across all rows.
2. Run the outer `for` loop from `i = 1` to `i <= n` to handle each of the `n` rows.
3. Run the inner `for` loop from `j = 1` to `j <= i` to print `i` numbers on the `i`-th row.
4. Inside the inner loop, print `num` followed by `" "`, then increment `num` by `1`.
5. After the inner loop finishes, print a newline (`endl` or `"\n"`) to move to the next row.

#### Step-by-Step Dry Run (`n = 4`)

```text
Initialization: num = 1

i = 1 (print 1 number):
  j = 1 -> print "1 ", num becomes 2
  newline -> Output so far: "1 \n"

i = 2 (print 2 numbers):
  j = 1 -> print "2 ", num becomes 3
  j = 2 -> print "3 ", num becomes 4
  newline -> Output so far: "1 \n2 3 \n"

i = 3 (print 3 numbers):
  j = 1 -> print "4 ", num becomes 5
  j = 2 -> print "5 ", num becomes 6
  j = 3 -> print "6 ", num becomes 7
  newline -> Output so far: "1 \n2 3 \n4 5 6 \n"

i = 4 (print 4 numbers):
  j = 1 -> print "7 ", num becomes 8
  j = 2 -> print "8 ", num becomes 9
  j = 3 -> print "9 ", num becomes 10
  j = 4 -> print "10 ", num becomes 11
  newline -> Final Output:
             1 
             2 3 
             4 5 6 
             7 8 9 10 
```

**Trace Table:**

| Outer Loop `i` | Inner Loop `j` | `num` (Before Print) | Printed | `num` (After Increment) |
| :--- | :--- | :--- | :--- | :--- |
| `1` | `1` | `1` | `"1 "` | `2` |
| `2` | `1` | `2` | `"2 "` | `3` |
| `2` | `2` | `3` | `"3 "` | `4` |
| `3` | `1` | `4` | `"4 "` | `5` |
| `3` | `2` | `5` | `"5 "` | `6` |
| `3` | `3` | `6` | `"6 "` | `7` |
| `4` | `1` | `7` | `"7 "` | `8` |
| `4` | `2` | `8` | `"8 "` | `9` |
| `4` | `3` | `9` | `"9 "` | `10` |
| `4` | `4` | `10` | `"10 "` | `11` |

#### Clean Commented C++ Code
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Print the consecutive number triangle.
    void pattern13(int n) {
        // Start the sequence at 1 BEFORE the outer loop
        // so the value persists across row breaks.
        int num = 1;

        // Process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Print as many numbers as the current row number.
            for (int j = 1; j <= i; j++) {
                // Print the current number followed by a space.
                cout << num << " ";
                // Increase the number for the next position.
                num = num + 1;
            }
            // Start a new line after completing the row.
            cout << endl;
        }
    }
};

// Driver code
int main() {
    int N = 5;
    Solution sol;
    sol.pattern13(N);
    return 0;
}
```

#### Complexity
- **Time Complexity:** `O(N^2)` — The rows print `1 + 2 + 3 + ... + N = N * (N + 1) / 2` numbers, so the total number of inner loop iterations grows quadratically with `N`.
- **Space Complexity:** `O(1)` — Uses only a fixed number of scalar variables (`num`, `i`, `j`) and streams output directly without storing the triangle in memory.

---

## 4. Complexity Comparison

| Approach | Time Complexity | Space Complexity | Trade-offs |
| :--- | :--- | :--- | :--- |
| **Stateless Formula** | `O(N^2)` | `O(1)` | Avoids persistent state, but performs arithmetic (`(i - 1) * i / 2 + j`) on every cell. |
| **Persistent Counter (Optimal)** | `O(N^2)` | `O(1)` | Cleanest, fastest per-iteration (simple `+ 1` increment), and directly models the sequential flow. |

---

## 5. Edge Cases & Interview Pitfalls

1. **Initializing `num = 1` inside the outer loop (Most Common Bug):**
   - If you place `int num = 1;` *inside* `for (int i = 1; i <= n; i++)`, `num` resets to `1` at the start of every row. That produces Pattern 3 (`1`, `1 2`, `1 2 3`) instead of Pattern 13.
   - *Rule:* Any variable that must carry state across rows must be declared **outside** the outer loop.
2. **Trailing Space Requirement:**
   - This problem explicitly asks for a single space after **every** number, including the last number on each row (`cout << num << " ";`). Always verify whether an online judge expects a trailing space or forbids it (`j < i ? " " : ""`).
3. **Minimum Input (`n = 1` or `n = 0`):**
   - If `n = 1`, the outer loop runs once, prints `1 `, and outputs a newline.
   - If `n = 0`, the outer loop condition `1 <= 0` is immediately `false` and nothing is printed (graceful no-op).
4. **Integer Overflow for Huge `n`:**
   - The largest number printed is `n * (n + 1) / 2`. For `n <= 65535`, it fits comfortably in a signed 32-bit `int` (max ~`2.14 * 10^9`). If `n` could ever exceed `65535`, use `long long` for `num` (though printing `2 * 10^9` numbers would time out long before overflowing).

---

## 6. Quick Revision Summary

- **Pattern Name:** Floyd's Triangle / Consecutive Number Triangle.
- **Loop Bounds:** Outer `i` from `1` to `n`; inner `j` from `1` to `i` (gives `i` elements on row `i`).
- **State Variable:** Declare `int num = 1;` **before** the outer loop; print `num << " "` and do `num++` inside the inner loop.
- **Complexity:** `O(N^2)` time (`N * (N + 1) / 2` prints), `O(1)` auxiliary space.