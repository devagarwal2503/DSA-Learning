# 📖 Notes: Step 1.3 — Logic Building (Patterns)
# Step 1.3 — Logic Building (Patterns) (Module Hub)

> Concepts, loop-nesting rules, and **"Aha! Moments"** for solving pattern problems.
> Updated progressively as I work through problems.
> **Step:** Step 1: Learn the Basics | **Module:** 1.03 Logic Building (Patterns) | **Type:** Concept Overview & Navigation Hub (22 Patterns)  
> **Key Topics:** `nested-loops`, `4-universal-rules`, `symmetry`, `ascii-arithmetic`, `boundary-distance`, `dry-run`  
> **Tracker:** [problems.md](./problems.md) | **Previous Module:** [1.02 Language Basics](../1.02_Language_Basics/notes.md) | **Next Practice:** [1.04 Patterns](../1.04_Patterns/problems.md)

> [!NOTE]
> Both detailed notes in this directory walk through Striver's 22-pattern lecture from two angles: [01_patterns_and_nested_loops.md](./01_patterns_and_nested_loops.md) pairs with the **Easy & Medium** guide, while [02_must_do_pattern_problems.md](./02_must_do_pattern_problems.md) emphasizes the **Hard symmetric & fixed-width** strategies. Use this hub to grasp the big picture and jump straight to any pattern.

---

## 🔑 Key Concepts
## 1. Core Intuition & Module Map

- **Outer loop** → counts the number of rows (`i = 0` to `n - 1`).
- **Inner loop** → focuses on columns (`j`) and connects them somehow to the row `i`.
- **Print** inside the inner loop; print newline after the inner loop completes.
- **Observe symmetry** (optional) for diamond, crown, and void patterns.
Pattern problems make a program's loop decisions immediately visible on screen. Before tackling Arrays, Binary Search, DP tables, or Graphs, you need complete fluency in two core questions: **how many times does an action repeat** (outer/inner bounds) and **what happens in each position** (character, space, or state update).

### Pattern Taxonomy & Solving Pipeline
```mermaid
flowchart TD
    IN["Inspect One Row + Compare Neighbors"] --> R12["Outer Loop (i) = Rows | Inner Loop(s) (j) = Cols as f(i, N)"]
    R12 --> CAT1["Grids & Triangles (P1-P6, P11, P13-P16, P18)"]
    R12 --> CAT2["Multi-Segment Rows [spaces | symbols | spaces] (P7-P8, P12, P17)"]
    R12 --> CAT3{"Symmetry Pivot?"}
    CAT3 -- "Repeated Middle Row" --> TWO["Two N-Row Loops (P9, P19)"]
    CAT3 -- "Single Middle Peak" --> ONE["One (2*N - 1) Loop + Branch at N (P10, P20)"]
    R12 --> CAT4["2D Grid Math: Borders (P21) or n - minDist (P22)"]
```

### Directory Navigation Map

| Artifact | Focus | Best When You Need... | Link |
| :--- | :--- | :--- | :--- |
| **Easy/Med Pattern Guide** | Foundations + Patterns 1–22 (step-by-step derivations) | Full C++ functions, dry runs, and visual nested-loop/ring diagrams | [01_patterns_and_nested_loops.md](./01_patterns_and_nested_loops.md) |
| **Hard Pattern Guide** | Patterns 1–22 + fixed-width neighboring-row analysis | Repeated seam vs single peak contrast and `n - minDist` transforms | [02_must_do_pattern_problems.md](./02_must_do_pattern_problems.md) |
| **Module Tracker** | Topic checklist (`0 / 2`) | Tracking Striver A2Z Step 1.3 reading progress | [problems.md](./problems.md) |
| **Practice Problems** | 22 hands-on pattern coding problems | Writing and checking solutions in `1.04_Patterns` | [1.04 Patterns](../1.04_Patterns/problems.md) |

---

## ⚠️ Common Mistakes & Gotchas
## 2. Deep-Dive Breakdown (Folder Topics)

*(fill as you encounter them)*
### 2.1 Foundations, Online Compilers & The 4 Universal Rules
- **Why Patterns Matter:** Top product companies rarely ask pattern printing directly, but almost every DSA algorithm relies on nested loops and off-by-one boundary control.
- **The 4 Universal Rules:** (1) Count total lines for the **outer loop**; (2) Connect **columns** in each inner loop to row `i` and `N`; (3) Print characters inside the inner loop and emit `endl` after finishing the row; (4) Observe **symmetry** when growth flips mid-shape.
- **Online Judge Context:** Judges wrap your function in a `t`-test-case driver loop and compare `stdout` character-for-character (including spaces like `"* "` vs `"*"`).
- **Navigate to Details:**
  - [Why Patterns & Rules 1–4 (`01`)](./01_patterns_and_nested_loops.md#2-the-4-universal-rules-for-printing-any-pattern) | [Online Compiler Driver (`01`)](./01_patterns_and_nested_loops.md#3-online-compilers-test-cases-and-output-formatting) | [4-Step Framework (`02`)](./02_must_do_pattern_problems.md#2-the-4-step-universal-framework-for-any-pattern) | [Visual: Nested Loop Sweep](./assets/01_nested_loops_and_symmetry.svg)

### 2.2 Basic Grids & Right-Angled Triangles (Patterns 1–6)
- **Core Idea:** Vary only the inner loop upper bound and the printed token (`*`, column index `j`, or row index `i`):
  - Fixed square (`N x N`): `P1` (`0..n-1` x `0..n-1`).
  - Growing triangles: `P2` (`*`, `i + 1` cols), `P3` (`1..i`), `P4` (`i` repeated `i` times).
  - Shrinking triangles (1-indexed): `P5` (`*`) and `P6` (`1..n - i + 1`) shrink column count via `n - i + 1`.
- **Navigate to Details:**
  - [Pattern 1 (`01`)](./01_patterns_and_nested_loops.md#4-pattern-1-rectangular-star-pattern-n-x-n) | [Pattern 2](./01_patterns_and_nested_loops.md#5-pattern-2-right-angled-triangle-star-pattern) | [Pattern 3](./01_patterns_and_nested_loops.md#6-pattern-3-right-angled-number-pyramid) | [Pattern 4](./01_patterns_and_nested_loops.md#7-pattern-4-right-angled-number-pyramid-ii) | [Pattern 5](./01_patterns_and_nested_loops.md#8-pattern-5-inverted-right-pyramid-stars) | [Pattern 6](./01_patterns_and_nested_loops.md#9-pattern-6-inverted-numbered-right-pyramid)

### 2.3 Centered Pyramids & Diamond Symmetry (Patterns 7–10)
- **Multi-Segment Rows:** Centered shapes break each row into `[leading spaces | stars | trailing spaces]`:
  - `P7` (upright pyramid): `n - i - 1` spaces and `2 * i + 1` stars.
  - `P8` (inverted pyramid): `i` spaces and `2 * n - (2 * i + 1)` stars.
- **Two Symmetry Modes:** Stack `P7` + `P8` directly for a `2 * N` Diamond (`P9`) because the widest row repeats twice; use a single `2 * N - 1` loop with `if (i > n) stars = 2 * n - i;` for the Half-Diamond (`P10`) whose peak occurs once.
- **Navigate to Details:**
  - [Pattern 7 (`01`)](./01_patterns_and_nested_loops.md#10-pattern-7-star-pyramid-centered-equilateral-triangle) | [Pattern 8](./01_patterns_and_nested_loops.md#11-pattern-8-inverted-star-pyramid) | [Pattern 9](./01_patterns_and_nested_loops.md#12-pattern-9-diamond-star-pattern) | [Pattern 10 (`01`)](./01_patterns_and_nested_loops.md#13-pattern-10-half-diamond-star-pattern)

### 2.4 Parity, Crowns, Counters & Alphabets (Patterns 11–18)
- **State & Parity Patterns:** `P11` sets row parity (`i % 2 == 0` -> `1`) and flips via `start = 1 - start`; `P12` frames `[1..i | space | i..1]` starting at `space = 2 * (n - 1)` (`-= 2`); `P13` keeps one persistent counter `num = 1` outside the outer loop.
- **ASCII Character Patterns (`1 <= n <= 26`):** Loop directly on `char ch` using ASCII offsets (`P14`: `'A'..'A' + i`, `P15`: `'A'..'A' + n - i - 1`, `P16`: row-constant `'A' + i`), toggle direction at `breakpoint = (2 * i + 1) / 2` in Alpha-Hill (`P17`), or anchor the end at `char endChar = 'A' + n - 1` (`P18`).
- **Navigate to Details:**
  - [P11 Binary Triangle (`01`)](./01_patterns_and_nested_loops.md#14-pattern-11-binary-number-triangle-pattern) | [P12 Number Crown (`01`)](./01_patterns_and_nested_loops.md#15-pattern-12-number-crown) | [P13–P16 (`01`)](./01_patterns_and_nested_loops.md#16-pattern-13-increasing-number-triangle) | [P17 Alpha-Hill (`01`)](./01_patterns_and_nested_loops.md#20-pattern-17-alpha-hill) | [P18 Alpha-Triangle (`01`)](./01_patterns_and_nested_loops.md#21-pattern-18-alpha-triangle)

### 2.5 Hard Symmetry, Hollow Borders & Concentric Rings (Patterns 19–22)
- **Fixed-Width `[stars | gap | stars]` Shapes:** Keeping width fixed at `2 * n` reveals why losing `1` star per side adds `2` middle spaces. `P19` (Symmetric-Void) repeats its middle row (`2 * n` rows -> two `n`-row loops), whereas `P20` (Butterfly) hits `spaces == 0` once at row `n` (`2 * n - 1` rows -> `if (i < n) spaces -= 2; else spaces += 2;`).
- **2D Coordinate Formulas:** `P21` prints `*` iff `i == 0 || j == 0 || i == n - 1 || j == n - 1` and `" "` inside; `P22` avoids `O(N^2)` matrix allocation by computing `minDist` to the 4 edges (`top = i`, `left = j`, `right = (2 * n - 2) - j`, `down = (2 * n - 2) - i`) and printing `n - minDist`.
- **Navigate to Details:**
  - [P19 Symmetric-Void (`02`)](./02_must_do_pattern_problems.md#22-pattern-19-symmetric-void-pattern) | [P20 Butterfly (`02`)](./02_must_do_pattern_problems.md#23-pattern-20-symmetric-butterfly-pattern) | [Visual: Hard Symmetry](./assets/02_hard_patterns_symmetry_and_width.svg) | [P21 Hollow Square (`02`)](./02_must_do_pattern_problems.md#24-pattern-21-hollow-rectangle--square-pattern) | [P22 Concentric Rings (`01`)](./01_patterns_and_nested_loops.md#25-pattern-22-concentric-square-number-pattern) | [P22 Distance Transform (`02`)](./02_must_do_pattern_problems.md#25-pattern-22-concentric-number-square) | [Visual: Ring Distance](./assets/01_pattern22_concentric_rings.svg)

---

## 📚 References
## 3. Quick-Reference Formula Cheat Sheet

- 📺 [Striver's Pattern Video](https://www.youtube.com/watch?v=tNm_NNSB3_w&list=PLgUwDviBIf0oF6QL8m22w1hIDC1vJ_BHz)
- 🌐 [takeUforward A2Z Sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/)
| Pattern Family | Outer Bounds | Key Inner Formula | Complexity |
| :--- | :---: | :--- | :---: |
| Upright / Inverted Triangles (`P1`–`P6`) | `N` rows | `j <= i` (0-based) or `n - i + 1` (1-based) | `O(N^2)` time, `O(1)` space |
| Upright / Inverted Pyramids (`P7`–`P9`, `P17`) | `N` or `2*N` rows | Spaces: `n - i - 1` / `i`; Symbols: `2*i + 1` / `2*n - (2*i + 1)` | `O(N^2)` time, `O(1)` space |
| Single-Peak Half-Diamond & Butterfly (`P10`, `P20`) | `2*N - 1` rows | `stars = (i <= n) ? i : (2*n - i)`; P20 gap: `(i < n) ? -=2 : +=2` | `O(N^2)` time, `O(1)` space |
| Number Crown & Void (`P12`, `P19`) | `N` or `2*N` rows | Gap `2*(n - 1)` stepping by `+/- 2` | `O(N^2)` time, `O(1)` space |
| Hollow Square & Concentric Rings (`P21`–`P22`) | `N` or `2*N - 1` rows | `P21`: border `i/j` in `{0, n - 1}`; `P22`: `n - minDist` (`last = 2*n - 2`) | `O(N^2)` time, `O(1)` space |

---

## 4. Common Pitfalls & Cross-Pattern Gotchas

- **Reusing `i` inside nested loops:** Always use distinct counters (`j`, `ch`) so inner loops never overwrite the outer row counter.
- **0-Based vs 1-Based Index Drift:** Mixing indexing conventions flips `j <= i` vs `j < i`, `n - i` vs `n - i + 1`, and row-parity checks in Pattern 11.
- **Hardcoding Sample Sizes:** Writing `6`, `8`, or `'E'` passes `N = 4` or `5` locally and fails judge test cases `t`; derive initial spaces (`2 * (n - 1)`, `2 * n - 2`) and ending letters (`'A' + n - 1`) from `n`.
- **Last Index Off-by-One in Pattern 22:** A `(2 * n - 1)` grid has max 0-based index `2 * n - 2`—subtracting from `2 * n - 1` breaks right and bottom symmetry.
- **Judge Whitespace Precision:** Check whether the platform expects trailing spaces after stars (`"* "` vs `"*"`) or omits interior blanks in `P21`.

---

## 5. Quick Revision Summary

> [!TIP]
> **Module Takeaway:** Never guess nested loop bounds globally. Inspect **one row**, keep total row width fixed (counting spaces), compare two neighboring rows to derive deltas, and check the **first**, **middle**, and **last** rows before coding.

- **Two Loops Suffice Almost Everywhere:** Outer loop tracks rows; sequential inner loops track `[left | gap | right]` segments per row.
- **Know Your Symmetry Mode:** Repeated middle rows (`P9`, `P19`) split cleanly into two `n`-row loops; single-peak rows (`P10`, `P20`) use one `2 * n - 1` loop with a branch at `n`.
- **Coordinate Formulas Beat Extra Memory:** Hollow (`P21`) and concentric (`P22`) grids compute each cell directly in `O(1)` auxiliary space without allocating a 2D array.

### Self-Test Q&A

1. **How do you decide between two `n`-row loops (`P9`, `P19`) and one `2*n - 1` loop (`P10`, `P20`)?**
   <details><summary>Answer</summary>Check the center of the shape. If the widest/transition row repeats twice back-to-back (rows <code>n</code> and <code>n + 1</code>), split into two separate <code>n</code>-row loops. If the peak row appears only once, use a single <code>2*n - 1</code> loop and flip the star/space rule at row <code>n</code>.</details>

2. **In Pattern 22 (`n = 4`), why is the last valid index `2*n - 2 = 6` instead of `7`?**
   <details><summary>Answer</summary>The matrix has <code>2*n - 1 = 7</code> rows and columns, so under 0-based indexing valid coordinates run from <code>0</code> to <code>(2*n - 1) - 1 = 2*n - 2 = 6</code>.</details>

3. **Why should `print18` avoid hardcoding `'E'` for the starting letter?**
   <details><summary>Answer</summary><code>'E'</code> only works when <code>n = 5</code>. Computing <code>char endChar = 'A' + n - 1;</code> makes the triangle work for any <code>1 &lt;= n &lt;= 26</code>.</details>
