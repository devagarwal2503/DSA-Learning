/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 9 — Diamond Star Pattern
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-9?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-28
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  A 2 * n-row diamond is a vertical stack of Pattern 7 (erect pyramid) and
 *  Pattern 8 (inverted pyramid). Because Pattern 7's last row and Pattern 8's
 *  first row both have 0 leading spaces and `2 * n - 1` stars, calling them
 *  back-to-back produces the exact required middle seam.
 *
 *  🧠 APPROACH (Modular Decomposition — Optimal Readability & Space):
 *  1. Call `erect_pyramid(n)` for the upper n rows (`n - i - 1` spaces, `2 * i + 1` stars).
 *  2. Call `inverted_pyramid(n)` for the lower n rows (`i` spaces, `2 * n - (2 * i + 1)` stars).
 *  (Alternative: unified `2 * n` loop with mirror index `(row < n) ? row : 2 * n - 1 - row`.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Outputs two rows of `*` (not a single `*`).
 *  - n = 0     -> Both loops terminate immediately, prints nothing.
 *  - Parens    -> `2 * n - 2 * i + 1` (missing parens) prints `2 * n + 1` stars at i = 0.
 *  - Trailing  -> Omit trailing spaces after stars.
 *
 *  ⏱️ Time  : O(N^2) — Prints 2 * N^2 stars and N * (N - 1) leading spaces.
 *  💾 Space : O(1)   — Only fixed loop counters are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Modular Decomposition): Combine erect and inverted pyramids.
    void pattern9(int n) {
        erect_pyramid(n);
        inverted_pyramid(n);
    }

    // Approach 1 (Unified Single-Loop Mirror): Single loop across 2 * n rows.
    void pattern9Mirror(int n) {
        for (int row = 0; row < 2 * n; row++) {
            int i = (row < n) ? row : (2 * n - 1 - row);
            for (int j = 0; j < n - i - 1; j++) cout << " ";
            for (int j = 0; j < 2 * i + 1; j++) cout << "*";
            cout << '\n';
        }
    }

private:
    void erect_pyramid(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n - i - 1; j++) cout << " ";
            for (int j = 0; j < 2 * i + 1; j++) cout << "*";
            cout << '\n';
        }
    }

    void inverted_pyramid(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) cout << " ";
            for (int j = 0; j < 2 * n - (2 * i + 1); j++) cout << "*";
            cout << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern9(n);
    return 0;
}
