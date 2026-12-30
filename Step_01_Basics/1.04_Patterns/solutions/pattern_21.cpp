/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 21 — Hollow Square Star Pattern
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-21?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🔵 Core
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-30
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Treat the hollow square as a 0-indexed `n x n` coordinate grid. A cell
 *  `(i, j)` prints `*` iff it touches ANY of the four edges (`||`, not `&&`):
 *  `i == 0 || j == 0 || i == n - 1 || j == n - 1`. Otherwise print `' '`.
 *
 *  🧠 APPROACH (Coordinate Boundary Predicate — Optimal):
 *  1. Outer loop `i = 0..n - 1` (rows); inner loop `j = 0..n - 1` (cols).
 *  2. If on any border (`i == 0 || j == 0 || i == n - 1 || j == n - 1`), print `*`.
 *  3. Else print `' '` to keep the right edge aligned (`n - 2` interior spaces).
 *  4. Print `'\n'` after each row.
 *  (Alternatives: row-by-row structural split, or prebuilt row strings.)
 *
 *  ⚠️ EDGE CASES:
 *  - `&&` / corners -> `(i==0||i==n-1) && (j==0||j==n-1)` prints 4 corners only.
 *  - Off-by-one     -> Last index is `n - 1`, NOT `n`.
 *  - n = 1          -> Single `*` (all 4 edge conditions hold simultaneously).
 *  - n = 2          -> Solid 2x2 (`**` / `**`); zero interior spaces.
 *  - n <= 0         -> Guarded in template-string variant to avoid length_error.
 *
 *  ⏱️ Time  : O(N^2) — Visits all N * N cells in the square grid.
 *  💾 Space : O(1)   — Only fixed loop counters (`i`, `j`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Reference): Unified 4-edge OR predicate in O(1) space.
    void pattern21(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 || j == 0 || i == n - 1 || j == n - 1) {
                    cout << '*';
                } else {
                    cout << ' ';
                }
            }
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Row-by-row structural decomposition.
    void pattern21Rows(int n) {
        for (int i = 0; i < n; i++) {
            if (i == 0 || i == n - 1) {
                for (int j = 0; j < n; j++) cout << '*';
            } else {
                cout << '*';
                for (int j = 0; j < n - 2; j++) cout << ' ';
                cout << '*';
            }
            cout << '\n';
        }
    }

    // Approach 3 (I/O-Optimized Variant): Prebuilt row templates -> O(N) space.
    void pattern21Templates(int n) {
        if (n <= 0) return;

        string borderRow(n, '*');
        cout << borderRow << '\n';
        if (n == 1) return;

        if (n > 2) {
            string middleRow = "*" + string(n - 2, ' ') + "*";
            for (int i = 0; i < n - 2; i++) {
                cout << middleRow << '\n';
            }
        }
        cout << borderRow << '\n';
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern21(n);
    return 0;
}
