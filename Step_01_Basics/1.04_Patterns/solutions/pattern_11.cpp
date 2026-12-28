/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 11 — Binary Number Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-11?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-28
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Under 0-based row indexing (`i = 0..n - 1`), even rows start with 1 and
 *  odd rows start with 0. Within any row, `start = 1 - start` toggles
 *  cleanly between `1` and `0` (`1 -> 0` and `0 -> 1`) without branching.
 *
 *  🧠 APPROACH (Row-Start Initialization + Toggle — Optimal):
 *  1. Run outer loop `i` from 0 to n - 1.
 *  2. Reset `start = (i % 2 == 0) ? 1 : 0` at the start of row i.
 *  3. Run inner loop `j` from 0 to `i` inclusive: print `start << " "` and flip `start = 1 - start`.
 *  4. Emit a newline after each row finishes.
 *  (Alternative: stateless coordinate parity `((i + j) % 2 == 0) ? 1 : 0`.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Prints `1 ` followed by a newline.
 *  - n <= 0    -> Outer condition `i < n` is false, prints nothing.
 *  - No reset  -> Omitting per-row `start` reset breaks row 2 (starts with 0).
 *  - 1-based   -> Switching to `i = 1..n` requires odd rows (`i % 2 != 0`) -> 1.
 *  - Spacing   -> Single space after every digit, including the last digit in each row.
 *
 *  ⏱️ Time  : O(N^2) — Total prints = 1 + 2 + ... + N = N * (N + 1) / 2.
 *  💾 Space : O(1)   — Only fixed variables i, j, and start are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal): Row-parity reset + branchless `1 - start` toggle.
    void pattern11(int n) {
        int start = 1;
        for (int i = 0; i < n; i++) {
            // 0-based: even rows start with 1, odd rows start with 0
            if (i % 2 == 0) {
                start = 1;
            } else {
                start = 0;
            }

            for (int j = 0; j <= i; j++) {
                cout << start << " ";
                start = 1 - start; // Toggle 1 <-> 0
            }
            cout << '\n';
        }
    }

    // Approach 1 (Stateless Parity): Value directly from `(i + j) % 2`.
    void pattern11Parity(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                int val = ((i + j) % 2 == 0) ? 1 : 0;
                cout << val << " ";
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern11(n);
    return 0;
}
