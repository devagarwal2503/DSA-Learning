/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 8 — Centered Inverted Star Pyramid
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-8?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-28
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Pattern 8 is the vertical mirror of Pattern 7: row `i` (0-indexed) prints
 *  `i` leading spaces followed sequentially by `2 * n - (2 * i + 1)` stars
 *  (derived from `(2 * n - 1) - 2 * i`). Never print trailing spaces.
 *
 *  🧠 APPROACH (Direct Streaming with Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 0 to n - 1.
 *  2. Inner Loop 1 (`j < i`): print `i` leading spaces.
 *  3. Inner Loop 2 (`j < 2 * n - (2 * i + 1)`): print stars.
 *  4. Emit a newline (`'\n'` / `endl`) after Loop 2 completes.
 *  (Alternative: `vector<string>` 2D grid -> O(N^2) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> 0 spaces + 1 star (`*`), centered cleanly.
 *  - n <= 0    -> Outer condition `i < n` is false, prints nothing.
 *  - Missing+1 -> Using `2 * n - 2 * i` prints even counts (8, 6, 4, 2).
 *  - Trailing  -> Omit trailing spaces to avoid presentation errors.
 *
 *  ⏱️ Time  : O(N^2) — N^2 stars + N * (N - 1) / 2 leading spaces.
 *  💾 Space : O(1)   — Only fixed loop counters i and j are allocated.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Space): Two sequential inner loops in O(1) space.
    static void pattern8(int n) {
        // Process rows using 0-based indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // 1. Print i leading spaces.
            for (int j = 0; j < i; j++) {
                cout << " ";
            }

            // 2. Print 2 * n - (2 * i + 1) stars in the current row.
            for (int j = 0; j < 2 * n - (2 * i + 1); j++) {
                cout << "*";
            }

            // 3. Start a new line after completing the row.
            cout << '\n';
        }
    }

    // Approach 1 (Brute Force): 2D character grid simulation -> O(N^2) space.
    static void pattern8Brute(int n) {
        if (n <= 0) return;

        int cols = 2 * n - 1;
        vector<string> grid(n, string(cols, ' '));
        for (int i = 0; i < n; i++) {
            int left = i;
            int right = cols - 1 - i;
            for (int j = left; j <= right; j++) {
                grid[i][j] = '*';
            }
        }

        for (int i = 0; i < n; i++) {
            cout << grid[i] << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution::pattern8(n);
    return 0;
}
