# Dry Runs, Edge Cases, and Debugging

> **Sources:** [Watch on YouTube](https://www.youtube.com/watch?v=WYMmbu9r2Ek) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/dry-runs-edge-cases-and-debugging?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the basics | **Module:** 1.1 Fundamentals of Programming | **Type:** Concept  
> **Key Topics:** `dry-run`, `trace-table`, `edge-cases`, `debugging`, `error-types`, `invariants`

---

## 1. Core Intuition & Why It Matters

A program that compiles and runs without crashing is **not** guaranteed to be correct. It may produce a wrong answer on specific inputs, get stuck in an infinite loop, or fail right at a boundary condition. Beginners often say, *"The computer is giving the wrong answer."* In reality, a computer has no common sense—it executes the exact instructions you wrote, literally.

Therefore, **debugging is investigation, not random editing**. Instead of guessing and changing lines hoping the bug disappears, we use **dry runs**, **trace tables**, and **deliberate edge-case testing** to ask one fundamental question:

> [!IMPORTANT]
> **"At which exact step did the actual logic first become different from the intended logic?"** The final wrong output is only evidence—debugging investigates the transition into the **first wrong state**.

### Relatable Real-World Analogy: The Courier Checkpoints
Imagine a parcel traveling through 10 delivery checkpoints before reaching the customer:

```text
[CP 1] ---> ... ---> [CP 5: OK] ---> [CP 6: DAMAGED] ---> ... ---> [CP 10: Wrong at Delivery]
                         ^                ^
                         |________________|
                    Investigate THIS transition,
                         not Checkpoint 10!
```

- The customer receiving a damaged parcel at **Checkpoint 10** is only the **final wrong output (evidence)**.
- If the parcel was intact at **Checkpoint 5** and damaged at **Checkpoint 6**, investigating Checkpoint 10 wastes time. The root cause lies in the **transition from Checkpoint 5 to Checkpoint 6**.
- Similarly, in programming, the **first wrong state** is your strongest clue to the cause of the bug.

---

## 2. Deep-Dive Breakdown

### 2.1 What Is a Dry Run & Trace Tables?
A **dry run** is the manual execution of an algorithm on paper or mentally using a chosen input, while recording important variable values and decisions. A dry run answers six key questions at every step:
1. **Which instruction executes next?**
2. **What values exist right now?**
3. **Is the condition true or false?**
4. **Which branch is selected?**
5. **Does the loop repeat?**
6. **What is finally displayed?**

A **trace table** organizes a dry run into columns so you can track only the variables that matter (do not trace irrelevant constants). For example, consider summing the digits of `N = 472`:

| Iteration | `N` Before | `digit = N % 10` | `sum` Before | `sum` After | `N = N / 10` | Loop Again (`N > 0`)? |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | `472` | `2` | `0` | `2` | `47` | Yes |
| 2 | `47` | `7` | `2` | `9` | `4` | Yes |
| 3 | `4` | `4` | `9` | `13` | `0` | No |

If you accidentally wrote `N % 100`, the trace table would immediately expose `digit = 72` in Iteration 1 instead of `2`.

---

### 2.2 Expected State vs. Actual State
Debugging requires comparing two versions of the story at every step:
- **Expected State:** What *should* happen according to the problem requirement.
- **Actual State:** What your current algorithm *actually* does.

![Animated trace comparing Expected vs Actual state to locate first divergence](./assets/06_first_divergence_trace.svg)

Suppose the goal is to find the sum from `1` to `5`, and you accidentally wrote `sum = sum + 1` instead of `sum = sum + i`:

| Step (`i`) | Expected `sum` | Actual `sum` | Match? |
| :--- | :--- | :--- | :--- |
| 1 | `1` | `1` | Yes (misleading!) |
| 2 | `3` | `2` | **No (First Divergence)** |
| 3 | `6` | `3` | No |
| 4 | `10` | `4` | No |
| 5 | `15` | `5` | No |

Notice that **Iteration 1 passes**, which proves that one passing step does not prove the logic is correct. Investigation starts at **Iteration 2**, the **first divergence**.

---

### 2.3 The Three Error Families
Every programming mistake falls into one of three mental models:

| Error Type | What Happens | Common Examples | How to Investigate |
| :--- | :--- | :--- | :--- |
| **Syntax Error** | Language grammar is violated; code cannot compile/parse. | Missing semicolon `;`, missing bracket `}`, misspelled keyword. | Read the **full error message** and inspect the reported line **and the line(s) right before it**. |
| **Runtime Error** | Execution starts normally, then crashes mid-way on an illegal operation. | Division by zero (`2 / 0`), out-of-bounds/invalid memory access, missing file. | Reproduce the **triggering input** and trace the **failure path**. |
| **Logical Error** | Program runs cleanly without crashing, but produces the wrong output. | Using `>` instead of `>=`, initializing factorial product to `0` instead of `1`. | Compare **expected vs. actual state** via a dry run / trace table. |

**Crucial Insights:**
- **Syntax Symptom vs. Root Cause:** If you forget a semicolon on Line 8 (`int a = 6`), the compiler might only notice something is wrong when it tries to parse Line 9 (`int b = 7;`). Always inspect nearby lines above the highlighted error.
- **Logical Bugs Are Deceptive:** They can produce completely believable outputs without crashing (e.g., passing sample cases while failing hidden boundary tests).

---

### 2.4 Edge Cases, Invalid Inputs & Exceptional Situations
These terms are closely related but require different handling in your code:

| Case Type | Meaning | Example (Voting / Grading) | Expected Response |
| :--- | :--- | :--- | :--- |
| **Normal Case** | Common, valid input in the middle of the domain. | `age = 25` | Compute normally. |
| **Edge Case** | **Valid** input right at or near a boundary/rule change. | `age = 18` or `marks = 40` | Compute edge output **correctly** (must pass!). |
| **Invalid Input** | Data outside the allowed contract. | `age = -5` or `marks = -10` | Reject / validate input clearly. |
| **Exceptional Situation** | External environment failure interrupting normal flow. | Network failure during payment. | Recover, retry, or fail gracefully with an exception. |

---

### 2.5 Designing Deliberate Tests (Test Kit)
More random tests do not automatically mean better testing. A few strategically chosen tests expose far more assumptions. For a condition like `marks >= 40`, testing `39, 40, 41` (the **boundary pair**) is much stronger than testing `10, 55, 80` because it immediately catches `>` vs. `>=` mistakes.

Use this **Deliberate Test Kit** when validating any algorithm:
1. **Typical Case:** Confirms basic expected behavior.
2. **Boundary Pair:** Values just below, at, and just above rule thresholds (e.g., `39, 40, 41`).
3. **Equality / Duplicates:** Checks tie-breaking and comparison logic.
4. **Zero:** Catches division by zero, empty counts, and multiplication bugs.
5. **Negative Values:** Tests validation or signed arithmetic.
6. **Smallest Meaningful Input:** E.g., `N = 0` or `N = 1`, which exposes initialization mistakes.
7. **Invalid Input:** Verifies bad data is rejected.
8. **Path Coverage:** Ensures every branch (`if` / `else if` / `else`) in your flowchart/code is executed by at least one test case.

---

### 2.6 The Eight-Step Debugging Loop
Follow this disciplined loop whenever your code fails:

```mermaid
flowchart LR
    S1["1. Reproduce"] --> S2["2. Predict"]
    S2 --> S3["3. Reduce"]
    S3 --> S4["4. Trace"]
    S4 --> S5["5. Locate"]
    S5 --> S6["6. Explain"]
    S6 --> S7["7. Fix"]
    S7 --> S8["8. Retest"]
    S8 -- "Regression found" --> S4
```

1. **Reproduce:** Find an input that reliably triggers the failure.
2. **Predict:** Manually compute the exact expected output for that input.
3. **Reduce:** Shrink the failing input to the **smallest** case that still fails with the same pattern (tracing a 3-element array is much faster than tracing 1,000 elements).
4. **Trace:** Dry-run step by step, recording variable values, conditions, and branches.
5. **Locate:** Find the **first divergence** where actual state differs from expected state.
6. **Explain:** Form a **strong explanation** of the cause (e.g., *"The product stays 0 because the accumulator starts at 0"*), NOT a **weak explanation** (e.g., *"Changing it to 1 seems to work"*).
7. **Fix:** Make the smallest, most focused change needed.
8. **Retest:** Run the fixed code on the failing case, nearby edge cases, **and all previously passing cases** to guard against **regressions** (previously working behavior broken by a later change).

---

### 2.7 Invariants: Truth That Stays True
An **invariant** is a statement that remains true at a specific point during every iteration of a loop.

> [!TIP]
> **Invariant Habit:** Finish this sentence for every loop variable: *"After every iteration, this variable represents ______."*

- **Sum from `1` to `N`:** Before processing `i`, `sum` holds the total of all numbers from `1` to `i - 1`.
- **Find Maximum:** After processing each element, `largest` holds the maximum value seen so far.

---

## 3. Practical Examples & C++ Snippets

### Example 1: Factorial Always Returns Zero (Initialization Bug)
If `answer` is initialized to `0`, every multiplication `0 * i` yields `0`. Using the multiplicative identity `1` fixes the bug:

```diff
- long long answer = 0; // BUG: 0 * 1 * 2 * ... * n = 0
+ long long answer = 1; // FIX: 1 is the multiplicative identity (0! = 1)
```

```cpp
#include <iostream>
using namespace std;

// Note: 32-bit int overflows at n >= 13 (13! > 2^31 - 1); use long long up to n = 20.
// Assumes n >= 0.
long long factorial(int n) {
    long long answer = 1;

    for (int i = 1; i <= n; i++) {
        answer = answer * i;
    }
    return answer;
}
```

### Example 2: Loop Never Stops (Missing State Update)
A loop must update a variable that moves it toward its stopping condition.

```cpp
void printOneToN(int n) {
    int i = 1;
    while (i <= n) {
        cout << i << " ";
        i++; // FIX: Without this, i stays 1 forever (infinite loop)
    }
}
```

### Example 3: Wrong Grade at Boundaries (`>` vs. `>=`)
Using strict `>` instead of `>=` fails right on the boundary values (`90`, `75`, `60`, `40`).

```cpp
// Assumes 0 <= marks <= 100 (validate range first if inputs can be out of bounds)
char getGrade(int marks) {
    // BUGGY: if (marks > 90) -> marks = 90 falls through to 'B'
    if (marks >= 90) return 'A';      // Boundary test: 89, 90, 91
    else if (marks >= 75) return 'B'; // Boundary test: 74, 75, 76
    else if (marks >= 60) return 'C';
    else if (marks >= 40) return 'D'; // Boundary test: 39, 40, 41
    else return 'F';
}
```

---

## 4. Common Pitfalls & Misconceptions

| Misconception | Better Understanding |
| :--- | :--- |
| Debugging starts only after code is written | Flowcharts and pseudocode can already contain logical bugs; dry-run them first. |
| If the program does not crash, it is correct | Logical errors produce believable wrong output without crashing. |
| More tests always mean better testing | A few strategic boundary and path-coverage tests catch more bugs than 50 random middle-value tests. |
| Edge case means invalid input | Edge cases are **valid** inputs near boundaries (e.g., `age = 18`). Invalid inputs violate the contract (e.g., `age = -5`). |
| The highlighted error line is always the root cause | For syntax errors, it may only be where the compiler first noticed the symptom. |
| Changing many things at once is faster | It hides which change fixed (or broke) the behavior. Change one thing at a time. |
| Fixing the failing test case means you're done | Always **retest** other cases to ensure your fix did not introduce a **regression**. |

---

## 5. Quick Revision Summary

- **Dry Runs & Trace Tables** simulate execution step by step on paper to catch the **first divergence** between expected state and actual state.
- **Three Error Families:** **Syntax** (grammar violations), **Runtime** (crashes mid-execution like `/ 0`), and **Logical** (wrong output without crashing).
- **Deliberate Testing** targets boundary pairs (e.g., `39, 40, 41`), `0`, negatives, duplicates, smallest inputs, invalid inputs, and full path coverage.
- **8-Step Debugging Loop:** `Reproduce -> Predict -> Reduce -> Trace -> Locate -> Explain -> Fix -> Retest`.
- **Invariants** describe what a variable guarantees after every loop iteration, keeping loop logic provably sound.

### Self-Test Q&A

1. **Why is "Changing `answer` to `1` seems to work" considered a weak explanation during debugging?**  
   <details><summary>Answer</summary>It only states that a random edit made the symptom disappear without explaining the root cause. A strong explanation states <em>why</em> it failed: "Initializing <code>answer = 0</code> caused every multiplication <code>0 * i</code> to remain <code>0</code>; starting at the multiplicative identity <code>1</code> preserves the running product."</details>

2. **For the condition `marks >= 40`, why is testing `39, 40, 41` better than testing `20, 55, 85`?**  
   <details><summary>Answer</summary>Middle values like <code>20, 55, 85</code> pass even if you accidentally wrote <code>marks &gt; 40</code> instead of <code>marks &gt;= 40</code>. Testing the exact boundary pair <code>39, 40, 41</code> immediately exposes off-by-one and strict-vs-inclusive comparison bugs.</details>

3. **Why is Step 8 (Retest) mandatory even after your fix passes the originally failing test case?**  
   <details><summary>Answer</summary>A fix tailored to one failing input can accidentally break previously working cases—a problem known as a <strong>regression</strong>. Retesting nearby edge cases and previously passing tests ensures overall correctness.</details>
