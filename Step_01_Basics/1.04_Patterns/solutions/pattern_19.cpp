/*
 * ═══════════════════════════════════════════════════════════════════════
 *  Problem    : Pattern 19 — Symmetric Star Pattern (Symmetric Void)
 *  Platform   : takeUforward (Striver A2Z)
 *  Link       : https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/pattern-19?source=strivers-a2z-dsa-sheet
 *  Difficulty : 🟢 Basic
 *  Step       : Step 1.4 — Patterns
 *  Date       : 2026-12-29
 * ═══════════════════════════════════════════════════════════════════════
 *
 *  💡 AHA! MOMENT:
 *  Every row maintains the exact width `2 * n`: `2 * S + G = 2 * n`.
 *  Removing 1 star from EACH wing frees 2 middle spaces (`iniS += 2`).
 *  Both halves print `n` rows — the narrowest row IS duplicated across the
 *  mirror line, yielding `2 * n` total rows (NOT `2 * n - 1`).
 *
 *  🧠 APPROACH (Two-Half Nested Loops with `iniS` — Optimal):
 *  1. Upper half (`i = 0..n - 1`, `iniS = 0`): print `(n - i)` `*`, `iniS` `' '`,
 *     `(n - i)` `*`, newline, `iniS += 2`.
 *  2. Reset `iniS = 2 * n - 2` (upper loop exited with `iniS == 2 * n`!).
 *  3. Lower half (`i = 1..n`): print `i` `*`, `iniS` `' '`, `i` `*`, newline,
 *     `iniS -= 2`.
 *  (Alternative: unified single outer loop via `stars = row < n ? n - row : row - n + 1`.)
 *
 *  ⚠️ EDGE CASES:
 *  - Missing reset    -> `iniS` exits upper half at `2 * n`, shifting lower half.
 *  - Updating by 1    -> Removing 1 star from both wings requires `iniS += 2` / `-= 2`.
 *  - Mirror duplicate -> Lower half MUST start at `i = 1` (gives `2 * n` rows).
 *  - n = 1            -> Prints two rows of `**` with zero middle spaces.
 *
 *  ⏱️ Time  : O(N^2) — 2 * N rows of 2 * N chars = 4 * N^2 character outputs.
 *  💾 Space : O(1)   — Only fixed scalar variables (`i`, `j`, `iniS`) are used.
 * ═══════════════════════════════════════════════════════════════════════
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ── Solution ────────────────────────────────────────────────────────────

class Solution {
public:
    // Approach 2 (Optimal Reference): Two-half loops with running gap `iniS`.
    void pattern19(int n) {
        int iniS = 0;

        // Upper half: n rows, wings shrink from n -> 1, gap grows from 0 -> 2n - 2.
        for (int i = 0; i < n; i++) {
            for (int j = 1; j <= n - i; j++) cout << '*';
            for (int j = 0; j < iniS; j++) cout << ' ';
            for (int j = 1; j <= n - i; j++) cout << '*';
            iniS += 2;
            cout << '\n';
        }

        // Reset to widest valid gap (exited upper half at 2 * n).
        iniS = 2 * n - 2;

        // Lower half: n rows, wings grow from 1 -> n, gap shrinks from 2n - 2 -> 0.
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= i; j++) cout << '*';
            for (int j = 0; j < iniS; j++) cout << ' ';
            for (int j = 1; j <= i; j++) cout << '*';
            iniS -= 2;
            cout << '\n';
        }
    }

    // Approach 3 (Optimal DRY): Single outer loop via closed-form invariant.
    void pattern19Unified(int n) {
        int totalRows = 2 * n;
        for (int row = 0; row < totalRows; row++) {
            int stars = (row < n) ? (n - row) : (row - n + 1);
            int spaces = 2 * (n - stars);

            for (int j = 0; j < stars; j++) cout << '*';
            for (int j = 0; j < spaces; j++) cout << ' ';
            for (int j = 0; j < stars; j++) cout << '*';
            cout << '\n';
        }
    }

    // Approach 1 (Brute Force): 2D grid buffer -> O(N^2) auxiliary space.
    void pattern19Grid(int n) {
        int size = 2 * n;
        vector<string> grid(size, string(size, ' '));

        for (int i = 0; i < n; i++) {
            int stars = n - i;
            for (int j = 0; j < stars; j++) {
                grid[i][j] = '*';
                grid[i][size - 1 - j] = '*';
            }
        }
        for (int i = 1; i <= n; i++) {
            int row = n + i - 1;
            for (int j = 0; j < i; j++) {
                grid[row][j] = '*';
                grid[row][size - 1 - j] = '*';
            }
        }
        for (const string& row : grid) {
            cout << row << '\n';
        }
    }
};

int main() {
    int n = 4;
    Solution sol;
    sol.pattern19(n);
    return 0;
}
