/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 2 — Right-Angled Triangle of Stars
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-2?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-26
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Unlike Pattern 1 (fixed n stars per row), row i (0-based) needs (i + 1)
 *  stars. Coupling the inner loop condition directly to the row index via
 *  `j <= i` cuts the grid diagonally into a left-aligned triangle.
 *
 *  🧠 APPROACH (Direct Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 0 to n - 1 (controls the n rows).
 *  2. For each row, run inner loop `j` from 0 to `i` inclusive, printing '*'.
 *  3. Emit a newline (`'\n'` / `endl`) after the inner loop ends.
 *  (Alternative: incremental `row.push_back('*')` -> O(N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Prints a single '*' followed by a newline.
 *  - n <= 0    -> Outer condition `i < n` is false, prints nothing.
 *  - j < i bug -> Using `<` instead of `<=` skips row 0 and prints n - 1 rows.
 *  - Newline   -> Missing or misplaced newline collapses columns/rows.
 *
 *  ⏱️ Time  : O(N^2) — Total prints = 1 + 2 + ... + N = N * (N + 1) / 2.
 *  💾 Space : O(1)   — Only fixed loop counters i and j are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Space): Direct nested loops in O(1) auxiliary space.
    static void pattern2(int n) {
        // Outer loop controls the rows (0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop prints (i + 1) stars for the current row
            for (int j = 0; j <= i; j++) {
                cout << "*";
            }
            // Move to the next line after completing the current row
            cout << '\n';
        }
    }

    // Approach 1 (Extra Space): Incremental string accumulation -> O(N) space.
    static void pattern2RowString(int n) {
        string row;
        for (int i = 0; i < n; i++) {
            row.push_back('*');
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern2(n);
    return 0;
}
