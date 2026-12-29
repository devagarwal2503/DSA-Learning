/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 14 — Increasing Letter Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-14?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Character counterpart of Pattern 3. Because uppercase ASCII letters are
 *  contiguous (`'A' = 65` .. `'Z' = 90`) and `'A'` is already offset 0,
 *  row `i` (0-indexed) runs directly from `ch = 'A'` up to `'A' + i` inclusive.
 *
 *  🧠 APPROACH (Direct char Iteration — Optimal):
 *  1. Outer loop `i = 0..n - 1`.
 *  2. Inner loop resets `char ch = 'A'` on every row and runs `ch <= 'A' + i`.
 *  3. Print `ch` with no spaces, then emit `'\n'` after each row.
 *  (Alternative: integer `j = 0..i` with `static_cast<char>('A' + j)`.)
 *
 *  ⚠️ EDGE CASES:
 *  - Integer promotion -> `cout << 'A' + j;` prints 65, 66, 67; use `char` or cast.
 *  - Off-by-one        -> `< 'A' + i` skips last letter; use `<=` for 0-indexed `i`.
 *  - Reset per row     -> Declaring `ch = 'A'` outside outer loop breaks pattern.
 *  - n = 1 / n = 26    -> Prints `A` for n = 1; ends cleanly at `'Z'` for n = 26.
 *
 *  ⏱️ Time  : O(N^2) — Prints 1 + 2 + ... + N = N * (N + 1) / 2 characters.
 *  💾 Space : O(1)   — Only fixed loop variables (`i`, `ch`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal & Idiomatic): Direct char loop in O(1) space.
    void pattern14(int n) {
        for (int i = 0; i < n; i++) {
            for (char ch = 'A'; ch <= 'A' + i; ch++) {
                cout << ch;
            }
            cout << '\n';
        }
    }

    // Approach 1 (Alternative): Integer column loop with explicit char cast.
    void pattern14Cast(int n) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                cout << static_cast<char>('A' + j);
            }
            cout << '\n';
        }
    }

    // Approach 3 (Alternative): Incremental row buffer -> O(N) auxiliary space.
    void pattern14Buffer(int n) {
        if (n <= 0) return;

        string row;
        row.reserve(n);
        for (int i = 0; i < n; i++) {
            row.push_back(static_cast<char>('A' + i));
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern14(n);
    return 0;
}
