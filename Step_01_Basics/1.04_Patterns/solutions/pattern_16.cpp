/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 16 — Repeated Letter Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-16?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Character counterpart of Pattern 4. Row index `i` (0-indexed) determines
 *  both the letter (`char ch = 'A' + i`) and the repeat count (`i + 1`).
 *  Compute `ch` ONCE before the inner loop so every row stays constant.
 *
 *  🧠 APPROACH (Direct Row Character Formula — Optimal):
 *  1. Outer loop `i = 0..n - 1`.
 *  2. Compute `char ch = 'A' + i` once per row.
 *  3. Inner loop `j = 0..i` prints `ch` without spaces.
 *  4. Print `'\n'` after finishing the row.
 *  (Alternative: `ch++` state after each row, or `string(i + 1, ch)` -> O(N) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - Wrong index         -> Using `'A' + j` outputs Pattern 14 (`A`, `AB`, `ABC`).
 *  - Integer promotion   -> `cout << 'A' + i;` prints 65, 6666; store in `char`.
 *  - Off-by-one          -> `j < i` prints blank first line; use `j <= i`.
 *  - n = 1 / n = 26      -> Prints `A` for n = 1; row 26 prints 26 `'Z'`s.
 *
 *  ⏱️ Time  : O(N^2) — Prints 1 + 2 + ... + N = N * (N + 1) / 2 characters.
 *  💾 Space : O(1)   — Only fixed scalar variables (`i`, `j`, `ch`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal): Pure row formula in O(1) space.
    void pattern16(int n) {
        for (int i = 0; i < n; i++) {
            char ch = 'A' + i; // Computed once per row.
            for (int j = 0; j <= i; j++) {
                cout << ch;
            }
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Incremental `ch++` state in O(1) space.
    void pattern16Incremental(int n) {
        char ch = 'A';
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                cout << ch;
            }
            cout << '\n';
            ch++;
        }
    }

    // Approach 3 (Alternative): std::string fill constructor -> O(N) space.
    void pattern16String(int n) {
        for (int i = 0; i < n; i++) {
            char ch = 'A' + i;
            cout << string(i + 1, ch) << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern16(n);
    return 0;
}
