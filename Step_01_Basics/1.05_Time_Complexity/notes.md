# Step 1.5 — Time Complexity (Module Hub)

> **Step:** Step 1: Learn the Basics | **Module:** 1.05 Time Complexity | **Type:** Concept Overview & Navigation Hub  
> **Key Topics:** `time-complexity`, `space-complexity`, `big-o-notation`, `asymptotic-analysis`, `auxiliary-space`, `amortized-complexity`, `recursion-stack`  
> **Tracker:** [problems.md](./problems.md) | **Previous Module:** [1.04 Patterns](../1.04_Patterns/problems.md) | **Next Module:** [1.06 Standard Libraries & Collections](../1.06_Standard_Libraries_Collections/problems.md)

> [!NOTE]
> This file is the **quick-navigation hub** for Step 1.5. For full derivations, C++ examples, edge-case notes, and dry runs, jump directly into [01_time_and_space_complexity.md](./01_time_and_space_complexity.md) using the section links below.

---

## 1. Core Intuition & Module Map

Complexity analysis replaces unreliable stopwatch timings with hardware-independent **growth rates** relative to input size `N`. Before writing code in an interview or contest, you should be able to glance at a loop, recursive call, or constraint (`N <= 10^5`, `1s` limit) and estimate both **operations** and **peak memory**.

### Analysis Workflow
```mermaid
flowchart TD
    IN["1. Identify Input Size (N, M)"] --> OPS["2. Count Basic Ops & Loop / Recursion Structure"]
    OPS --> RULES["3. Apply 3 Big-O Rules: Worst Case, Drop Constants, Drop Lower Terms"]
    RULES --> TIME["Time Bound: O(g(N)) / Ω / Θ"]
    IN --> MEM["Track Peak Live Memory: Input + Working + Stack + Output"]
    MEM --> SPACE["Space Bound: Auxiliary vs Total Space"]
    TIME --> JUDGE["4. Check Judge Limit: 1s ≈ 10^8 ops (2s ≈ 2 × 10^8)"]
    SPACE --> JUDGE
```

### Directory Navigation Map

| Artifact | Focus | Best When You Need... | Link |
| :--- | :--- | :--- | :--- |
| **Deep-Dive Guide** | Full theory, C++ code snippets, video/blog cross-check | Step-by-step derivations, examples, and pitfalls | [01_time_and_space_complexity.md](./01_time_and_space_complexity.md) |
| **Growth Curves Visual** | `O(1)` through `O(N!)` + `1s` max-safe-`N` table | Fast constraint-to-complexity intuition | [01_complexity_growth_curves.svg](./assets/01_complexity_growth_curves.svg) |
| **Bounds & Stack Visual** | `O / Ω / Θ` sandwich + 2.5D recursion call stack | Visualizing bounds vs active memory frames | [01_space_and_bounds.svg](./assets/01_space_and_bounds.svg) |
| **Module Tracker** | Topic checklist (`1 / 1 ✅`) | Tracking Step 1.5 progress | [problems.md](./problems.md) |

---

## 2. Topic Breakdown & Navigation

### 2.1 Why Stopwatch Time Fails & Input Size (`N`, `M`)
- Wall-clock seconds change across machines, languages, and OS loads — complexity measures **operation growth**, never seconds.
- Keep **independent** input sizes separate (`O(N + M)` or `O(N × M)`), and never confuse element *values* with input *size*.
- **Details:** [Core Intuition](./01_time_and_space_complexity.md#1-core-intuition--why-it-matters) | [Input Size (`§2.1`)](./01_time_and_space_complexity.md#21-understanding-input-size-n) | [Sequential & Multi-Input (`§2.7`)](./01_time_and_space_complexity.md#27-sequential-sections--multiple-inputs)

### 2.2 Counting Operations & The 3 Golden Rules
- Under the **unit-cost model**, fixed-size reads, comparisons, and arithmetic count as `O(1)`.
- **Three rules:** (1) analyze **worst case**, (2) **drop constants**, (3) **drop lower-order terms** (e.g., `4N^3 + 3N^2 + 8` → `O(N^3)`).
- **Details:** [Unit-Cost Counting (`§2.2`)](./01_time_and_space_complexity.md#22-counting-basic-operations-unit-cost-model) | [3 Golden Rules (`§2.3`)](./01_time_and_space_complexity.md#23-the-three-golden-rules-for-computing-big-o)

### 2.3 Asymptotic Bounds (`O`, `Ω`, `Θ`) vs Input Cases
- **Bounds** (`O` upper, `Ω` lower, `Θ` tight) describe mathematical limits; **cases** (best, average, worst) specify which inputs of size `N` are analyzed. They are **orthogonal** concepts.
- Average case depends on the **input probability distribution**, not simply `(best + worst) / 2`.
- **Details:** [Asymptotic Notations (`§2.4`)](./01_time_and_space_complexity.md#24-asymptotic-notations-big-o-big-omega-big-theta) | [Best / Avg / Worst Cases (`§2.5`)](./01_time_and_space_complexity.md#25-best-average-and-worst-cases) | [Visual: Bounds & Stack](./assets/01_space_and_bounds.svg)

### 2.4 Growth Classes, Code Patterns & Online Judge Limits
- Recognizes core curves from `O(1)` and `O(log N)` (repeated halving/doubling) through `O(N log N)`, `O(N^2)`, `O(2^N)`, and `O(N!)`.
- Standard online judges run roughly **`10^8` ops/sec** — scaling linearly with seconds (`2s ≈ 2 × 10^8`, never `10^16`).
- **Details:** [Growth Classes (`§2.6`)](./01_time_and_space_complexity.md#26-common-time-complexity-classes--growth-graphs) | [`10^8` Judge Rule & Cheat Sheet (`§2.11`)](./01_time_and_space_complexity.md#211-competitive-programming--online-judge-rule-108-operations) | [C++ Code Examples (`§3`)](./01_time_and_space_complexity.md#3-practical-examples-c) | [Visual: Growth Curves](./assets/01_complexity_growth_curves.svg)

### 2.5 Space Complexity, Auxiliary Space & Recursion Stack
- **Space Complexity = Input Space + Auxiliary Space**, measured at **peak concurrent memory** (clarify whether newly created output is included).
- Never mutate input data just to save variables unless in-place modification is requested.
- Recursive stack space = **max active call depth × frame size** (pass vectors by `const &`, never by value!).
- **Details:** [Space & Auxiliary Space (`§2.8`)](./01_time_and_space_complexity.md#28-space-complexity--auxiliary-space) | [Recursion Time & Space (`§2.9`)](./01_time_and_space_complexity.md#29-time-and-space-complexity-of-recursion) | [Summary Table (`§3.6`)](./01_time_and_space_complexity.md#36-summary-complexity-table)

### 2.6 Hidden Library Costs, Amortized Analysis & Tradeoffs
- One-line library calls can hide `O(N)` copies/searches; `std::set` is `O(log N)` guaranteed while `std::unordered_set` is `O(1)` average / `O(N)` worst case.
- `std::vector::push_back` is **`O(1)` amortized** across a sequence of appends (geometric doubling keeps total copies `< 2N`).
- **Details:** [Library Costs & Amortized (`§2.10`)](./01_time_and_space_complexity.md#210-hidden-library-costs-amortized-complexity--tradeoffs)

---

## 3. At-a-Glance Cheat Sheet

| Complexity | Common Pattern | `1s` Max Safe `N` | Typical Aux Space |
| :--- | :--- | :---: | :---: |
| `O(1)` | Index access, fixed loop | `10^18` | `O(1)` |
| `O(log N)` | Binary search, halving/doubling | `10^18` | `O(1)` |
| `O(N)` | Single pass, two pointers, `push_back` sequence | `10^8` | `O(1)` – `O(N)` |
| `O(N log N)` | `std::sort`, merge sort, heap ops | `10^6` | `O(log N)` – `O(N)` |
| `O(N^2)` | Nested loops (`N×N` or `N(N+1)/2`) | `5,000` | `O(1)` |
| `O(N^3)` | Triplet loops, Floyd-Warshall | `400` | `O(1)` – `O(N^2)` |
| `O(2^N)` | Subsets, bitmask DP | `20–25` | `O(N)` stack |
| `O(N!)` | Permutations / backtracking | `10` | `O(N)` stack |

---

## 4. Common Mistakes & Gotchas

- Treating Big-O as stopwatch seconds, or equating `O / Ω / Θ` strictly with worst / best / average cases.
- Assuming *every* nested loop is `O(N^2)` (an `N × 10` loop is `O(N)`).
- Merging distinct variables (`O(N + M)` ≠ `O(N)` unless bounded).
- Passing `vector<int>` by value instead of `const vector<int>&` (adds `O(N)` copy per call/frame).
- Squaring the judge limit for `2s` (`2 × 10^8`, **not** `10^16`).
- Full checklist: [Common Pitfalls & Misconceptions (`§4`)](./01_time_and_space_complexity.md#4-common-pitfalls--misconceptions)

---

## 5. Quick Revision Summary

> [!TIP]
> **Module Takeaway:** Always separate **growth rate** from **hardware speed**, **bounds** from **input cases**, **auxiliary** from **input space**, and **concurrent stack depth** from **total recursive calls**.

- Check `N` constraints first to rule out TLE approaches before coding.
- Remember non-obvious costs: sorting before binary search, hash collisions in `unordered_set`, and linear calls inside loops.
- Jump to [Quick Revision Summary & Self-Test Q&As (`§5`)](./01_time_and_space_complexity.md#5-quick-revision-summary) for the full review drill.

### Quick Check

1. **A function runs a loop `N` times and calls `find()` on an unsorted `vector` of size `N` inside. What is its Big-O time?**
   <details><summary>Answer</summary><code>O(N^2)</code> — the inner linear scan hides an extra factor of <code>N</code>.</details>

2. **Why does `std::vector::push_back` count as `O(1)` amortized even though resizing costs `O(N)`?**
   <details><summary>Answer</summary>Capacity doubles geometrically (<code>1 → 2 → 4 → 8 → ...</code>), so total copies across <code>N</code> appends stay below <code>2N</code> — linear overall, or <code>O(1)</code> per append on average over the sequence.</details>

---

## References

- 📺 [Striver's Time & Space Complexity Lecture](https://youtu.be/FPu9Uld7W-E)
- 📄 [takeUforward Article — Time & Space Complexity Explained](https://takeuforward.org/blogs/data-structure-and-algorithm/dsa-learning-resources/time-and-space-complexity-explained-with-examples?source=strivers-a2z-dsa-sheet)
- 🌐 [takeUforward A2Z Sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/)
