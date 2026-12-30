/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 20 — Butterfly Star Pattern
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-20?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🔵 Core
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-30
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Exact inverse of Pattern 19: starts with the widest gap (`2 * n - 2`),
 *  closes to 0 at the SINGLE middle row (`i = n`), then reopens back to
 *  `2 * n - 2`. Every row maintains constant width `2 * stars + spaces = 2 * n`.
 *
 *  🧠 APPROACH (Single Outer Loop with State Tracking — Optimal):
 *  1. Set `spaces = 2 * n - 2` before the outer loop.
 *  2. Loop `i = 1..2 * n - 1`: `stars = (i > n) ? (2 * n - i) : i`.
 *  3. Print `stars` `*`, `spaces` `' '`, `stars` `*`, then `'\n'`.
 *  4. Update `spaces` AFTER printing: `if (i < n) spaces -= 2; else spaces += 2;`.
 *  (Alternatives: two separate loops, or closed-form `min(i, 2 * n - i)`.)
 *
 *  ⚠️ EDGE CASES:
 *  - `i <= n` trap -> Drops `spaces` from `0` to `-2` at middle row; use `i < n`.
 *  - Duplicate mid -> Pattern 20 has `2 * n - 1` rows (NOT `2 * n` like P19).
 *  - Update order  -> Mutate `spaces` AFTER printing the current row.
 *  - n = 1         -> Single row outputs `**` with zero spaces.
 *
 *  ⏱️ Time  : O(N^2) — (2 * N - 1) rows × (2 * N) chars = 4N^2 - 2N outputs.
 *  💾 Space : O(1)   — Only fixed scalar variables (`i`, `j`, `stars`, `spaces`).
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <algorithm>
#include <iostream>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Reference): Single outer loop with running `spaces`.
    void pattern20(int n) {
        int spaces = 2 * n - 2;

        for (int i = 1; i <= 2 * n - 1; i++) {
            int stars = (i > n) ? (2 * n - i) : i;

            for (int j = 1; j <= stars; j++) cout << '*';
            for (int j = 1; j <= spaces; j++) cout << ' ';
            for (int j = 1; j <= stars; j++) cout << '*';
            cout << '\n';

            // Strict `<` ensures middle row (i == n) flips spaces from 0 -> 2.
            if (i < n) {
                spaces -= 2;
            } else {
                spaces += 2;
            }
        }
    }

    // Approach 3 (Optimal Zero-State): Closed-form formula in O(1) space.
    void pattern20Formula(int n) {
        int totalRows = 2 * n - 1;

        for (int i = 1; i <= totalRows; i++) {
            int stars = min(i, 2 * n - i);
            int spaces = 2 * (n - stars);

            for (int j = 0; j < stars; j++) cout << '*';
            for (int j = 0; j < spaces; j++) cout << ' ';
            for (int j = 0; j < stars; j++) cout << '*';
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Two separate outer loops with shared helper.
    void pattern20Split(int n) {
        auto printRow = [](int stars, int spaces) {
            for (int j = 0; j < stars; j++) cout << '*';
            for (int j = 0; j < spaces; j++) cout << ' ';
            for (int j = 0; j < stars; j++) cout << '*';
            cout << '\n';
        };

        for (int i = 1; i <= n; i++) {
            printRow(i, 2 * (n - i));
        }
        for (int i = n - 1; i >= 1; i--) {
            printRow(i, 2 * (n - i));
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern20(n);
    return 0;
}
