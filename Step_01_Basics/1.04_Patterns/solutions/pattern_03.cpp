/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 3 — Right-Angled Number Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-3?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-27
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Starting both outer (i) and inner (j) loops at 1 makes `i` serve two roles
 *  at once: it identifies the row number and sets the exact ending limit for
 *  `j` (1..i). Printing `j` directly eliminates any +1 offset arithmetic.
 *
 *  🧠 APPROACH (Direct Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 1 to n (controls rows 1..n).
 *  2. For each row, reset inner loop `j` to 1 and loop while `j <= i`, printing `j`.
 *  3. Emit a newline (`'\n'` / `endl`) after the inner loop completes.
 *  (Alternative: incremental string `row += to_string(i)` -> O(N) / O(N log N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1      -> Prints a single "1" followed by a newline.
 *  - n <= 0     -> Outer loop condition `i <= n` is false, prints nothing.
 *  - < vs <=    -> Using `i < n` skips row n; `j < i` drops the final digit `i`.
 *  - Formatting -> No spaces between digits on the same row (e.g., "123").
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
    static void pattern3(int n) {
        // Outer loop: process rows from 1 to n.
        for (int i = 1; i <= n; i++) {
            // Inner loop: print numbers from 1 to the current row number.
            for (int j = 1; j <= i; j++) {
                cout << j;
            }
            // Move to the next line after completing the row.
            cout << '\n';
        }
    }

    // Approach 1 (Extra Space): Incremental row string -> O(N) / O(N log N) space.
    static void pattern3RowString(int n) {
        string row;
        for (int i = 1; i <= n; i++) {
            row += to_string(i);
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution::pattern3(n);
    return 0;
}
