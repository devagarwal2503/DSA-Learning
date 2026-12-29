/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 15 — Reverse Letter Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-15?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Combines Pattern 5 (inverted row length `n - i`) with Pattern 14 (`'A'`-
 *  anchored char loop). Since `'A'` occupies offset 0, printing `n - i` letters
 *  ends inclusively at `'A' + (n - i - 1)` (or strictly `< 'A' + (n - i)`).
 *
 *  🧠 APPROACH (Direct Nested Character Loop — Optimal):
 *  1. Outer loop `i = 0..n - 1`.
 *  2. Inner loop `for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++)` prints `ch`.
 *  3. Print `'\n'` after each row (no spaces between letters).
 *  (Alternative: countdown `len = n..1` with `ch < 'A' + len`, or string buffer.)
 *
 *  ⚠️ EDGE CASES:
 *  - Off-by-one   -> `<= 'A' + (n - i)` prints one extra letter on every row.
 *  - n = 1        -> Row 0 runs `'A'..'A'` and outputs `A`.
 *  - n = 26       -> Row 0 runs `'A'..'Z'` (ASCII 65..90, safely < 127).
 *  - No spaces    -> Output is contiguous (`ABCD`, not `A B C D`).
 *
 *  ⏱️ Time  : O(N^2) — Prints N + (N - 1) + ... + 1 = N * (N + 1) / 2 characters.
 *  💾 Space : O(1)   — Only fixed loop variables (`i`, `ch`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal): Direct nested character loop in O(1) space.
    void pattern15(int n) {
        for (int i = 0; i < n; i++) {
            for (char ch = 'A'; ch <= 'A' + (n - i - 1); ch++) {
                cout << ch;
            }
            cout << '\n';
        }
    }

    // Variant: Countdown outer loop avoiding the `- 1` expression.
    void pattern15Countdown(int n) {
        for (int len = n; len >= 1; len--) {
            for (char ch = 'A'; ch < 'A' + len; ch++) {
                cout << ch;
            }
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): String buffer + pop_back() -> O(N) auxiliary space.
    void pattern15Buffer(int n) {
        if (n <= 0) return;

        string row;
        row.reserve(n);
        for (int j = 0; j < n; j++) {
            row.push_back(static_cast<char>('A' + j));
        }
        for (int i = 0; i < n; i++) {
            cout << row << '\n';
            row.pop_back();
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern15(n);
    return 0;
}
