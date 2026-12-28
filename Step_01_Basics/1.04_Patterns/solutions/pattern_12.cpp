/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 12 — Number Crown Pattern
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-12?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-28
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Every row spans a fixed 2 * n width: [1..i] + [spaces] + [i..1].
 *  Row 1 starts with 2 * (n - 1) middle spaces (since two `1`s occupy the
 *  outer slots). Each new row adds 1 digit on BOTH sides (+2 total digits),
 *  forcing `spaces` to shrink by 2 (`spaces -= 2`) until it hits 0 on row n.
 *
 *  🧠 APPROACH (Direct Streaming with 3 Sequential Loops — Optimal):
 *  1. Initialize `spaces = 2 * (n - 1)`.
 *  2. Outer loop `i` from 1 to n:
 *     - Inner Loop 1 (`j = 1..i`): print increasing `j`.
 *     - Inner Loop 2 (`j = 1..spaces`): print `" "`.
 *     - Inner Loop 3 (`j = i..1`): print decreasing `j`.
 *  3. Emit newline and update `spaces -= 2`.
 *  (Alternative: 2D `vector<string>` buffer of size n x 2n -> O(N^2) space, n <= 9.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> `spaces = 0`, single row outputs `11`.
 *  - Last row  -> When `spaces == 0`, `for (j = 1; j <= 0; ...)` skips cleanly.
 *  - Gap init  -> Using `2 * n` leaves 2 extra spaces on row 1; start at `2 * (n - 1)`.
 *  - Shrink    -> `spaces -= 2` (NOT `spaces -= 1`, since both sides grow by +1).
 *
 *  ⏱️ Time  : O(N^2) — 2 * N characters printed per row across N rows = 2 * N^2 ops.
 *  💾 Space : O(1)   — Only fixed loop counters i, j, and spaces are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Space): Outer loop + 3 sequential inner loops in O(1) space.
    void pattern12(int n) {
        int spaces = 2 * (n - 1);

        for (int i = 1; i <= n; i++) {
            // 1. Print increasing numbers from 1 to i.
            for (int j = 1; j <= i; j++) {
                cout << j;
            }

            // 2. Print middle spaces (skips cleanly when spaces == 0).
            for (int j = 1; j <= spaces; j++) {
                cout << " ";
            }

            // 3. Print decreasing numbers from i down to 1.
            for (int j = i; j >= 1; j--) {
                cout << j;
            }

            cout << '\n';
            spaces -= 2;
        }
    }

    // Approach 1 (Brute Force): 2D grid buffer (single-digit n <= 9) -> O(N^2) space.
    void pattern12Brute(int n) {
        if (n <= 0) return;

        vector<string> grid(n, string(2 * n, ' '));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                char digit = '1' + j;
                grid[i][j] = digit;
                grid[i][2 * n - 1 - j] = digit;
            }
        }

        for (int i = 0; i < n; i++) {
            cout << grid[i] << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern12(n);
    return 0;
}
