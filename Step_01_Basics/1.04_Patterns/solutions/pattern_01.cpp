/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 1 — Square Star Pattern (Rectangular Star Pattern)
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-1?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-26
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Every 2D pattern splits into two independent responsibilities:
 *  the outer loop (i) controls vertical rows, and the inner loop (j)
 *  controls horizontal columns. Placing `endl` strictly *after* the inner
 *  loop finishes keeps all n stars on the same line.
 *
 *  🧠 APPROACH (Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 0 to n - 1 (exactly n rows).
 *  2. For each row, run inner loop `j` from 0 to n - 1 printing '*'.
 *  3. Emit `endl` right after the inner loop ends, inside the outer loop.
 *  (Alternative: pre-build `string(n, '*')` and print it n times -> O(N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Prints a single '*' followed by a newline.
 *  - n <= 0    -> Outer loop terminates immediately and prints nothing.
 *  - endl bug  -> Placing `endl` inside the j loop prints N^2 stars vertically.
 *  - Spaces    -> Print "*" (no trailing spaces unless explicitly requested).
 *
 *  ⏱️ Time  : O(N^2) — N rows x N stars printed per row (theoretical lower bound).
 *  💾 Space : O(1)   — Only fixed loop counters i and j are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 1 (Optimal Space): Prints n rows with n stars in each row.
    void pattern1(int n) {
        // Outer loop controls the rows (0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop prints n stars on the current row
            for (int j = 0; j < n; j++) {
                cout << "*";
            }
            // Move to the next line after completing the current row
            cout << endl;
        }
    }

    // Approach 2 (I/O-Optimized): Pre-builds one row string of n stars -> O(N) space.
    void pattern1RowString(int n) {
        if (n <= 0) return;

        string row(n, '*');
        for (int i = 0; i < n; i++) {
            cout << row << endl;
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern1(n);
    return 0;
}
