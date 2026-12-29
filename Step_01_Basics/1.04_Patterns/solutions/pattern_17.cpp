/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 17 — Centered Alphabet Pyramid (Alpha-Hill)
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-17?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Combines Pattern 7 centering (`n - i - 1` leading spaces, `2 * i + 1` chars)
 *  with a palindromic midpoint `breakpoint = (2 * i + 1) / 2` (= `i`).
 *  Print `ch` FIRST; climb (`ch++`) while `j <= breakpoint`, then mirror (`ch--`).
 *
 *  🧠 APPROACH (Single Loop with Breakpoint — Optimal):
 *  1. Outer loop `i = 0..n - 1`.
 *  2. Print `n - i - 1` leading spaces.
 *  3. Reset `char ch = 'A'`, set `breakpoint = (2 * i + 1) / 2`.
 *  4. Loop `j = 1..2 * i + 1`: print `ch`; `if (j <= breakpoint) ch++; else ch--;`.
 *  5. Emit `'\n'`. (Alternative: split ascending & descending loops.)
 *
 *  ⚠️ EDGE CASES:
 *  - 0- vs 1-based `j` -> `j = 1` uses `j <= breakpoint`; `j = 0` needs `j < breakpoint`.
 *  - Hoisted `ch`      -> Declaring `ch = 'A'` outside outer loop breaks row 2+.
 *  - Trailing `ch--`   -> Final iteration decrements `'A'` to `'@'`, unused.
 *  - n = 1 / n = 26    -> Prints `A` for n = 1; peaks cleanly at `'Z'` for n = 26.
 *
 *  ⏱️ Time  : O(N^2) — N * (N - 1) / 2 spaces + N^2 letters printed.
 *  💾 Space : O(1)   — Only fixed scalar variables (`i`, `j`, `ch`, `breakpoint`).
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal): Single character loop with midpoint breakpoint.
    void pattern17(int n) {
        for (int i = 0; i < n; i++) {
            // 1. Leading spaces to center-align the row.
            for (int j = 0; j < n - i - 1; j++) {
                cout << " ";
            }

            // 2. Palindromic letters around midpoint breakpoint (= i).
            char ch = 'A';
            int breakpoint = (2 * i + 1) / 2;
            for (int j = 1; j <= 2 * i + 1; j++) {
                cout << ch;
                if (j <= breakpoint) {
                    ch++;
                } else {
                    ch--;
                }
            }

            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Split ascending and descending loops (branchless).
    void pattern17Split(int n) {
        for (int i = 0; i < n; i++) {
            for (int s = 0; s < n - i - 1; s++) {
                cout << " ";
            }
            for (char ch = 'A'; ch <= 'A' + i; ch++) {
                cout << ch;
            }
            for (char ch = 'A' + i - 1; ch >= 'A'; ch--) {
                cout << ch;
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern17(n);
    return 0;
}
