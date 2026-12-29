# Flowchart Problem-Solving

> **Sources:** [Watch on YouTube](https://youtu.be/N84O4EuJ45w) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/flowchart-problem-solving?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1 — Basics | **Module:** 1.01 Fundamentals of Programming | **Type:** Concept  
> **Key Topics:** `flowchart-problem-solving`, `validation-vs-business-logic`, `current-champion-pattern`, `chained-conditions`, `loops`, `digit-peeling`, `slab-billing`, `dry-run`

---

## 1. Core Intuition & Why It Matters

A programming language can express a solution, **but it cannot fix unclear thinking**. If your underlying logic is flawed, your code will produce wrong results even when every semicolon and bracket is syntactically perfect. You can memorize hundreds of languages, yet still fail if you cannot reason through a problem step by step.

Think of a **programming language as a translator**, not the brain:

- **The Problem-Solving Brain:** Decides *what* must happen, in *what order*, under *which conditions*, and *when to stop*.
- **The Language Translator (C++, Java, Python):** Merely translates your clear flowchart or pseudocode into instructions a computer executes.

Flowcharts and pseudocode force you to **slow down** before typing code. They let you visually separate inputs, calculations, branches, loops, validation rules, and termination points—turning vague ideas into executable logic.

### The 6-Step Problem-Solving Cycle

```text
Understand ==> Model ==> Draw ==> Dry-run ==> Challenge ==> Write pseudocode
```

### Questions to Ask Before Drawing Any Flowchart

A flowchart should represent **executable logic**, not random thoughts. Always extract the problem contract first:

1. **What is the problem asking?** (Core objective)
2. **What inputs are given?** (Types, count, allowed range)
3. **What output is required?** (Exact format, final result vs intermediate prints)
4. **What calculations are needed?** (Formulas, running totals, integer vs decimal division)
5. **Which conditions create different paths?** (Branches, mutually exclusive rules)
6. **Which actions repeat?** (Fixed count vs condition-driven loops)
7. **Which boundaries or invalid cases matter?** (Out-of-range inputs, ties, zeros, negatives)

---

## 2. Deep-Dive Breakdown

Every problem in this module—from billing to digit peeling—is built from the same small set of mental building blocks: **sequence**, **selection (branching)**, **iteration (loops)**, **counters**, **accumulators**, **flags**, and **dry runs**.

### 2.1 Student Result: Validation Before Meaning

**Requirement (3-subject version):**
Read marks in three subjects, each from `0` to `100`. If any input is outside `[0, 100]`, display `Invalid marks` and stop immediately. Otherwise, compute the average and display `Pass` only when **every** subject is at least `40` (else `Fail`).

**Generalized version (taught in video for `N` subjects):**
Read `N`, then read `N` marks one by one. Validate each mark against `[0, 100]`, accumulate the sum, and maintain a boolean flag `pass = true` that flips to `false` if *any* mark is `< 40` (and stays `false` permanently).

**Core Separation of Concerns:**
- **Validation** asks: *Is this data allowed?* (e.g., `105` or `-14` violates the contract; averaging invalid marks has no valid meaning).
- **Business Logic** asks: *What does valid data mean?* (e.g., a high average of `70` from `90, 90, 30` must **not** hide a failed subject).

```text
                    ( Start )
                        |
                        v
                   / Read N /
                        |
                        v
      [ i = 1, sum = 0, pass = true ]
                        |
                        v
                < i <= N ? > ---- No ----> [ avg = sum / N ]
                   |                              |
                  Yes                             v
                   |                      / Print avg, pass /
                   v                              |
              / Read marks /                      |
                   |                              |
                   v                              v
       < 0 <= marks <= 100 ? > -- No --> / Print "Invalid" / --> ( End )
                   |
                  Yes
                   |
                   v
          [ sum = sum + marks ]
                   |
                   v
            < marks < 40 ? > -- Yes --> [ pass = false ]
                   |                            |
                   No <-------------------------+
                   |
                   v
              [ i = i + 1 ]
                   |
                   +--------> (loop back to < i <= N ? >)
```

> **Note:** In the video's board sketch for the `N`-subject average, `sum / 3` was momentarily written for the `N = 3` walkthrough, while the general formula is `sum / N`.

**Key Idea:** *Always check whether the data is valid **before** deciding what the valid data means.*

---

### 2.2 Largest of Three (and `N`): Compound Conditions vs Current-Champion

**Requirement:** Read three numbers `a, b, c` and display the largest value (if there is a tie, just output that largest value, e.g., `7, 7, 2 -> 7`).

#### Approach A: Compound Conditions
- Check if `a >= b AND a >= c` -> output `a`.
- Else check if `b >= c` -> output `b` (no need to re-check `b` against `a`, since the first check already proved `a` is not the sole/tied winner).
- Else -> output `c`.

```text
            < a >= b AND a >= c ? >
              /                 \
            Yes                  No
            /                     \
     / Print a /           < b >= c ? >
                            /        \
                          Yes         No
                          /             \
                   / Print b /      / Print c /
```

**Limitation:** Compound conditions become **absurd and unscalable** for `100` or `1,000` numbers. Imagine writing `x1 >= x2 AND x1 >= x3 AND ... AND x1 >= x1000`!

#### Approach B: Current-Champion Pattern (Scalable)
Instead of comparing everything against everything, maintain a single variable `largest` representing **the greatest value seen so far**:

1. Assume the first value is the current champion (`largest = a`).
2. Compare `b` against `largest`; if `b > largest`, crown `b` as the new champion.
3. Compare `c` against `largest`; if `c > largest`, crown `c` as the new champion.

**Generalizing to `N` non-negative numbers (`>= 0`):**
Initialize `i = 1` and `largest = -1` (a sentinel *strictly below* the valid range `[0, infinity)`). Loop `N` times: read `number`, and if `number > largest`, update `largest = number`.

> **Caution on negative numbers:** If inputs can be negative (like `-8, -3, -12`), initializing `largest = -1` or `0` breaks! You must either initialize `largest` to the **first actual input** or a value strictly lower than the minimum allowed constraint.

**Key Idea:** *A small-problem model (`largest = greatest seen so far`) naturally grows into a reusable loop algorithm.*

---

### 2.3 Grade Classification: The First True Branch Wins

**Requirement:** Read a mark from `0` to `100` and assign a grade:

| Marks Range | Grade |
| --- | --- |
| `90` to `100` | `A` |
| `75` to `89` | `B` |
| `60` to `74` | `C` |
| `40` to `59` | `D` |
| `0` to `39` | `F` |
| `< 0` or `> 100` | `Invalid` |

**Why Condition Order Matters (Wrong Order Example):**
In a chained `if / else if` ladder, **the very first true branch wins** and all remaining branches are skipped. If you check `marks >= 40` *before* `marks >= 90`:
- Input `95` satisfies `marks >= 40` -> wrongly classified as **`D`**!

**Why Upper Bounds Can Disappear:**
Once you validate `0 <= marks <= 100` first, and then check `marks >= 90` and it fails, execution **already knows** `marks < 90`. Therefore, the next branch only needs `marks >= 75` (not `75 <= marks <= 89`).

```text
          / Read marks /
                |
                v
    < marks < 0 OR marks > 100 > -- Yes --> / Print "Invalid" /
                |
                No
                v
          < marks >= 90 > --------- Yes --> / Print "A" /
                |
                No
                v
          < marks >= 75 > --------- Yes --> / Print "B" /
                |
                No
                v
          < marks >= 60 > --------- Yes --> / Print "C" /
                |
                No
                v
          < marks >= 40 > --------- Yes --> / Print "D" /
                |
                No
                v
          / Print "F" /
```

**Boundary Suite:**

| Mark | `-1` | `0` | `39` | `40` | `59` | `60` | `74` | `75` | `89` | `90` | `100` | `101` |
| --- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Result** | Invalid | `F` | `F` | `D` | `D` | `C` | `C` | `B` | `B` | `A` | `A` | Invalid |

**Key Idea:** *Branch order is part of the algorithm, not a formatting choice.*

---

### 2.4 Sum From 1 to N: Build Any Loop from 4 Questions

**Requirement:** Read a positive integer `N` and compute `1 + 2 + ... + N` using a loop. (Note: While the math formula `N * (N + 1) / 2` gives the answer in `O(1)`, this problem specifically teaches how to construct a loop.)

#### The 4-Question Loop Blueprint

| # | Question | In Sum `1` to `N` |
| --- | --- | --- |
| 1 | **Starting state?** | `sum = 0`, `i = 1` (`0` is the additive identity) |
| 2 | **Continue while?** | `i <= N` |
| 3 | **Repeated work?** | `sum = sum + i` |
| 4 | **Progress (update)?** | `i = i + 1` |

```text
             ( Start )
                 |
                 v
            / Read N /
                 |
                 v
        [ i = 1, sum = 0 ]
                 |
                 v
           < i <= N ? > ---- No ----> / Print sum / --> ( End )
                 |
                Yes
                 |
                 v
         [ sum = sum + i ]
                 |
                 v
           [ i = i + 1 ]
                 |
                 +--------> (loop back to < i <= N ? >)
```

#### Failure Scanner for Loops
- Using `i < N` instead of `i <= N` misses the final value `N`.
- Forgetting `i = i + 1` creates an **infinite loop**.
- Putting `DISPLAY sum` *inside* the loop prints intermediate running totals instead of the final answer.
- Failing to validate non-positive `N` (`N <= 0`) violates the contract.

---

### 2.5 Sum of Digits: Peel the Number from the Right

**Requirement:** Read a non-negative integer `N` and display the sum of its digits (e.g., `472 -> 4 + 7 + 2 = 13`).

**Mathematical Intuition:**
Think of finding the remainder relative to the closest lower multiple of `10`:
- `472`: closest lower multiple of `10` is `470` -> remainder `2` -> `472 MOD 10 = 2`.
- `478`: closest lower multiple of `10` is `470` -> remainder `8` -> `478 MOD 10 = 8`.
- `476`: closest lower multiple of `10` is `470` -> remainder `6` -> `476 MOD 10 = 6`.

Two operations extract every digit from right to left:
1. **Extract last digit:** `digit = N MOD 10` (in C++: `N % 10`).
2. **Peel/remove last digit:** `N = N DIV 10` (integer division in C++: `N / 10`).

```text
             ( Start )
                 |
                 v
            / Read N /
                 |
                 v
           [ sum = 0 ]
                 |
                 v
            < N > 0 ? > ---- No ----> / Print sum / --> ( End )
                 |
                Yes
                 |
                 v
       [ sum = sum + (N % 10) ]
                 |
                 v
           [ N = N / 10 ]
                 |
                 +--------> (loop back to < N > 0 ? >)
```

**Note on Input `0`:**
- For **sum of digits**, `N = 0` skips the `while (N > 0)` loop and keeps `sum = 0`, which is **correct**.
- For **counting digits**, `N = 0` needs special handling because `0` itself has `1` digit.

---

### 2.6 Restaurant Bill: Pure Sequence

**Requirement:** Read the prices of two food items (`item1`, `item2`) and a `deliveryFee`. Display the total payable amount.

If all values are assumed valid, there are **no decisions and no loops**—just pure sequence:
1. Read `item1, item2, deliveryFee`.
2. Calculate `total = item1 + item2 + deliveryFee`.
3. Display `total`.

> **Design Discipline:** Do **not** invent unstated rules like discounts or free-delivery thresholds unless the requirement explicitly specifies them. Solve the stated contract first.

---

### 2.7 Electricity Bill Using Slabs: Portion-Wise Rules

**Requirement:** Calculate an electricity bill using progressive slabs:
- **First 100 units:** Rs. `2` per unit
- **Next 100 units (`101` to `200`):** Rs. `3` per unit
- **Units above `200`:** Rs. `5` per unit

**Common Misconception:** Slab billing does **NOT** charge *all* units at the highest rate reached. Each slice of units is billed under its own rule.

For **`250` units**:

| Portion | Calculation | Amount |
| --- | --- | :---: |
| First `100` units | `100 * 2` | `200` |
| Next `100` units | `100 * 3` | `300` |
| Remaining `50` units | `50 * 5` | `250` |
| **Total Bill** | `200 + 300 + 250` | **`750`** |

**Boundary Checks:**

| Units | `0` | `100` | `101` | `200` | `201` | `250` |
| --- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Bill (Rs.)** | `0` | `200` | `203` | `500` | `505` | `750` |

**Key Idea:** *In slab pricing, each portion of a range is charged under its own rule.*

---

### 2.8 Key Terms Reference

| Term | Meaning |
| --- | --- |
| **Validation** | Checking whether input follows allowed contract rules |
| **Boundary** | A value right where program behavior changes (e.g., `39` vs `40`, `100` vs `101`) |
| **Accumulator** | A variable that stores a growing result (e.g., `sum`) |
| **Counter** | A variable used to count steps, items, or iterations (e.g., `i`) |
| **Identity value** | Starting value that does not change an operation (e.g., `0` for addition) |
| **Slab** | A portion of a numeric range processed under one pricing/logic rule |
| **Trace / Dry run** | Step-by-step execution table tracking variable states by hand |
| **Termination** | The condition/progress guarantee that forces a loop to stop |

---

## 3. Practical Examples / Pseudocode

### 3.1 Student Result (Pseudocode & Dry Runs)

**3-Subject Pseudocode:**
```text
READ m1, m2, m3

IF m1 < 0 OR m1 > 100 OR
   m2 < 0 OR m2 > 100 OR
   m3 < 0 OR m3 > 100
    DISPLAY "Invalid marks"
    STOP
END IF

SET average = (m1 + m2 + m3) / 3

IF m1 >= 40 AND m2 >= 40 AND m3 >= 40
    DISPLAY average, "Pass"
ELSE
    DISPLAY average, "Fail"
END IF
```

**Dry Runs:**

| Input Marks | Average | Result | Reason |
| --- | :---: | :---: | --- |
| `70, 80, 90` | `80` | `Pass` | All marks valid and `>= 40` |
| `90, 90, 30` | `70` | `Fail` | One subject below `40` |
| `60, 70, 30` | `53.33` | `Fail` | Third mark (`30`) flips `pass` flag to `false` |
| `90, 105, 80` | *(not computed)* | `Invalid marks` | `105` violates `[0, 100]` |
| `60, 70, -14` | *(not computed)* | `Invalid marks` | `-14` violates `[0, 100]` |

---

### 3.2 Largest of Three Numbers (Current-Champion Dry Runs)

```text
READ a, b, c
SET largest = a

IF b > largest
    SET largest = b
END IF

IF c > largest
    SET largest = c
END IF

DISPLAY largest
```

| Input `(a, b, c)` | Start `largest` | After comparing `b` | After comparing `c` | Output |
| --- | :---: | :---: | :---: | :---: |
| `7, 8, 2` | `7` | `8` | `8` | `8` |
| `7, 7, 2` | `7` | `7` | `7` | `7` |
| `5, 5, 5` | `5` | `5` | `5` | `5` |
| `-8, -3, -12` | `-8` | `-3` | `-3` | `-3` |

**C++ Equivalent (for `N` numbers with `number >= 0`):**
```cpp
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int largest = -1; // valid sentinel since all numbers >= 0
    for (int i = 1; i <= n; i++) {
        int number;
        cin >> number;
        if (number > largest) {
            largest = number;
        }
    }
    cout << largest << '\n';
    return 0;
}
```
> **Note:** For general integers (including negatives), read the first number directly into `largest` (after checking `n > 0`) and loop for the remaining `n - 1` inputs.

---

### 3.3 Grade Classification (C++)

```cpp
#include <iostream>
using namespace std;

int main() {
    int marks;
    cin >> marks;

    if (marks < 0 || marks > 100) {
        cout << "Invalid\n";
    } else if (marks >= 90) {
        cout << "A\n";
    } else if (marks >= 75) {
        cout << "B\n";
    } else if (marks >= 60) {
        cout << "C\n";
    } else if (marks >= 40) {
        cout << "D\n";
    } else {
        cout << "F\n";
    }
    return 0;
}
```

---

### 3.4 Sum From 1 to N (Dry Run for `N = 5`)

| Before Iteration | Operation | `sum` After | `i` After |
| --- | --- | :---: | :---: |
| `i = 1, sum = 0` | `sum = 0 + 1` | `1` | `2` |
| `i = 2, sum = 1` | `sum = 1 + 2` | `3` | `3` |
| `i = 3, sum = 3` | `sum = 3 + 3` | `6` | `4` |
| `i = 4, sum = 6` | `sum = 6 + 4` | `10` | `5` |
| `i = 5, sum = 10` | `sum = 10 + 5` | `15` | `6` |

At `i = 6`, `6 <= 5` is false -> loop terminates, outputs **`15`**.

---

### 3.5 Sum of Digits (Dry Runs & C++)

**Dry run for `472`:**

| `N` Before | `digit = N % 10` | `sum` After | `N = N / 10` |
| :---: | :---: | :---: | :---: |
| `472` | `2` | `2` | `47` |
| `47` | `7` | `9` | `4` |
| `4` | `4` | `13` | `0` |

**Dry run for `516`:** `6` (`sum=6, N=51`) -> `1` (`sum=7, N=5`) -> `5` (`sum=12, N=0`) -> Output: **`12`**.

**C++ Equivalent:**
```cpp
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n < 0) {
        cout << "Invalid\n";
        return 0;
    }

    int sum = 0;
    while (n > 0) {
        int digit = n % 10; // extract last digit
        sum += digit;       // accumulate
        n /= 10;            // peel last digit
    }
    cout << sum << '\n';
    return 0;
}
```

---

### 3.6 Electricity Bill Using Slabs (Pseudocode)

```text
READ units

IF units < 0
    DISPLAY "Invalid"
    STOP
END IF

IF units <= 100
    SET bill = units * 2
ELSE IF units <= 200
    SET bill = 100 * 2 + (units - 100) * 3
ELSE
    SET bill = 100 * 2 + 100 * 3 + (units - 200) * 5
END IF

DISPLAY bill
```

---

## 4. Common Pitfalls & Misconceptions

| Mistake | Why It Breaks | Better Habit |
| --- | --- | --- |
| Drawing before understanding | Produces messy, buggy shapes | Extract the input/output/validation contract first |
| Using hardcoded examples instead of variables | Works for one test case only | Use general names like `total`, `marks`, `units`, `N` |
| Ignoring invalid input silently | Produces meaningless averages/bills | Validate input first, or state it is guaranteed valid |
| Overlapping/misordered `if-else if` branches | `marks >= 40` traps `95` as `D` | Check highest thresholds first (first true branch wins) |
| Missing loop update (`i = i + 1`) | Loop runs forever (infinite loop) | Verify progress toward termination on every branch |
| Using `i < N` instead of `i <= N` | Off-by-one error; misses `N` | Check both the first and final boundary iteration |
| Printing final result inside the loop | Emits intermediate totals repeatedly | Place final output *after* the termination path |
| Charging entire usage at the top slab rate | Overbills `250` units as `1250` instead of `750` | Split usage into distinct portions and price each slice |
| Hiding complex logic in one vague box | Masks bugs during dry runs | Break validation, calculation, and updates into precise steps |
| Showing only happy/success paths | Misses fail/invalid edge cases | Always trace failure and boundary cases |

### Quick Self-Check After Drawing Any Flowchart
If you can't answer these for every box, you memorized the diagram instead of understanding it:
- Why is this input needed?
- Why is this condition placed *before* that action?
- What happens when this condition is `false`?
- Does every path terminate cleanly?
- Does every loop provably move toward stopping?

---

## 5. Quick Revision Summary

- **Logic first, language second:** A programming language is only a translator; master `Understand => Model => Draw => Dry-run => Challenge => Write pseudocode` before coding.
- **Validation precedes business logic:** Reject invalid inputs (e.g., marks outside `[0, 100]`, negative units/numbers) before computing averages, grades, or bills.
- **Prefer scalable patterns:** The **Current-Champion** pattern (`largest` = best seen so far) generalizes seamlessly from 3 numbers to `N` numbers, unlike compound `AND` chains.
- **Order rules the branches:** In chained `if / else if` ladders, the first true branch wins—allowing lower checks to drop redundant upper bounds.
- **Peeling numbers right-to-left:** `N % 10` extracts the last digit; integer division `N / 10` peels it off until `N == 0`.
- **Loop checklist:** Starting state, continuation condition, repeated work, and progress update—missing any one breaks the loop.

### Self-Test Questions

**Q1:** In the Student Result problem for `N` subjects, why can't we just check `average >= 40` to decide `Pass`?
<details><summary>Answer</summary>

Because a student with marks `90, 90, 30` has a high average of `70`, yet failed one subject (`30 < 40`). The contract requires **every** individual subject to be at least `40`, which is tracked using a `pass` flag that starts `true` and flips permanently to `false` if any mark is `< 40`.
</details>

**Q2:** Why does initializing `largest = -1` work in the video's `N`-number Current-Champion flowchart, and when would it fail?
<details><summary>Answer</summary>

It works only because the problem constraint explicitly guarantees every input number is `>= 0`, making `-1` strictly smaller than any valid input. If negative numbers (like `-8, -3, -12`) are allowed, `-1` would wrongly win! In that case, initialize `largest` to the first input number (or strictly below the minimum constraint).
</details>

**Q3:** For Grade Classification, what happens if input is `95` and you accidentally check `marks >= 40` first?
<details><summary>Answer</summary>

In a chained `if / else if` decision structure, the **first true branch wins** and remaining branches are skipped. Since `95 >= 40` is true, it would wrongly classify `95` as grade `D` instead of `A`.
</details>

**Q4:** In the Sum of Digits algorithm (`while N > 0`), what happens for input `N = 0`? When does `N = 0` need special handling?
<details><summary>Answer</summary>

The loop runs `0` times and `sum` stays `0`, which is **correct** for digit sum. It only needs special handling when *counting* digits, because `0` itself has `1` digit rather than `0`.
</details>