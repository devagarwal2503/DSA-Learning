/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 10 — Half-Diamond Star Pattern
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-10?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-28
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Unlike Pattern 9, the widest peak row (`n` stars) appears ONCE, so there
 *  are `2 * n - 1` rows. Once `i > n`, the current row is `(i - n)` rows
 *  below the peak, so `stars = n - (i - n) = 2 * n - i`.
 *
 *  🧠 APPROACH (Unified Outer Loop with Symmetry Formula — Optimal):
 *  1. Run outer loop `i` from 1 to `2 * n - 1`.
 *  2. Initialize `stars = i`; if `i > n`, reflect via `stars = 2 * n - i`.
 *  3. Run inner loop `j` from 1 to `stars` printing '*', then emit newline.
 *  (Alternative: two sequential phases `1..n` and `n - 1..1`.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Runs `2 * 1 - 1 = 1` row and prints a single `*`.
 *  - Duplicate -> Looping `2 * n` rows repeats the widest middle row twice.
 *  - n - i bug -> Using `n - i` instead of `2 * n - i` goes negative for i > n.
 *  - Spaces    -> Left-aligned: print no leading or between-star spaces.
 *
 *  ⏱️ Time  : O(N^2) — Total prints = N*(N+1)/2 + N*(N-1)/2 = N^2 stars.
 *  💾 Space : O(1)   — Only fixed loop counters i, j, and stars are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal DRY): Single outer loop across 2 * n - 1 rows.
    void pattern10(int n) {
        for (int i = 1; i <= 2 * n - 1; i++) {
            int stars = i;
            // After crossing peak row n, reflect star count around n
            if (i > n) {
                stars = 2 * n - i;
            }

            for (int j = 1; j <= stars; j++) {
                cout << "*";
            }
            cout << '\n';
        }
    }

    // Approach 1 (Two Separate Phases): Upper `1..n` + lower `n - 1..1`.
    void pattern10TwoPhases(int n) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= i; j++) cout << "*";
            cout << '\n';
        }
        for (int i = n - 1; i >= 1; i--) {
            for (int j = 1; j <= i; j++) cout << "*";
            cout << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution sol;
    sol.pattern10(n);
    return 0;
}
