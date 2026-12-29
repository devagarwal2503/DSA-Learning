/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 13 — Increasing Number Triangle (Floyd's Triangle)
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-13?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Geometry matches Pattern 3 identically (`i = 1..n`, `j = 1..i`), but the
 *  printed counter must persist across rows. Declaring `int num = 1;`
 *  OUTSIDE the outer loop is the only change that creates Floyd's Triangle.
 *
 *  🧠 APPROACH (Stateful Counter — Optimal):
 *  1. Initialize `num = 1` before the outer loop so it never resets.
 *  2. Outer loop `i = 1..n`; inner loop `j = 1..i`.
 *  3. Print `num << " "` (including trailing space) and increment `num++`.
 *  4. Print `'\n'` after each row.
 *  (Alternative: triangular formula `(i * (i - 1)) / 2 + j` for O(1) cell lookup.)
 *
 *  ⚠️ EDGE CASES:
 *  - num inside loop -> Resets every row (prints Pattern 3 instead of Pattern 13).
 *  - Trailing space  -> Problem expects one space after EVERY number, incl. last.
 *  - n = 1 / n <= 0  -> Prints `1 ` for n = 1; safely prints nothing for n <= 0.
 *  - Large n         -> Value exceeds 32-bit int at n >= 65536 (use `long long`).
 *
 *  ⏱️ Time  : O(N^2) — Prints 1 + 2 + ... + N = N * (N + 1) / 2 numbers.
 *  💾 Space : O(1)   — Only fixed scalar variables (`num`, `i`, `j`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal): Persistent counter across rows in O(1) space.
    void pattern13(int n) {
        int num = 1; // Declared OUTSIDE outer loop so state persists across rows.

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= i; j++) {
                cout << num << " ";
                num++;
            }
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Stateless triangular-number formula.
    void pattern13Formula(int n) {
        for (int i = 1; i <= n; i++) {
            long long prevCount = (1LL * i * (i - 1)) / 2;
            for (int j = 1; j <= i; j++) {
                cout << (prevCount + j) << " ";
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern13(n);
    return 0;
}
