# Flowchart Problem Solving

> **Sources:** [Watch on YouTube](https://www.youtube.com/watch?v=N84O4EuJ45w) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/flowchart-problem-solving?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 - Learn the Basics | **Module:** 1.1 Fundamentals of Programming | **Type:** Concept  
> **Key Topics:** `flowcharts`, `pseudocode`, `validation`, `current-champion`, `loops`, `modulo-division`, `slab-billing`

---

## 1. Core Intuition & Why It Matters

A programming language can express a solution, but it cannot fix unclear thinking. If your underlying logic is flawed, the program will behave wrongly even if the syntax is 100% valid. You can know hundreds of programming languages, yet still fail to solve a problem if you cannot structure the logic first. Once you have the solution in a **flowchart** or **pseudocode**, a programming language is nothing more than a translator.

Think of building a house: you do not start laying bricks randomly and hope it turns into a livable structure. You inspect the land (requirements), draw the blueprint (flowchart), walk through the rooms mentally (dry-run), check for structural weak spots (edge cases), and only then hand the plan to the builders (code).

A reliable problem-solving cycle is:

`Understand => Model => Draw => Dry-run => Challenge => Write pseudocode`

---

## 2. Deep-Dive Breakdown

### 2.1 Before Drawing a Flowchart

A flowchart should represent **executable logic**, not random thoughts. Before choosing shapes (ovals for start/end, parallelograms for I/O, rectangles for processes, diamonds for decisions), answer these seven questions:

1. What is the problem asking?
2. What inputs are given?
3. What output is required?
4. What calculations are needed?
5. Which conditions create different paths?
6. Which actions repeat?
7. Which boundaries or invalid cases matter?

---

### 2.2 Student Result: Validation Before Meaning

**Requirement:** Read `N` marks (e.g., 3 subjects), each from `0` to `100`. If any input is outside `0..100`, report `Invalid` and stop immediately. Otherwise, calculate the average and report `Pass` only when every subject has at least `40` marks; otherwise report `Fail`.

This problem separates two concerns:
- **Validation:** Is the data allowed? (e.g., `90, 105, 80` must NOT produce an average because `105` violates the contract.)
- **Business Logic:** What does valid data mean? (A high average like `70` from `90, 90, 30` must not hide a failed subject.)

When generalized to `N` marks using a loop:
- Initialize `i = 1`, `sum = 0`, and `pass = true`.
- On each iteration (`i <= N`), read `marks`.
- Validate `marks >= 0 AND marks <= 100`. If false, display `Invalid` and stop.
- Add `marks` to `sum` (`sum = sum + marks`).
- If `marks < 40`, set `pass = false` (once `false`, it stays `false`).
- Increment `i = i + 1`.
- After the loop finishes, compute `avg = sum / N` and display `avg` and `pass`.

```text
       ( Start )
           |
           v
       / Read N /
           |
           v
+--------------------------+
| i = 1, sum = 0, pass = T |
+--------------------------+
           |
           v
      < i <= N ? > ---- No ----> [ avg = sum / N ] ---> / Print avg, pass / ---> ( End )
           |
          Yes
           |
           v
    / Read marks /
           |
           v
< 0 <= marks <= 100 ? > -- No --> / Print "Invalid" / ---> ( End )
           |
          Yes
           |
           v
[ sum = sum + marks ]
           |
           v
   < marks < 40 ? > -- Yes --> [ pass = false ]
           |                          |
           No <-----------------------+
           |
           v
     [ i = i + 1 ] ---> (Loop back to i <= N ?)
```

**Dry Run Table (for `N = 3`):**

| Inputs | `sum` | `avg` | `pass` | Reason |
| :--- | :--- | :--- | :--- | :--- |
| `70, 80, 90` | `240` | `80` | `Pass` (`true`) | All marks valid and `>= 40` |
| `60, 70, 30` | `160` | `53.33` | `Fail` (`false`) | `30 < 40` flips `pass` to `false` |
| `60, 70, -14` | `130` | Not computed | `Invalid` | `-14` fails validation; stops immediately |

---

### 2.3 Largest of Three (and N): Compound Conditions vs Current-Champion

**Requirement:** Read three numbers `a, b, c` (or `N` numbers) and display the largest value.

#### Approach A: Compound Conditions
- Check `if (a >= b AND a >= c)` -> `a` is largest.
- Else check `if (b >= c)` -> `b` is largest (no need to compare `b` with `a` again because the first check failed).
- Else -> `c` is largest.
- **Limitation:** Handles ties when only the value is needed, but **does not scale**. For `100` or `1000` numbers, writing compound `AND` conditions becomes impossible.

#### Approach B: Current-Champion Pattern
Assume the first value (or a sentinel below the minimum constraint, such as `-1` when all inputs are `>= 0`) is `largest`. Compare each incoming number against `largest`; if the new number is greater, update `largest`.

```text
       ( Start )
           |
           v
       / Read N /
           |
           v
+-------------------------+
| i = 1, largest = -1     |  (assuming all numbers >= 0)
+-------------------------+
           |
           v
      < i <= N ? > ---- No ----> / Print largest / ---> ( End )
           |
          Yes
           |
           v
   / Read number /
           |
           v
 < number > largest ? > -- Yes --> [ largest = number ]
           |                              |
           No <---------------------------+
           |
           v
     [ i = i + 1 ] ---> (Loop back to i <= N ?)
```

**Key Idea:** After every comparison, `largest` stores the **greatest value seen so far**. Edge cases like `7, 7, 2` (`7`), `5, 5, 5` (`5`), and `-8, -3, -12` (`-3` when initialized to the first element `a`) are all handled cleanly.

---

### 2.4 Grade Classification: The First True Branch Wins

**Requirement:** Read a mark from `0` to `100` and assign a grade: `90-100: A`, `75-89: B`, `60-74: C`, `40-59: D`, `0-39: F`, outside `0-100: Invalid`.

- **Order is part of the algorithm:** In an `if / else if / else` chain, execution stops at the **first true branch**. If you check `marks >= 40` first, a score of `95` satisfies `95 >= 40` and is wrongly classified as `D`.
- **Why upper bounds disappear:** Once `marks < 0 OR marks > 100` and `marks >= 90` have both failed, any mark reaching the next branch is guaranteed to be `< 90`. Thus `marks >= 75` alone suffices for `75..89`.
- **Boundary Suite:** Always test `-1` (`Invalid`), `0` (`F`), `39` (`F`), `40` (`D`), `59` (`D`), `60` (`C`), `74` (`C`), `75` (`B`), `89` (`B`), `90` (`A`), `100` (`A`), `101` (`Invalid`).

---

### 2.5 Sum From 1 to N: Building a Loop From Four Questions

**Requirement:** Read a positive integer `N` and calculate `1 + 2 + ... + N`.

While the mathematical formula `N * (N + 1) / 2` works in `O(1)`, building it with a loop teaches the **four fundamental loop questions**:
1. **Starting state:** `sum = 0` (additive identity), `i = 1` (counter).
2. **Continue condition:** `i <= N`.
3. **Repeated work:** `sum = sum + i`.
4. **Progress / Update:** `i = i + 1`.

```text
  ( Start ) -> / Read N / -> [ sum = 0, i = 1 ]
                                    |
                                    v
                              < i <= N ? > -- No --> / Print sum / -> ( End )
                                    |
                                   Yes
                                    |
                                    v
                            [ sum = sum + i ]
                                    |
                                    v
                              [ i = i + 1 ] ---> (Loop back to i <= N ?)
```

**Dry Run for `N = 5`:**
- `i = 1`: `sum = 0 + 1 = 1`, `i` becomes `2`
- `i = 2`: `sum = 1 + 2 = 3`, `i` becomes `3`
- `i = 3`: `sum = 3 + 3 = 6`, `i` becomes `4`
- `i = 4`: `sum = 6 + 4 = 10`, `i` becomes `5`
- `i = 5`: `sum = 10 + 5 = 15`, `i` becomes `6`
- `i = 6`: `6 <= 5` is false -> loop terminates, prints `15`.

**Failure Scanner:**
- Using `i < N` misses `N`.
- Forgetting `i = i + 1` creates an **infinite loop**.
- Printing `sum` inside the loop outputs intermediate totals instead of just the final sum.

---

### 2.6 Sum of Digits: Peeling a Number From the Right

**Requirement:** Read a non-negative integer `N` and display the sum of its digits (e.g., `472` -> `4 + 7 + 2 = 13`).

Because numbers are base-10, we can peel off digits from right to left using two operations:
- `N MOD 10` (or `N % 10`) extracts the **last digit** (remainder when divided by 10).
- `N DIV 10` (integer division `N / 10`) **removes the last digit**.

```text
  ( Start ) -> / Read N / -> [ sum = 0 ]
                                  |
                                  v
                            < N > 0 ? > -- No --> / Print sum / -> ( End )
                                  |
                                 Yes
                                  |
                                  v
                      [ sum = sum + (N % 10) ]
                                  |
                                  v
                          [ N = N / 10 ] ---> (Loop back to N > 0 ?)
```

**Dry Run for `N = 516`:**

| `N` Before | Extracted Digit (`N % 10`) | `sum` After | `N` After (`N / 10`) |
| :--- | :--- | :--- | :--- |
| `516` | `6` | `6` | `51` |
| `51` | `1` | `7` | `5` |
| `5` | `5` | `12` | `0` |
| `0` | Loop stops (`0 > 0` is false) | `12` | `0` |

**Edge Case (`N = 0`):** The loop runs `0` times and `sum` remains `0`, which is correct for digit sum. (Note: if the problem instead asks to **count digits**, `0` requires special handling because `0` itself has `1` digit.)

---

### 2.7 Sequential & Slab Problems: Restaurant Bill & Electricity Slabs

- **Restaurant Bill (Pure Sequence):** Read `item1`, `item2`, `deliveryFee`, compute `total = item1 + item2 + deliveryFee`, and display `total`. Do not invent extra discount or free-delivery rules unless stated in the requirement.
- **Electricity Bill Using Slabs:** Rates apply per portion (slab), NOT to the entire unit count at the highest rate:
  - First `100` units: Rs. `2`/unit
  - Next `100` units (`101..200`): Rs. `3`/unit
  - Above `200` units: Rs. `5`/unit
  - Example (`250` units): `(100 * 2) + (100 * 3) + (50 * 5) = 200 + 300 + 250 = 750`.
  - Boundary checks: `0 -> 0`, `100 -> 200`, `101 -> 203`, `200 -> 500`, `201 -> 505`.

---

## 3. Practical Examples & Pseudocode

Below is a clean C++ translation of the **Sum of Digits** and **Current-Champion (Largest of N)** logic to see how directly pseudocode maps to code:

```cpp
#include <iostream>
using namespace std;

int sumOfDigits(int n) {
    if (n < 0) return -1; // Validation
    int sum = 0;
    while (n > 0) {
        int digit = n % 10; // Extract last digit
        sum += digit;       // Accumulate
        n /= 10;            // Peel off last digit
    }
    return sum;
}

int main() {
    int n = 472;
    cout << "Sum of digits: " << sumOfDigits(n) << endl; // Output: 13
    return 0;
}
```

**Key Terms Reference:**

| Term | Meaning |
| :--- | :--- |
| **Validation** | Checking whether input follows allowed rules before processing |
| **Boundary** | A threshold value where behavior may change (e.g., `39` vs `40`, `100` vs `101`) |
| **Accumulator** | A variable storing a growing result, such as `sum` |
| **Counter** | A variable used to track steps or iterations, such as `i` |
| **Identity Value** | Starting value that does not alter the operation (`0` for addition) |
| **Slab** | A portion of a range processed under a single rate/rule |
| **Termination** | The condition that guarantees a loop stops |

---

## 4. Common Pitfalls & Misconceptions

1. **Drawing before understanding:** Always extract the input/output contract and constraints first.
2. **Using hardcoded numbers instead of variables:** Use general names like `marks`, `units`, `total` rather than example literals.
3. **Ignoring invalid input silently:** Always validate input against the stated range (e.g., `0..100` for marks) before computing averages or grades.
4. **Overlapping or misordered branches:** In grade classification or slab billing, checking lower thresholds first traps higher values.
5. **Missing loop progress or misplacing output:** Forgetting `i = i + 1` or `n = n / 10` causes infinite loops; placing `DISPLAY` inside the loop prints partial states.
6. **Not being able to explain a flowchart:** After drawing, verify why every shape exists, what happens on every `No` branch, whether every path reaches `End`, and whether every loop moves toward termination.

---

## 5. Quick Revision Summary

- **DSA is language-independent:** Solve the logic via flowcharts, pseudocode, and dry runs first; C++/Java/Python are just translators.
- **Validation comes before business logic:** Reject invalid data (`< 0` or `> 100`) before computing averages or grades.
- **Current-Champion scales, compound `AND` does not:** Maintaining `largest` as the best value seen so far generalizes seamlessly from 3 numbers to `N` numbers.
- **Order in chained conditionals is algorithmic:** In `if / else if`, the first true branch wins, allowing upper bounds to disappear naturally.
- **Digit peeling (`% 10` and `/ 10`):** Modulo `10` extracts the rightmost digit; integer division by `10` removes it until `N == 0`.

**Self-Test Q&A:**

1. **Why is the Current-Champion pattern preferred over compound conditions (`a >= b && a >= c`) for finding the largest value?**
<details><summary>Answer</summary>Compound conditions only work for a tiny fixed number of inputs (like 3). The Current-Champion pattern compares each new input against a single `largest` variable, so it scales cleanly to `N` inputs using a simple loop.</details>

2. **In Grade Classification, why don't we need to write `marks >= 75 && marks <= 89` for Grade B?**
<details><summary>Answer</summary>Because invalid marks (`> 100`) and Grade A (`>= 90`) are already checked earlier in the `if / else if` chain. If execution reaches the Grade B check, `marks` is already guaranteed to be `<= 89`.</details>

3. **What happens in the Sum of Digits loop if the input is `0`?**
<details><summary>Answer</summary>The condition `N > 0` is immediately false, so the loop runs `0` times and `sum` stays `0`, which is the correct digit sum for `0`. (If counting digits instead of summing, `0` must be handled separately as having `1` digit.)</details>
