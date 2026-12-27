/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 5 — Inverted Right-Angled Star Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-5?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-27
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  The number of stars in row `i` (0-indexed) equals `n` minus the number of
 *  already-completed rows: `stars = n - i`. Keeping every row anchored at
 *  column 0 creates a straight left edge and a shrinking right edge.
 *
 *  🧠 APPROACH (0-Based Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 0 to n - 1 (exactly n rows).
 *  2. For each row, run inner loop `j` from 0 to `n - i - 1` (`j < n - i`) printing '*'.
 *  3. Emit a newline (`'\n'`) after the inner loop completes.
 *  (Alternatives: decrementing `i = n..1` in O(1) space, or `string(i, '*')` -> O(N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Prints a single '*' followed by a newline.
 *  - n <= 0    -> Outer condition `i < n` is false, prints nothing.
 *  - 1-based   -> Using `i = 1..n` requires `j <= n - i + 1`, NOT `j <= n - i`.
 *  - Spaces    -> Print "*" contiguously (no spaces unless requested).
 *
 *  ⏱️ Time  : O(N^2) — Total prints = N + (N - 1) + ... + 1 = N * (N + 1) / 2.
 *  💾 Space : O(1)   — Only fixed loop counters i and j are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 1 (Optimal Space): 0-based nested loops with `n - i` bound.
    static void pattern5(int n) {
        // Outer loop: processes n rows (i from 0 to n - 1)
        for (int i = 0; i < n; i++) {
            // Inner loop: prints (n - i) stars in row i
            for (int j = 0; j < n - i; j++) {
                cout << "*";
            }
            // Move to the next line after finishing the row
            cout << '\n';
        }
    }

    // Approach 2 (Optimal Space): Decrementing outer loop `i = n` down to `1`.
    static void pattern5Decrement(int n) {
        for (int i = n; i >= 1; i--) {
            for (int j = 0; j < i; j++) {
                cout << "*";
            }
            cout << '\n';
        }
    }

    // Approach 3 (Extra Space): Concise single loop using `string(i, '*')` -> O(N) space.
    static void pattern5RowString(int n) {
        for (int i = n; i >= 1; i--) {
            cout << string(i, '*') << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution::pattern5(n);
    return 0;
}
