# Flowcharts, Pseudocode, and Problem Solving Fundamentals

> **Video:** [Watch on YouTube](https://www.youtube.com/watch?v=N84O4EuJ45w)  
> **Step:** Step 01: Basics | **Module:** 1.1 Fundamentals of Programming | **Type:** Concept / Logic Building  
> **Key Topics:** `flowcharts`, `pseudocode`, `conditionals`, `loops`, `current-champion-pattern`, `digit-extraction`

---

## 1. Core Intuition & Why It Matters

Programming languages are merely translators; the core of Data Structures and Algorithms (DSA) is **pure logic and problem-solving**. Before writing a single line of C++, Java, or Python, a software engineer must be able to visualize execution flow, track variables, and design algorithms using flowcharts and pseudocode.

- **Analogy:** Think of an architect designing a skyscraper. The blueprints (flowcharts/pseudocode) are created and validated long before laying bricks (writing code). If the blueprint is flawed, no amount of masonry skill will save the building.
- **Language Independence:** Knowing hundreds of syntax variants is useless if your algorithmic logic is incorrect. Mastering flowcharts guarantees that you can translate your solution into any programming language effortlessly.

---

## 2. Deep-Dive Breakdown

### 2.1 Basic Flowchart Shapes & Conventions
Flowcharts standardize control flow using specific geometric symbols:
- **Oval (`Start` / `End`):** Represents the entry or exit point of an algorithm.
- **Parallelogram (`Input` / `Output`):** Used for reading input data (e.g., `read n`) or displaying results.
- **Rectangle (`Process`):** Used for variable assignments, arithmetic computations (e.g., `sum = sum + marks`), and state updates.
- **Diamond (`Decision`):** Represents conditional branching (`if / else` or loop termination checks) with `Yes` and `No` paths.

### 2.2 Problem 1: Marks Average & Pass/Fail Status
**Problem Statement:** Read `n` subject marks (each between `0` and `100`). Validate the input constraints; if any mark violates `0 <= marks <= 100`, report an error and stop. Otherwise, calculate the average and determine whether the student passed all subjects (a pass requires every subject to be `>= 40`).

```
[Start] --> [Read n] --> [Init i=1, sum=0, pass=true]
                         |
                         v
                  < i <= n ? > --- (No) ---> [Compute Avg = sum / n] --> [Print Avg & Pass] --> [End]
                         |
                       (Yes)
                         |
                         v
                [Read marks]
                         |
                         v
             < 0 <= marks <= 100 ? >
               /               \
           (No)                 (Yes)
           /                       \
  [Print Invalid & Stop]       [sum = sum + marks]
                                   |
                                   v
                            < marks < 40 ? >
                              /          \
                          (Yes)           (No)
                          /                  \
                 [pass = false]          (Proceed)
                          \                  /
                           v                v
                        [ i = i + 1 ] <-------
                              |
                              +--- (Loop Back)
```

### 2.3 Problem 2: Finding the Largest of N Numbers (Current Champion Pattern)
When finding the maximum among thousands of numbers, manual conditional checks (`A > B and A > C ...`) do not scale. Instead, we use the **Current Champion Pattern**.

- **Core Idea:** Assume the first number (or a value smaller than any possible input like `-1`) is the current champion (largest). As you iterate through the remaining numbers, compare each incoming number against the current champion. If it beats the champion, update the champion.

### 2.4 Problem 3: Sum of Digits via Peeling (Modulo & Integer Division)
To extract individual digits from a number without converting it to a string:
- **Modulo `10` (`n % 10`):** Peels off and returns the **rightmost digit**.
- **Integer Division `10` (`n / 10`):** Removes the rightmost digit, reducing the number's magnitude.

---

## 3. Practical Examples / Pseudocode

### Pseudocode: Sum of Digits
```text
Read n
If n < 0 then
    Print "Invalid Input"
    Stop
End If

sum = 0
While n > 0 do
    digit = n % 10
    sum = sum + digit
    n = n / 10
End While

Print sum
```

### Complexity Table
| Algorithm / Problem | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| **Marks Average & Pass Check** | `O(N)` | `O(1)` | Iterates `N` times to accumulate sum and evaluate flags. |
| **Current Champion (Largest of N)** | `O(N)` | `O(1)` | Single pass comparison against running max. |
| **Sum of Digits** | `O(log10(N))` | `O(1)` | Number of iterations equals the number of digits. |

---

## 4. Common Pitfalls & Misconceptions

- **Infinite Loops:** Forgetting to increment the loop counter variable (`i = i + 1` or `n = n / 10`) results in an infinite loop.
- **Constraint Violations:** Ignoring input constraints (e.g., negative marks or numbers outside `0` to `100`) leads to incorrect averages or runtime crashes.
- **Language Dependency Fallacy:** Believing that memorizing syntax makes you a better problem solver. Logic must precede syntax.

---

## 5. Quick Revision Summary

- **Flowchart Shapes:** Oval = Start/End, Parallelogram = I/O, Rectangle = Process, Diamond = Decision/Condition.
- **Digit Peeling:** Use `n % 10` to get the last digit and `n / 10` to drop it.
- **Current Champion:** Initialize `largest` to a sentinel value (e.g., `-1`), then update whenever `incoming_number > largest`.

### Self-Test Interview Questions
<details>
<summary>Why do we initialize `largest` to `-1` when finding the maximum among non-negative numbers?</summary>
Because `-1` is outside the valid constraint range (`>= 0`), ensuring that the very first valid input will automatically overwrite `-1` and become the initial champion.
</details>

<details>
<summary>How do you extract the last digit of 472 without using strings?</summary>
Perform `472 % 10`, which evaluates to `2`.
</details>

<details>
<summary>What is the time complexity of extracting all digits of a number `N`?</summary>
`O(log10(N))` because the number of digits in `N` is proportional to `log10(N)`.
</details>
