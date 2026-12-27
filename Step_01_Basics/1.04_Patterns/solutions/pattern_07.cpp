/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 7 — Centered Star Pyramid
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-7?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-27
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  A centered pyramid decomposes each row `i` (0-indexed) into two sequential
 *  parts: `(n - i - 1)` leading spaces to align the center, followed by
 *  `(2 * i + 1)` consecutive stars. Both inner loops run one after the other
 *  inside row `i` (not nested inside each other).
 *
 *  🧠 APPROACH (Sequential Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 0 to n - 1.
 *  2. Inner Loop 1 (`j < n - i - 1`): print leading `' '` spaces.
 *  3. Inner Loop 2 (`j < 2 * i + 1`): print `'*'` stars.
 *  4. Emit a newline (`'\n'` / `endl`) after Loop 2 completes.
 *  (Alternative: `string(n - i - 1, ' ')` + `string(2 * i + 1, '*')` -> O(N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> 0 spaces (`j < 0`) + 1 star (`*`), centered cleanly.
 *  - n <= 0    -> Outer condition `i < n` is false, prints nothing.
 *  - Missing -1-> Using `n - i` spaces shifts every row right by 1 extra space.
 *  - Trailing  -> Omit trailing spaces after stars to avoid presentation errors.
 *
 *  ⏱️ Time  : O(N^2) — N*(N - 1)/2 spaces + N^2 stars = (3N^2 - N)/2 prints.
 *  💾 Space : O(1)   — Only loop control variables i and j are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Space): Two sequential inner loops in O(1) space.
    static void pattern7(int n) {
        // Process rows using indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Print n - i - 1 leading spaces.
            for (int j = 0; j < n - i - 1; j++) {
                cout << " ";
            }

            // Print 2 * i + 1 stars in the current row.
            for (int j = 0; j < 2 * i + 1; j++) {
                cout << "*";
            }

            // Start a new line after completing the row.
            cout << '\n';
        }
    }

    // Approach 1 (Extra Space): `std::string` construction per row -> O(N) space.
    static void pattern7RowString(int n) {
        for (int i = 0; i < n; i++) {
            string spaces(n - i - 1, ' ');
            string stars(2 * i + 1, '*');
            cout << spaces << stars << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution::pattern7(n);
    return 0;
}
