/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 4 — Repeated Number Right-Angled Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-4?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-27
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  The nested-loop bounds are 100% identical to Pattern 3 (`i = 1..n`,
 *  `j = 1..i`). The only difference is *what* gets printed: `i` stays constant
 *  across the row, while `j` acts purely as a copy counter (`cout << i;`).
 *
 *  🧠 APPROACH (Direct Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 1 to n (sets both the printed value and count).
 *  2. For each row, run inner loop `j` from 1 to i inclusive, printing `i`.
 *  3. Emit a newline (`'\n'` / `endl`) after the inner loop ends.
 *  (Alternative: row-string buffering `row += to_string(i)` -> O(N) / O(N log N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1      -> Prints a single "1" followed by a newline.
 *  - n <= 0     -> Outer condition `i <= n` is false, prints nothing.
 *  - j vs i bug -> Printing `j` outputs Pattern 3 ("123") instead of "333".
 *  - 0-based    -> Starting `i = 0` prints "0/11/222" unless printed as `i + 1`.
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
    static void pattern4(int n) {
        // Outer loop: process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Inner loop: repeat the current row number i times.
            for (int j = 1; j <= i; j++) {
                cout << i;
            }
            // Move to the next line after completing the row.
            cout << '\n';
        }
    }

    // Approach 1 (Extra Space): Row-string buffering -> O(N) / O(N log N) space.
    static void pattern4RowString(int n) {
        for (int i = 1; i <= n; i++) {
            string token = to_string(i);
            string row;
            for (int j = 1; j <= i; j++) {
                row += token;
            }
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern4(n);
    return 0;
}
