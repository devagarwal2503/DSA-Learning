/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 18 — Reverse Alphabet Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-18?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Flip Pattern 14's anchor: instead of fixing the start at `'A'`, fix the
 *  END at `'A' + n - 1` and walk the starting letter backward (`'A' + i` for
 *  `i = n - 1 .. 0`). Rows stay strictly left-aligned at column 0.
 *
 *  🧠 APPROACH (Backward Outer Loop — Optimal):
 *  1. Outer loop `i = n - 1` down to `0` (direct offset of starting letter).
 *  2. Inner loop `for (char ch = 'A' + i; ch < 'A' + n; ch++)` prints `ch << " "`.
 *  3. Print `'\n'` after each row (every letter has a trailing space).
 *  (Alternative: forward `row = 0..n - 1` with `endChar = 'A' + n - 1`.)
 *
 *  ⚠️ EDGE CASES:
 *  - `<` vs `<=`       -> `<= 'A' + n` prints extra `'E'` (or `'['` for n = 26).
 *  - Trailing space    -> Problem expects one space after EVERY letter, incl. last.
 *  - Left alignment    -> Zero leading spaces; do not indent earlier rows.
 *  - n = 1 / n = 26    -> Prints `A ` for n = 1; `'A' + 26 = 91 < 127` (no overflow).
 *
 *  ⏱️ Time  : O(N^2) — Prints 1 + 2 + ... + N = N * (N + 1) / 2 letters + spaces.
 *  💾 Space : O(1)   — Only fixed loop variables (`i`, `ch`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 3 (Optimal Reference): Backward outer loop directly mapping `'A' + i`.
    void pattern18(int n) {
        for (int i = n - 1; i >= 0; i--) {
            for (char ch = 'A' + i; ch < 'A' + n; ch++) {
                cout << ch << " ";
            }
            cout << '\n';
        }
    }

    // Approach 2 (Alternative): Forward outer loop with explicit end/start anchors.
    void pattern18Forward(int n) {
        char endChar = 'A' + n - 1;
        for (int row = 0; row < n; row++) {
            char startChar = endChar - row;
            for (char ch = startChar; ch <= endChar; ch++) {
                cout << ch << ' ';
            }
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Alphabet string buffer -> O(N) auxiliary space.
    void pattern18Buffer(int n) {
        string alpha;
        alpha.reserve(n);
        for (int i = 0; i < n; i++) {
            alpha.push_back(static_cast<char>('A' + i));
        }
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                cout << alpha[j] << ' ';
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern18(n);
    return 0;
}
