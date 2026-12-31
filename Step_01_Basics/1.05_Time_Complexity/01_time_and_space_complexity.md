# Time and Space Complexity Explained

> **Sources:** [Watch on YouTube](https://youtu.be/FPu9Uld7W-E) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/time-and-space-complexity-explained-with-examples?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.05 Time Complexity | **Type:** Concept  
> **Key Topics:** `time-complexity`, `space-complexity`, `big-o-notation`, `asymptotic-analysis`, `auxiliary-space`, `amortized-complexity`

---

## 1. Core Intuition & Why It Matters

Two programs can solve the exact same problem and produce the exact same correct output, yet behave drastically differently at scale. A solution that feels instant on 100 items can completely freeze or time out on 1,000,000 items.

In technical interviews and software engineering, interviewers do **not** copy your code onto a computer and measure it with a stopwatch. Instead, they evaluate the **Time Complexity** and **Space Complexity** of your algorithm to reason about how it scales.

* **Time Complexity** measures how the **rate of computational work (number of operations)** grows as the input size `N` becomes larger.
* **Space Complexity** measures how the **peak memory requirement** grows as the input size `N` becomes larger.

### Real-World Analogy: Old Windows Laptop vs. New MacBook

Suppose you run the exact same piece of code on two machines:
* An **old Windows machine** finishes in `2 seconds`.
* A **new MacBook** finishes in `1 second`.

Did your code suddenly become twice as fast algorithmically? **No.** Execution time in seconds depends on hardware and environment factors:
1. Processor speed (CPU).
2. Available memory (RAM).
3. Programming language and compiler/runtime implementation.
4. Background processes running on the OS.
5. The specific input values provided.

Because wall-clock time fluctuates from machine to machine, **Time Complexity is never equal to the time taken in seconds**. Instead, it captures the **rate of growth** as input size `N` increases:

```text
  Old Windows Machine                New MacBook
  Time (s)                           Time (s)
   6 |            * (30, 6s)          6 |
   5 |                                5 |
   4 |        * (20, 4s)              4 |
   3 |                                3 |            * (40, 3s)
   2 |    * (10, 2s)                  2 |        * (20, 2s)
   1 |  / (theta slope)               1 |    * (10, 1s)
   0 +----+----+----+---> N           0 +----+----+----+---> N
     0   10   20   30                   0   10   20   40
```

Both machines exhibit a **linear growth rate** — time grows proportionally to `N`. Note that the exact slope between two measured points depends on the machine, while asymptotic complexity captures the overall growth shape. *(Fact-check note: on the video whiteboard around `05:27`, Striver plots `(10, 1s), (20, 2s), (40, 3s)` for the MacBook — a truly constant linear slope doubling with `N` would be `(10, 1s), (20, 2s), (30, 3s)` / `(40, 4s)`.)*

---

## 2. Deep-Dive Breakdown

### 2.1 Understanding Input Size (`N`)

Before analyzing any algorithm, identify what represents the size of the problem — typically written as `N`.

| Input | Meaning of `N` |
| --- | --- |
| A collection/array of marks | Number of marks |
| A string | Number of characters |
| A collection of records | Number of records |
| A square grid | Number of rows (`N × N` total cells) |
| A rectangular grid (`N` rows, `M` columns) | Two variables: `N × M` total cells |

* For `[85, 72, 91, 80]`, the input size is **`N = 4`**. The largest value (`91`) is **not** the input size.
* When two **independent** collections are involved, keep their sizes separate as `N` and `M` (do **not** merge `O(N + M)` into `O(N)` unless a relation between them is stated).

---

### 2.2 Counting Basic Operations (Unit-Cost Model)

An algorithm consists of basic operations assumed to take constant `O(1)` time under the **unit-cost model**:
* Reading or writing an element by index (`arr[i]`).
* Comparing two ordinary numbers (`a < b`).
* Updating a counter or variable (`count++`, `i = 1`).
* Basic arithmetic on fixed-size numeric types (`a + b`).

*(Note: Operations on huge arbitrary-precision integers, long strings, or expensive custom comparators require deeper analysis.)*

Let `T(N)` be the operation count for input size `N`. Consider the loop:

```cpp
for (int i = 1; i <= N; i++) {
    cout << "Raj";
}
```

Counting manually:
* Initialization (`i = 1`): `1` step.
* Each of the `N` iterations does roughly `3` operations: **check** (`i <= N`), **execute/print** (`cout << "Raj"`), **increment** (`i++`).
* Final failed loop check (`i == N + 1`): `1` step.
* Total: `T(N) = 1 + 3N + 1 = 3N + 2`.
* At `N = 10`, `T(10) = 32`. At `N = 100`, `T(100) = 302`.

As `N` grows, work grows in direct proportion to `N`.

---

### 2.3 The Three Golden Rules for Computing Big-O

Counting every single assignment and comparison manually for large programs is impractical. Follow these three rules:

1. **Always analyze the Worst-Case Scenario**
   * Think like a system designer: if building a platform, do you design it to survive **1 user** or **1 million users**? You prepare for the worst case so your system scales reliably.
2. **Avoid Constants**
   * Consider `O(4N^3 + 3N^2 + 8)`. At `N = 10^5`:
     ```text
     4 × (10^5)^3  +  3 × (10^5)^2  +  8
     = 4 × 10^15   +  3 × 10^10     +  8
     ```
     Adding `8` to `4 × 10^15` is like giving `$1` to someone who earns `$1,000,000` — completely insignificant. Similarly, an extra `int x = 2;` before a `3N`-step loop turns `O(3N + 1)` into `O(3N)`, and dropping the constant multiplier `3` simplifies it to **`O(N)`**.
3. **Avoid Lower-Order Terms**
   * In the same expression `4 × 10^15 + 3 × 10^10`, `10^10` is `100,000×` smaller than `10^15`. The **dominant term** drives growth, so `O(4N^3 + 3N^2 + 8)` simplifies to **`O(N^3)`**.
   * Similarly, `N(N - 1) / 2 = N^2 / 2 - N / 2` simplifies to **`O(N^2)`**.

---

### 2.4 Asymptotic Notations: Big-O, Big-Omega, Big-Theta

Asymptotic analysis studies growth rates as `N` becomes sufficiently large, ignoring constant multipliers and lower-order terms.

| Notation | Name | Bound Type | Meaning |
| --- | --- | --- | --- |
| `O(g(N))` | **Big-O** | **Upper Bound** | Growth will not exceed a constant multiple of `g(N)` |
| `Ω(g(N))` | **Big-Omega** | **Lower Bound** | Growth is at least a constant multiple of `g(N)` |
| `Θ(g(N))` | **Big-Theta** | **Tight Bound** | Matching upper and lower bounds (`c1 × g(N) ≤ T(N) ≤ c2 × g(N)`) |

For `T(N) = 3N + 2` whenever `N ≥ 1`:
* `3N ≤ 3N + 2 ≤ 5N` → bounded below by `3N` and above by `5N`, so **`T(N) = Θ(N)`**.
* A loose upper bound like `O(N^2)` is technically true for a linear algorithm, but **`O(N)`** is the most informative and expected answer.

![Asymptotic bounds Big-O, Big-Omega, Big-Theta and 2.5D recursive call stack](./assets/01_space_and_bounds.svg)

> [!IMPORTANT]
> **Bounds ≠ Input Cases:** Around `17:54` in the lecture, Striver informally associates `O` with worst case, `Ω` with best case, and `Θ` with average case as an interview shorthand. Strictly speaking (as confirmed by the article), **bounds** (`O`, `Ω`, `Θ`) limit growth mathematically, while **cases** (Best, Average, Worst) specify which inputs of size `N` you analyze.

*(Note on interviews: Big-O is overwhelmingly what coding interviews and DSA rounds ask for. Formal limit derivations for `Ω` and `Θ` are typically only needed for university exams.)*

---

### 2.5 Best, Average, and Worst Cases

Do **not** confuse **input cases** (best/average/worst) with **asymptotic bounds** (`Ω`, `Θ`, `O`). They describe different axes:
* **Bounds (`O`, `Ω`, `Θ`)** describe mathematical upper, lower, or tight limits on a function.
* **Cases (Best, Average, Worst)** describe which **specific inputs** of size `N` we are analyzing.

#### Example A: Grading `if-else` Snippet (From Video)

```cpp
if (marks < 25)      cout << "Grade D";
else if (marks < 45) cout << "Grade C";
else if (marks < 65) cout << "Grade B";
else                 cout << "Grade A";
```

* **Best Case (`marks = 10`):** First condition matches immediately → `1 check + 1 print` ≈ **`O(2)`** operations.
* **Worst Case (`marks = 70`):** Fails all 3 checks, enters `else` → `3 checks + 1 print` ≈ **`O(4)`** operations.
* **Average Case:** Depends on the **probability distribution of inputs** (in the video around `13:19`, Striver casually says `(best + worst) / 2`, which only holds for symmetric uniform cases — not in general).
* Always report the **worst case** (`O(4)`, i.e., `O(1)` constant) unless specifically asked for best/average.

#### Example B: Linear Search on `marks = [85, 72, 91, 80]` (From Article)

* **Best Case:** Target is at index `0` (`85`). Only `1` comparison → **Best-case time: `Θ(1)`**.
* **Worst Case:** Target is at index `N - 1` (`80`) or absent (`99`). Must scan all `N` elements → **Worst-case time: `Θ(N)`**.
* **Average Case:** Assuming target is present and every index is equally likely, average comparisons = `(1 + 2 + ... + N) / N = (N + 1) / 2` → **Average-case time: `Θ(N)`**.

---

### 2.6 Common Time Complexity Classes & Growth Graphs

| Complexity | Name | Typical Algorithmic Pattern | Effect of Doubling `N` (`8 → 16`) |
| --- | --- | --- | --- |
| `O(1)` | Constant | Array access by index, fixed-size loop | `1 → 1` (no change) |
| `O(log N)` | Logarithmic | Binary search, repeated halving or doubling | `3 → 4` (`+1` step) |
| `O(N)` | Linear | Single pass through an array/list | `8 → 16` (`2×` work) |
| `O(N log N)` | Linearithmic | Merge sort, `sort()`, linear work per log level | `24 → 64` (slightly more than `2×`) |
| `O(N^2)` | Quadratic | Nested loops over all pairs of elements | `64 → 256` (`4×` work) |
| `O(N^3)` | Cubic | Three nested loops (triplets) | `512 → 4096` (`8×` work) |
| `O(2^N)` | Exponential | Include/exclude subsets of `N` items | `256 → 65536` (squares!) |
| `O(N!)` | Factorial | All permutations/orderings of `N` distinct items | Explodes (`4! = 24`, `8! = 40,320`, `16! ≈ 2.1 × 10^13`) |

![Time complexity growth curves and 1-second online judge constraint table](./assets/01_complexity_growth_curves.svg)

#### What Does `O(log N)` Mean?
For powers of 2, `log2 N` is simply the number of times you can halve `N` to reach `1`:
```text
16 -> 8 -> 4 -> 2 -> 1   (4 halvings => log2(16) = 4)
```
Because fixed logarithm bases differ only by a constant factor (`log_a N = log_b N / log_b a`), base is omitted in Big-O: **`O(log N)`**.

#### Where Does `O(N log N)` Come From?
Algorithms like **Merge Sort** repeatedly halve the array (~`log2 N` levels), and do `O(N)` merging work at each level:
```text
Total work = (number of levels) × (work per level) = O(log N) × O(N) = O(N log N)
```

---

### 2.7 Sequential Sections & Multiple Inputs

| Work Performed | Combined Cost | Simplified Bound |
| --- | --- | --- |
| Two full scans of the same array | `N + N = 2N` | `O(N)` |
| One scan followed by pairwise loop | `N + N^2` | `O(N^2)` |
| One scan of array `A` (size `N`) + array `B` (size `M`) | `N + M` | `O(N + M)` |
| Pairing every item in `A` with every item in `B` | `N × M` | `O(N × M)` |
| Outer loop `N` times, inner loop fixed `5` times | `5N` | `O(N)` |

---

### 2.8 Space Complexity & Auxiliary Space

**Space Complexity** tracks **peak memory usage** — the maximum memory held alive **simultaneously** at any point during execution (memory allocated and freed in sequence does not always stack up).

```text
Space Complexity = Auxiliary Space + Input Space
```

| Category | Meaning |
| --- | --- |
| **Input Space** | Memory used to store the supplied input data (e.g., an array of `N` ints is `Θ(N)`). |
| **Auxiliary Space** | Extra memory used to **solve** the problem beyond the input. |
| **Temporary Working Space** | Loop variables, buffers, active recursion stack frames. |
| **Output Space** | Memory occupied by a newly created return value (clarify whether it is included in auxiliary space). |

#### Example: Adding Two Numbers (`a`, `b`, `c = a + b`)
```text
Input variables:  a, b        --> Input Space     = O(2)
Extra variable:   c = a + b   --> Auxiliary Space = O(1)
Total Space:      a, b, c     --> O(3) = O(1) constant space
```

> [!IMPORTANT]
> **Crucial Interview & Software Engineering Rule:**  
> You might be tempted to write `b = a + b;` to save one variable `c`. **Never mutate the given input data unless the interviewer explicitly asks you to modify it in place!** In real software engineering, other modules may depend on the original input remaining untouched. Using an extra `O(N)` array vs. mutating input (`O(2N)` vs `O(N)`) is almost always preferred unless in-place modification is requested.

#### Common Space Complexity Patterns

| Storage Pattern | Space Complexity |
| --- | --- |
| Fixed number of ordinary variables | `O(1)` |
| New 1D vector of size `N` (`vector<int> a(N);` — avoid non-standard VLA `int a[N];`) | `O(N)` |
| 2D matrix of `N` rows and `M` columns | `O(N × M)` |
| Square 2D matrix of `N × N` | `O(N^2)` |
| Recursion call stack of max depth `D` (`O(1)` per frame) | `O(D)` |

---

### 2.9 Time and Space Complexity of Recursion

Every unfinished recursive call allocates a **stack frame** (local variables + return address). For `marks = [85, 72, 91, 80]`:

```mermaid
flowchart TD
    F0["countMarks(marks, 0)  [waiting: 1 + ...]"] --> F1["countMarks(marks, 1)  [waiting: 1 + ...]"]
    F1 --> F2["countMarks(marks, 2)  [waiting: 1 + ...]"]
    F2 --> F3["countMarks(marks, 3)  [waiting: 1 + ...]"]
    F3 --> F4["countMarks(marks, 4)  [base case → 0]"]
    F4 -. "returns 0" .-> F3
    F3 -. "returns 1" .-> F2
    F2 -. "returns 2" .-> F1
    F1 -. "returns 3" .-> F0
```

* **Recurrence:** `T(N) = T(N - 1) + O(1)` → `N + 1` calls × `O(1)` work = **`Θ(N)` time**.
* **Space:** Depends on **maximum active stack depth × memory per frame** (not total calls made over the entire execution). Here, depth is `N + 1` → **`Θ(N)` auxiliary space**. All frames share a reference to the original vector rather than copying it. *(Deep recursion can overflow the call stack — in production, prefer `.size()` or an iterative loop.)*

---

### 2.10 Hidden Library Costs, Amortized Complexity & Tradeoffs

Complexity depends on **what happens internally**, not how few lines of code you write:

| Operation / Library Feature | Complexity & Gotcha |
| --- | --- |
| Index access `arr[i]` | `O(1)` in random-access arrays |
| Searching an unsorted vector | `O(N)` worst case |
| Copying `N` elements / slicing length `k` | `O(N)` / `O(k)` when creating a copy |
| Calling a linear function inside an `N`-loop | Hidden **`O(N^2)`**! |
| C++ `std::set` lookup / insert | `O(log N)` guaranteed (balanced BST) |
| C++ `std::unordered_set` lookup / insert | `O(1)` average, **`O(N)` worst case** (hash collisions) |
| C++ `std::sort` | `O(N log N)` comparisons guaranteed |
| C++ `std::vector::push_back` | **`O(1)` amortized** (occasional `O(N)` reallocation, linear total over `N` appends) |

**Amortized Analysis** evaluates total cost across a **sequence of operations** (no probability assumptions needed). When `std::vector` doubles its capacity (`1 → 2 → 4 → 8 → ...`), total element copies across `N` appends are `< 2N` (linear), so `N` consecutive `push_back` calls take `O(N)` total time — **`O(1)` amortized** per append.

#### Time–Space Tradeoff Example (Checking Duplicates)

| Approach | Idea | Time Complexity | Auxiliary Space |
| --- | --- | --- | --- |
| Compare pairs | Nested loop comparing every pair | `O(N^2)` worst case | `O(1)` |
| Hash-based tracking | Store seen values in `unordered_set` | `O(N)` expected | `O(N)` |

Faster algorithms frequently trade extra memory (`O(N)`) to eliminate redundant recomputation. Also remember **preparation costs**: binary search takes `O(log N)`, but sorting an unsorted array first costs `O(N log N)`.

---

### 2.11 Competitive Programming & Online Judge Rule (`10^8` Operations)

On platforms like LeetCode, GeeksforGeeks, and CodeStudio, your code runs on the **judge's server**, not your laptop.

Most online judge servers execute roughly **`10^8` (100 million) basic operations per second**:

> [!WARNING]
> **Linear Scaling with Seconds (Common Trap):**
> ```text
>   1 second  ≈   1 × 10^8 operations
>   2 seconds ≈   2 × 10^8 operations   (NOT (10^8)^2 = 10^16!)
>   5 seconds ≈   5 × 10^8 operations   (NOT (10^8)^5 = 10^40!)
> ```

> [!TIP]
> **Constraints → Target Complexity Cheat Sheet (`1s` Time Limit):**
> | Max `N` | Acceptable Worst-Case | Typical Technique |
> | --- | --- | --- |
> | `N <= 10` | `O(N!)` | Permutations / backtracking |
> | `N <= 20–25` | `O(2^N)` | Subsets / bitmask DP |
> | `N <= 400` | `O(N^3)` | Floyd-Warshall / 3 nested loops |
> | `N <= 5,000` | `O(N^2)` | Nested loops / 2D DP |
> | `N <= 10^6` | `O(N log N)` | Sorting / heaps / divide & conquer |
> | `N <= 10^8` | `O(N)` | Single pass / two pointers / hashing |
> | `N <= 10^18` | `O(log N)` or `O(1)` | Binary search / math formula |

When a problem states **`Time Limit = 1s`**, your worst-case complexity (after plugging in the maximum constraint for `N`) should stay roughly within **`O(10^8)`** operations to avoid Time Limit Exceeded (TLE).

---

## 3. Practical Examples (C++)

### 3.1 Constant Work — `O(1)` Time, `O(1)` Auxiliary Space

```cpp
#include <bits/stdc++.h>
using namespace std;

// Return the first mark from a non-empty vector.
int firstMark(const vector<int>& marks) {
    return marks[0];
}

// Run a fixed loop independent of input size.
int fixedSteps() {
    int count = 0;
    for (int step = 0; step < 5; step++) {
        count++;
    }
    return count;
}

int main() {
    vector<int> marks = {85, 72, 91, 80};
    cout << firstMark(marks) << '\n'; // 85
    cout << fixedSteps() << '\n';     // 5
    return 0;
}
```

### 3.2 Linear Traversal & Linear Search — `O(N)` Time, `O(1)` Auxiliary Space

```cpp
#include <bits/stdc++.h>
using namespace std;

// Linear search: Best Θ(1), Worst Θ(N), Average Θ(N)
int findMark(const vector<int>& marks, int target) {
    int N = marks.size();
    for (int index = 0; index < N; index++) {
        if (marks[index] == target) {
            return index;
        }
    }
    return -1;
}

// Always checks all elements: Θ(N) time, Θ(1) auxiliary space
int highestMark(const vector<int>& marks) {
    int highest = marks[0];
    for (int mark : marks) {
        if (mark > highest) {
            highest = mark;
        }
    }
    return highest;
}

int main() {
    vector<int> marks = {85, 72, 91, 80};
    cout << findMark(marks, 91) << '\n'; // 2
    cout << findMark(marks, 99) << '\n'; // -1
    cout << highestMark(marks) << '\n';  // 91
    return 0;
}
```

### 3.3 Nested Loops: Independent vs. Dependent Bounds — `O(N^2)` Time, `O(1)` Auxiliary Space

```cpp
#include <bits/stdc++.h>
using namespace std;

// Independent: N * N = N^2 iterations -> O(N^2)
long long countPairs(int N) {
    long long pairs = 0;
    for (int first = 0; first < N; first++) {
        for (int second = 0; second < N; second++) {
            pairs++;
        }
    }
    return pairs;
}

// Dependent (strictly after): N(N - 1)/2 = N^2/2 - N/2 -> O(N^2)
long long countDistinctPairs(int N) {
    long long pairs = 0;
    for (int first = 0; first < N; first++) {
        for (int second = first + 1; second < N; second++) {
            pairs++;
        }
    }
    return pairs;
}

// Dependent (j <= i pattern from lecture): 1 + 2 + ... + N = N(N + 1)/2 -> O(N^2)
long long countTriangular(int N) {
    long long count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= i; j++) {
            count++;
        }
    }
    return count;
}

int main() {
    cout << countPairs(4) << '\n';         // 16
    cout << countDistinctPairs(4) << '\n'; // 6
    cout << countTriangular(4) << '\n';    // 10
    return 0;
}
```

### 3.4 Repeated Doubling — `O(log N)` Time, `O(1)` Auxiliary Space

```cpp
#include <bits/stdc++.h>
using namespace std;

// Value progresses: 1 -> 2 -> 4 -> 8 (stops when 2^k >= N)
int doublingSteps(int N) {
    long long value = 1;
    int steps = 0;
    while (value < N) {
        value *= 2;
        steps++;
    }
    return steps;
}

int main() {
    cout << doublingSteps(8) << '\n'; // 3
    return 0;
}
```

### 3.5 Linear Auxiliary Space & Recursive Cost

```cpp
#include <bits/stdc++.h>
using namespace std;

// Output space Θ(N), working space excluding output Θ(1), total auxiliary Θ(N)
vector<int> doubleMarks(const vector<int>& marks) {
    vector<int> result;
    for (int mark : marks) {
        result.push_back(mark * 2); // amortized O(1) append
    }
    return result;
}

// Recursive count: Time Θ(N), Call-stack Auxiliary Space Θ(N)
int countMarks(const vector<int>& marks, int index) {
    int N = marks.size();
    if (index == N) return 0;
    return 1 + countMarks(marks, index + 1);
}

int main() {
    vector<int> marks = {85, 72, 91, 80};
    vector<int> doubled = doubleMarks(marks);
    for (int mark : doubled) cout << mark << ' '; // 170 144 182 160
    cout << '\n' << countMarks(marks, 0) << '\n'; // 4
    return 0;
}
```

### 3.6 Summary Complexity Table

| Algorithm / Pattern | Best Case | Average Case | Worst Case | Auxiliary Space |
| --- | --- | --- | --- | --- |
| Array index read / fixed loop | `Θ(1)` | `Θ(1)` | `Θ(1)` | `O(1)` |
| Repeated doubling / binary search | `Θ(1)` | `Θ(log N)` | `Θ(log N)` | `O(1)` |
| Linear search (`findMark`) | `Θ(1)` | `Θ(N)` | `Θ(N)` | `O(1)` |
| Find maximum (`highestMark`) | `Θ(N)` | `Θ(N)` | `Θ(N)` | `O(1)` |
| Double array (`doubleMarks`) | `Θ(N)` | `Θ(N)` | `Θ(N)` | `O(N)` (incl. output) |
| Recursive count (`countMarks`) | `Θ(N)` | `Θ(N)` | `Θ(N)` | `O(N)` (call stack) |
| Nested loops (`N × N` or `N(N+1)/2`) | `Θ(N^2)` | `Θ(N^2)` | `Θ(N^2)` | `O(1)` |

---

## 4. Common Pitfalls & Misconceptions

1. **Equating Time Complexity with seconds:** Saying "my code takes 2 seconds" is invalid because hardware and OS loads vary. Always express complexity in Big-O relative to `N`.
2. **Confusing `O`/`Ω`/`Θ` with Worst/Best/Average cases:** `O` does not inherently mean worst case, `Ω` does not mean best case, and `Θ` does not mean average case. Bounds and input cases are orthogonal concepts.
3. **Thinking nested loops are always `O(N^2)`:** An outer loop of `N` with an inner loop fixed at `5` iterations runs `5N` times → **`O(N)`**, not `O(N^2)`.
4. **Assuming `O(1)` means literally 1 operation:** Running a fixed `5` or `1000` operations is still `O(1)` because it does not grow with `N`.
5. **Mutating input to save a variable:** Writing `b = a + b` instead of creating `c = a + b` corrupts caller data and is flagged as a bad software engineering practice in interviews.
6. **Merging distinct variables:** Simplifying `O(N + M)` to `O(N)` is wrong unless you know `M` is bounded by `N`.
7. **Forgetting hidden costs in library calls:** Using linear search/copy inside a loop silently turns `O(N)` code into `O(N^2)`. Similarly, `unordered_set` has `O(N)` worst-case lookup.
8. **Multiplying exponents for Online Judge time limits:** `2 seconds` on a `10^8 ops/sec` server allows **`2 × 10^8`** operations, **not** `(10^8)^2 = 10^16`.
9. **Passing vectors by value:** Passing `vector<int> marks` instead of `const vector<int>& marks` creates an `O(N)` copy on every function call (catastrophic in recursion!).

---

## 5. Quick Revision Summary

* **Time Complexity** is the **rate of growth** of operations with respect to input size `N`, not wall-clock seconds.
* **Three Big-O Rules:** (1) analyze the **worst case**, (2) **drop constants**, (3) **drop lower-order terms**.
* **Asymptotic Bounds vs. Cases:** `O` = upper bound, `Ω` = lower bound, `Θ` = tight bound; best/average/worst depend on the input.
* **Space Complexity** = **Auxiliary Space + Input Space** (measured at **peak** concurrent usage; never mutate inputs unless instructed).
* **Competitive Programming Rule:** Standard online judges execute roughly **`10^8` operations per second** (`k` seconds ≈ `k × 10^8`).

### Self-Test Q&As

**Q1:** What is the Big-O time complexity of:
```cpp
for (int i = 0; i < N; i++) {
    for (int j = 0; j < 10; j++) {
        // O(1) work
    }
}
```
<details><summary>Answer</summary>
The outer loop runs `N` times and the inner loop always runs a constant `10` times. Total operations = `10N`. Dropping the constant multiplier gives **`O(N)`**, not `O(N^2)`.
</details>

**Q2:** Simplify `T(N) = 7N^3 + 120N^2 + 50N + 999` and explain why.
<details><summary>Answer</summary>
**`O(N^3)`**. As `N` grows large, the lower-order terms (`120N^2`, `50N`, `999`) become negligible compared to `N^3`, and the constant multiplier `7` is dropped.
</details>

**Q3:** A recursive function calls itself once per index from `0` to `N`, taking a `const vector<int>&` parameter. What are its Time and Auxiliary Space complexities?
<details><summary>Answer</summary>
**Time:** `Θ(N)` (`N + 1` calls doing `O(1)` work each). **Auxiliary Space:** `Θ(N)` due to `N + 1` active call-stack frames waiting to return. Because the vector is passed by `const` reference, no copies of the input are made.
</details>

**Q4:** An online judge gives a time limit of `2 seconds`. Roughly how many operations can your algorithm perform before risking TLE?
<details><summary>Answer</summary>
Roughly **`2 × 10^8` operations** (since `1 second ≈ 10^8` operations). Do **not** square it to `10^16`.
</details>