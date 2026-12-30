/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 22 — Nested Number Square Pattern
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-22?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🔵 Core
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-30
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Grid size is `size = 2 * n - 1`. Each cell's ring value equals `n` minus
 *  its distance to the NEAREST outer border:
 *    `value(i, j) = n - min(i, j, size - 1 - i, size - 1 - j)`
 *  Dual (Chebyshev distance from center `c = n - 1`):
 *    `value(i, j) = 1 + max(abs(i - c), abs(j - c))`
 *
 *  🧠 APPROACH (Four-Border Distance Transform — Optimal):
 *  1. Set `size = 2 * n - 1`.
 *  2. Visit every `(i, j)` in `0..size - 1`.
 *  3. Compute `top = i`, `bottom = size - 1 - i`, `left = j`, `right = size - 1 - j`.
 *  4. `nearest = min(min(top, bottom), min(left, right))`, print `(n - nearest) << " "`.
 *  (Alternatives: Chebyshev distance from center, or 2D matrix layer filling.)
 *
 *  ⚠️ EDGE CASES:
 *  - Off-by-one     -> Last valid index is `size - 1`, NOT `size`.
 *  - min vs max     -> Border distance uses `min`; center distance uses `max`.
 *  - Trailing space -> Problem expects one space after EVERY number, incl. last.
 *  - n = 1 / n <= 0 -> Prints `1 ` for n = 1; grid variant guards `n <= 0`.
 *
 *  ⏱️ Time  : O(N^2) — (2 * N - 1)^2 = 4N^2 - 4N + 1 cells printed in O(1) each.
 *  💾 Space : O(1)   — Only fixed scalar variables are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Reference): 4-border distance transform in O(1) space.
    void pattern22(int n) {
        int size = 2 * n - 1;

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                int top = i;
                int bottom = size - 1 - i;
                int left = j;
                int right = size - 1 - j;

                int nearest = min(min(top, bottom), min(left, right));
                cout << (n - nearest) << " ";
            }
            cout << '\n';
        }
    }

    // Approach 3 (Optimal Dual): Chebyshev distance from center (n - 1, n - 1).
    void pattern22Chebyshev(int n) {
        int size = 2 * n - 1;
        int center = n - 1;

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                int distFromCenter = max(abs(i - center), abs(j - center));
                cout << (1 + distFromCenter) << " ";
            }
            cout << '\n';
        }
    }

    // Approach 1 (Brute Force): 2D matrix layer filling -> O(N^2) space.
    void pattern22Grid(int n) {
        if (n <= 0) return;

        int size = 2 * n - 1;
        vector<vector<int>> grid(size, vector<int>(size, 0));

        for (int layer = 0; layer < n; layer++) {
            int start = layer;
            int end = size - 1 - layer;
            int value = n - layer;

            for (int col = start; col <= end; col++) {
                grid[start][col] = value;
                grid[end][col] = value;
            }
            for (int row = start + 1; row < end; row++) {
                grid[row][start] = value;
                grid[row][end] = value;
            }
        }

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << grid[i][j] << " ";
            }
            cout << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern22(n);
    return 0;
}
