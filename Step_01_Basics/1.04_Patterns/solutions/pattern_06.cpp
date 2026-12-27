/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 6 — Inverted Number Triangle
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-6?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-27
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Pattern 6 combines Pattern 5's shrinking inner loop (`j < n - i`) with
 *  Pattern 3's column-counter output (`j + 1` under 0-based indexing). Every
 *  row resets cleanly to `1` and drops the largest number from the end.
 *
 *  🧠 APPROACH (Direct Streaming with Nested Loops — Optimal Space):
 *  1. Run outer loop `i` from 0 to n - 1 (controls the n rows).
 *  2. Reset inner loop `j` to 0 while `j < n - i`, printing `j + 1`.
 *  3. Emit a newline (`'\n'` / `endl`) after the inner loop ends.
 *  (Alternative: buffering rows in `vector<string>` -> O(N^2) space.)
 *
 *  ⚠️ EDGE CASES:
 *  - n = 1     -> Prints a single "1" followed by a newline.
 *  - n <= 0    -> Outer condition `i < n` is false, prints nothing.
 *  - <= vs <   -> Using `j <= n - i` (with `j = 0`) prints one extra value per row.
 *  - Spaces    -> Print `j + 1` contiguously (e.g., "1234", not "1 2 3 4").
 *
 *  ⏱️ Time  : O(N^2) — Total prints = N + (N - 1) + ... + 1 = N * (N + 1) / 2.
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
    // Approach 2 (Optimal Space): Direct streaming with nested loops in O(1) space.
    static void pattern6(int n) {
        // Process rows using indices from 0 to n - 1.
        for (int i = 0; i < n; i++) {
            // Print numbers from 1 to n - i in the current row.
            for (int j = 0; j < n - i; j++) {
                cout << j + 1;
            }
            // Start a new line after completing the row.
            cout << '\n';
        }
    }

    // Approach 1 (Extra Space): Buffered `vector<string>` -> O(N^2) space.
    static void pattern6Buffered(int n) {
        if (n <= 0) return;

        vector<string> rows;
        rows.reserve(n);
        for (int i = 0; i < n; i++) {
            string currentRow;
            for (int j = 0; j < n - i; j++) {
                currentRow += to_string(j + 1);
            }
            rows.push_back(currentRow);
        }

        for (const string& row : rows) {
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 5;
    Solution::pattern6(n);
    return 0;
}
