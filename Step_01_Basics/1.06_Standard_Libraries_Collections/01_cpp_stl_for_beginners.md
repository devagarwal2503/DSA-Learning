# C++ STL for Beginners

> **Sources:** [Watch on YouTube](https://youtu.be/RRVYpIET_RU) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/c-stl-for-beginners?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Basics | **Module:** 1.06 Standard Libraries & Collections | **Type:** Concept  
> **Key Topics:** `cpp-stl`, `containers`, `iterators`, `pairs`, `vectors`, `list`, `deque`, `string`, `stack`, `queue`, `priority-queue`, `set`, `map`, `algorithms`, `comparators`

---

## 1. Introduction to C++ STL & Program Skeleton

### Core Intuition & Why It Matters
The **C++ Standard Template Library (STL)** is a pre-built collection of commonly used **algorithms**, **containers**, **iterators**, and **functions (functors)**. Instead of writing hundreds of lines of boilerplate from scratch every time you need a dynamic array, heap, balanced BST, hash table, or sorting routine, STL provides thoroughly tested, optimized building blocks.

Think of the same four quiz scores: `40, 20, 40, 30`. Sorting them (`20, 30, 40, 40`), listing distinct scores (`20, 30, 40`), and counting frequencies (`20 -> 1`, `30 -> 1`, `40 -> 2`) all operate on the exact same input but need different tools. STL gives you `vector`, `sort`, `set`, and `map` to solve each task cleanly. The word **template** explains why a single container works across types (`vector<int>`, `vector<string>`, etc.).

### The Four Pillars Working Together
```mermaid
flowchart LR
    C["Container<br/>(stores data: vector, set, map)"] --> I["Iterator<br/>(marks positions: begin(), end())"]
    I --> A["Algorithm<br/>(sort, find, reverse, count)"]
    F["Function / Comparator<br/>(greater&lt;int&gt;(), custom comp)"] --> A
```

![C++ STL Container Quick-Picker comparing sequence, adaptor, ordered tree, and unordered hash containers](./assets/01_cpp_stl_decision_map.svg)

### Deep-Dive Breakdown
1. **The C++ Code Skeleton**
   - **`#include <bits/stdc++.h>`**: In standard C++, headers are included individually (`<iostream>`, `<vector>`, `<algorithm>`, `<cmath>`, `<string>`, etc.). `<bits/stdc++.h>` is a GCC/GNU shortcut popular in competitive programming (e.g., GNU C++17 judges) that pulls in virtually all standard library headers at once.
   - **`using namespace std;`**: Standard library identifiers live inside the `std` namespace (`std::cin`, `std::cout`, `std::vector`, `std::sort`). Writing `using namespace std;` lets you omit the `std::` prefix throughout small contest programs.
   - **`int main()`**: Entry point where execution starts; returns `0` to signal success.

2. **Quick Refresher on Functions**
   - **`void` Functions**: Perform an action (like printing) and **do not return** a value.
   - **Return-Type Functions**: Specify a return type (`int`, `double`, `char`, etc.) and **return** a computed value to the caller.

### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void printName() {
    cout << "raj\n";
}

int sum(int a, int b) {
    return a + b;
}

int main() {
    printName();                // Prints: raj
    int s = sum(1, 5);          // s receives 6
    cout << s << '\n';          // Prints: 6

    // Minimal STL pipeline: container + iterator + algorithm
    vector<int> scores = {40, 20, 40, 30};
    sort(scores.begin(), scores.end());
    for (int score : scores) {
        cout << score << ' ';   // Prints: 20 30 40 40
    }
    return 0;
}
```

### Common Pitfalls & Misconceptions
- **Forgetting `using namespace std;`**: Without it, bare `cin` and `cout` fail to compile — you must write `std::cin` and `std::cout`.
- **Portability of `<bits/stdc++.h>`**: GNU-specific. On MSVC or strict Clang setups, include exact standard headers (`<iostream>`, `<vector>`, `<algorithm>`, `<numeric>`, etc.).

---

## 2. Pairs (`<utility>`)

### Core Intuition & Why It Matters
A primitive variable like `int a = 2;` holds only **one** value. When you need to group **two related values** — such as coordinates `(x, y)` or a student's roll number and name `(7, "Asha")` — STL provides `pair`.

### Deep-Dive Breakdown
1. **Basic Declaration & Access**
   - Syntax: `pair<Type1, Type2> p = {val1, val2};` (types can match or differ).
   - Access via `p.first` and `p.second`.

2. **Nested Pairs (Storing 3+ Values)**
   ```text
   pair<int, pair<int, int>> p = {1, {3, 4}};

        p
   +----+------------+
   | 1  |  +---+---+ |
   |    |  | 3 | 4 | |
   |    |  +---+---+ |
   +----+------------+
    ^        ^   ^
    |        |   +-- p.second.second (4)
    |        +------ p.second.first  (3)
    +--------------- p.first         (1)
   ```
   Read chained accesses strictly left to right: `p.second` selects `{3, 4}`, then `.first` selects `3`.

3. **Array of Pairs**
   - `pair` is a first-class type, so `pair<int, int> arr[] = {{1, 2}, {2, 5}, {5, 1}};` works seamlessly (`arr[1].second` is `5`).

### Practical Examples
```cpp
void explainPair() {
    // 1. Simple pair (mixed types work too)
    pair<int, string> student = {7, "Asha"};
    cout << student.first << ' ' << student.second << '\n'; // 7 Asha

    // 2. Nested pair storing 3 integers
    pair<int, pair<int, int>> nested = {1, {3, 4}};
    cout << nested.first << ' '
         << nested.second.second << ' '
         << nested.second.first << '\n';                    // 1 4 3

    // 3. Array of pairs
    pair<int, int> arr[] = {{1, 2}, {2, 5}, {5, 1}};
    cout << arr[1].second << '\n';                          // 5
}
```

### Complexity & Pitfalls
- **Complexity:** `O(1)` time and `O(1)` auxiliary space to access `.first` / `.second` (printing a string field of length `L` takes `O(L)`).
- **Nested braces required:** For `pair<int, pair<int, int>>`, write `{1, {3, 4}}`, not `{1, 3, 4}`.

---

## 3. Vectors (`<vector>`)

### Core Intuition & Why It Matters
A standard C++ array (`int a[5]`) has a **fixed size**. A **`vector`** stores elements **contiguously in memory** like an array, while automatically resizing itself whenever you append more elements.

### Deep-Dive Breakdown
1. **Declaration & Appending (`push_back` vs `emplace_back`)**
   - `vector<int> v;` creates an empty vector `{}`.
   - `v.push_back(1);` appends `1` → `{1}`.
   - `v.emplace_back(2);` constructs `2` in place at the back → `{1, 2}` (often slightly faster for complex objects).
   - For `vector<pair<int, int>> vec;`: `vec.push_back({1, 2});` needs braces, whereas `vec.emplace_back(1, 2);` forwards arguments directly without braces.

2. **Constructors & Copying**
   - `vector<int> v(5, 100);` → `{100, 100, 100, 100, 100}`.
   - `vector<int> v(5);` → `{0, 0, 0, 0, 0}` *(standard C++ value-initializes `int` elements to `0`, even though the video loosely mentions "0 or garbage")*.
   - `vector<int> v2(v1);` creates an **independent copy** of `v1`.
   - Even after `vector<int> v(5);`, calling `v.push_back(1);` dynamically grows it to size `6`.

3. **Accessing Elements**
   - `v[i]`: Zero-indexed `O(1)` access with **no** bounds checking.
   - `v.at(i)`: Zero-indexed `O(1)` access **with** bounds checking (throws `std::out_of_range` if invalid).
   - `v.front()` / `v.back()`: First / last element (require non-empty vector).

4. **Iterators, Half-Open Ranges `[start, end)` & Binary Search Bounds**
   An **iterator** points to the memory address of an element. Because `vector` memory is contiguous, `it + 2` jumps two positions forward directly.

   ![STL half-open iterator range begin to end and lower_bound vs upper_bound on sorted vector](./assets/01_stl_iterators_and_bounds.svg)

   > [!IMPORTANT]
   > **Half-Open Range Rule `[start, end)`:** Almost every STL function (`sort`, `erase`, `find`, `count`, `reverse`, `max_element`) **includes** `start` and **excludes** `end`. Never dereference `.end()` — reading `*v.end()` is undefined behavior.

5. **Looping & `auto`**
   - **Explicit iterator:** `for (vector<int>::iterator it = v.begin(); it != v.end(); it++)`
   - **Short `auto` iterator:** `for (auto it = v.begin(); it != v.end(); it++)` (dereference with `*it`).
   - **Range-based loop:** `for (auto x : v)` — iterates over **values** directly (no `*`). Use `const auto& x : v` to avoid copying large elements like strings.

6. **Erasing, Inserting & Space Utilities**
   - **Erase single:** `v.erase(v.begin() + 1);` shifts later elements left.
   - **Erase range `[start, end)`:** On `{10, 20, 12, 23, 35}`, `v.erase(v.begin() + 2, v.begin() + 4);` removes indices `2` and `3` (`12`, `23`), leaving `{10, 20, 35}`.
   - **Insert single / copies / range:** `v.insert(v.begin(), 300);`, `v.insert(v.begin() + 1, 2, 10);`, `v.insert(v.begin(), copy.begin(), copy.end());`.
   - **`reserve(100)`**: Pre-allocates capacity without changing `size()`.
   - **`resize(100)`**: Changes actual `size()` to `100` (new `int` elements default to `0`).
   - **`clear()`**: Removes all elements (`size() == 0`, allocated capacity remains reusable).
   - **`swap(other)`**, **`pop_back()`**, **`size()`**, **`empty()`**.

### Practical Examples
```cpp
void explainVector() {
    vector<int> v;
    v.push_back(1);                                 // {1}
    v.emplace_back(2);                              // {1, 2}

    vector<pair<int, int>> vec;
    vec.push_back({1, 2});                          // Braces required
    vec.emplace_back(1, 2);                         // Constructed in place

    vector<int> nums = {10, 20, 12, 23, 35};
    nums.erase(nums.begin() + 2, nums.begin() + 4); // {10, 20, 35}

    vector<int> ins(2, 100);                        // {100, 100}
    ins.insert(ins.begin(), 300);                   // {300, 100, 100}
    ins.insert(ins.begin() + 1, 2, 10);             // {300, 10, 10, 100, 100}

    vector<int> copy(2, 50);                        // {50, 50}
    ins.insert(ins.begin(), copy.begin(), copy.end());
    // ins is now: {50, 50, 300, 10, 10, 100, 100}

    for (auto x : ins) cout << x << ' ';
    ins.pop_back();
    ins.clear();
    cout << '\n' << ins.empty() << '\n';            // 1 (true)
}
```

### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| `v[i]`, `v.at(i)`, `front()`, `back()` | `O(1)` | `O(1)` |
| `push_back()` / `emplace_back()` | Amortized `O(1)` (worst-case `O(N)` on reallocation) | `O(1)` amortized |
| `insert()` / `erase()` (front or middle) | `O(N)` | `O(1)` erase / possible reallocation on insert |
| Iteration (`begin()` to `end()`) | `O(N)` | `O(1)` |
| `swap()` (default allocator) | `O(1)` | `O(1)` |

### Common Pitfalls
- **Iterator invalidation:** Erasing invalidates iterators at and after the erased element; reallocation invalidates **all** iterators.
- **Confusing `auto x : v` with iterators:** `x` is a value, not an iterator (`*x` will not compile).
- **Calling `front()`/`back()`/`pop_back()` on an empty vector:** Always guard with `!v.empty()`.

---

## 4. List (`<list>`)

### Core Intuition & Why It Matters
A `list` is implemented internally as a **doubly linked list** (each element sits in its own node linked to the previous and next nodes). It provides `O(1)` insertions and deletions at the front (`push_front`, `emplace_front`) or at any **already-known** iterator, without shifting elements. *(Correction note: around `31:19` in the video, Striver casually compares `vector` to a singly linked list — in reality, `vector` is a **contiguous dynamic array**, while `list` is a **doubly linked list**.)*

### Practical Examples & Key Notes
```cpp
void explainList() {
    list<int> ls;
    ls.push_back(2);        // {2}
    ls.emplace_back(4);     // {2, 4}
    ls.push_front(5);       // {5, 2, 4}
    ls.emplace_front(1);    // {1, 5, 2, 4}
    ls.sort();              // NOTE: Use member .sort(), NOT std::sort()!
}
```
- **Complexity:** `O(1)` for `push_front`/`push_back` and insert/erase at a known iterator; `O(N)` to locate a position by traversal.
- **No random indexing & no `std::sort()`:** Because `list` iterators are **bidirectional** (not random-access), `ls[i]` and `sort(ls.begin(), ls.end())` fail to compile — use `ls.sort()`.

---

## 5. Deque (`<deque>`)

### Core Intuition & Why It Matters
A **`deque`** ("double-ended queue") supports `O(1)` insertion and removal at **both** the front and the back **plus** `O(1)` random-access indexing (`dq[i]`). It is a staple for sliding-window maximum / monotonic deque problems.

### Practical Examples
```cpp
void explainDeque() {
    deque<int> dq;
    dq.push_back(1);        // {1}
    dq.emplace_back(2);     // {1, 2}
    dq.push_front(4);       // {4, 1, 2}
    dq.emplace_front(3);    // {3, 4, 1, 2}

    dq.pop_back();          // {3, 4, 1}
    dq.pop_front();         // {4, 1}

    cout << dq.back() << ' ' << dq.front() << '\n'; // 1 4
}
```
- **Complexity:** `O(1)` for `push_front`, `push_back`, `pop_front`, `pop_back`, `front()`, `back()`, and `dq[i]`.

---

## 6. String (`<string>`)

### Core Intuition & Why It Matters
*(Added from blog)* A `std::string` stores a mutable sequence of characters. Single quotes (`'A'`) denote a single `char`; double quotes (`"Asha"`) denote a string literal.

```cpp
string name = "Asha";
cout << name[0] << ' ' << name.size() << '\n'; // A 4
name.push_back('!');                           // "Asha!" (amortized O(1))
name.pop_back();                               // "Asha"  (O(1))
```
- **Complexity:** `O(1)` indexed read, `O(1)` amortized `push_back()`, `O(N)` when copying/slicing/concatenating (`s = s + 'a'` copies `s` — prefer `s += 'a'` or `s.push_back('a')` inside loops!).

---

## 7. Stack (`<stack>`)

### Core Intuition & Why It Matters
A **stack** enforces **LIFO — Last In, First Out**, like a pile of plates: the last item pushed is always the first item accessed and removed.

```text
push(1), push(2), push(3), push(3), emplace(5)
     |  5  |  <-- top() returns 5  |  pop() removes 5 (returns void!)
     |  3  |
     |  3  |
     |  2  |
     |  1  |
     +-----+
```

### Practical Examples & Pitfalls
```cpp
void explainStack() {
    stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);
    st.push(3);
    st.emplace(5);              // top is 5

    cout << st.top() << '\n';   // 5 (still on stack)
    st.pop();                   // removes 5
    cout << st.top() << '\n';   // 3
    cout << st.size() << '\n';  // 4
    cout << st.empty() << '\n'; // 0 (false)
}
```
- **Complexity:** `O(1)` for `push`, `emplace`, `pop`, `top`, `size`, `empty`, `swap`.
- **Pitfalls:** `st.pop()` returns **`void`** (read `st.top()` first); indexing (`st[0]`) is **disallowed**; always check `!st.empty()` before `top()`/`pop()`.

---

## 8. Queue (`<queue>`)

### Core Intuition & Why It Matters
A **queue** enforces **FIFO — First In, First Out**, like a ticket counter line: items join at the back and leave from the front.

```text
push(1), push(2), emplace(4)
Front (leaves first)          Back (joins here)
   [ 1 ] -> [ 2 ] -> [ 4 ]
     ^                 ^
  front()            back()
  pop() removes 1
```

### Practical Examples
```cpp
void explainQueue() {
    queue<int> q;
    q.push(1);                  // {1}
    q.push(2);                  // {1, 2}
    q.emplace(4);               // {1, 2, 4}

    q.back() += 5;              // Modifies last element: {1, 2, 9}
    cout << q.back() << '\n';   // 9
    cout << q.front() << '\n';  // 1 (not deleted)

    q.pop();                    // Removes 1 -> {2, 9}
    cout << q.front() << '\n';  // 2
}
```
- **Complexity:** `O(1)` for `push`, `emplace`, `pop`, `front`, `back`, `size`, `empty`, `swap`.

---

## 9. Priority Queue (`<queue>`) — Max-Heap & Min-Heap

### Core Intuition & Why It Matters
A `priority_queue` serves elements by **priority**, not arrival order. Internally it maintains a **binary heap** (tree structure stored inside a contiguous `vector<T>`). Only the **top** element is guaranteed to be the extreme value — the remaining elements are **not** fully sorted.

### Practical Examples
```cpp
void explainPQ() {
    // Max-Heap (default: largest element on top)
    priority_queue<int> maxPQ;
    for (int v : {5, 2, 8, 10}) maxPQ.push(v);
    cout << maxPQ.top() << '\n'; // 10
    maxPQ.pop();                 // removes 10
    cout << maxPQ.top() << '\n'; // 8

    // Min-Heap (smallest element on top)
    priority_queue<int, vector<int>, greater<int>> minPQ;
    for (int v : {5, 2, 8, 10}) minPQ.push(v);
    cout << minPQ.top() << '\n'; // 2
}
```
- **Complexity:** `top()`, `size()`, `empty()` take `O(1)`; `pop()` takes `O(log N)`; `push()` / `emplace()` take **amortized `O(log N)`** with the default `vector` backing (occasional reallocation can temporarily take `O(N)` time/space).

---

## 10. Set (`<set>`)

### Core Intuition & Why It Matters
A **`set`** enforces exactly **two invariants**:
1. **Sorted:** Elements are automatically maintained in ascending order (by default).
2. **Unique:** Duplicate insertions are ignored.

Internally it is a **balanced binary search tree** (typically a Red-Black Tree), so insertions, lookups, and deletions all run in `O(log N)`. Think of a sorted attendance sheet that ignores duplicate names.

### Deep-Dive Breakdown
- **`find(val)`**: Returns an iterator to `val`, or `st.end()` if missing.
- **`erase()`**:
  - By value: `st.erase(5);` → `O(log N)`.
  - By iterator: `st.erase(it);` → amortized `O(1)`.
  - By range `[first, last)`: `st.erase(it1, it2);` deletes from `it1` (included) up to `it2` (excluded).
- **`count(val)`**: Returns `1` if present, else `0`.
- **`lower_bound(val)` / `upper_bound(val)`**: Member functions running in **`O(log N)`** (first element `>= val` / strictly `> val`).
- **`begin()`, `end()`, `rbegin()`, `rend()`, `size()`, `empty()`, `swap()`**: Work just like `vector` (except iterators are **bidirectional**, not random-access).

### Practical Examples
```cpp
void explainSet() {
    set<int> st;
    st.insert(1);  // {1}
    st.emplace(2); // {1, 2}
    st.insert(2);  // {1, 2} (duplicate ignored)
    st.insert(4);  // {1, 2, 4}
    st.insert(3);  // {1, 2, 3, 4}
    st.insert(5);  // {1, 2, 3, 4, 5}

    auto it = st.find(3);
    if (it != st.end()) cout << *it << '\n'; // 3

    auto missing = st.find(6);               // equals st.end()
    st.erase(5);                             // {1, 2, 3, 4}, O(log N)

    int cnt = st.count(1);                   // 1

    // Erase by iterator
    auto it3 = st.find(3);
    if (it3 != st.end()) st.erase(it3);      // {1, 2, 4}, amortized O(1)

    // Erase by range [first, last)
    st.insert(3);
    st.insert(5);                            // {1, 2, 3, 4, 5}
    auto it1 = st.find(2);
    auto it4 = st.find(4);
    st.erase(it1, it4);                      // deletes 2 and 3 -> {1, 4, 5}

    auto lb = st.lower_bound(2);             // points to 4
    auto ub = st.upper_bound(4);             // points to 5
}
```

### Common Pitfalls
- **Expecting `st.erase(it1, it2)` to delete `it2`:** Ranges are `[first, last)` — `it2` is preserved.
- **Dereferencing `st.end()`:** Always check `if (it != st.end())` before reading `*it`.
- **Calling free `std::lower_bound(st.begin(), st.end(), x)`:** On a `set`, the free function degrades to `O(N)`! Always call the member function **`st.lower_bound(x)`** for `O(log N)`.

---

## 11. Multiset (`<set>`)

### Core Intuition & Why It Matters
A `multiset` keeps elements **sorted**, just like `set`, while **allowing duplicates**.

```text
ms = {1, 1, 1}
ms.erase(1)           -> {}        (erases ALL occurrences: O(log N + K))
ms.erase(ms.find(1))  -> {1, 1}    (erases ONE occurrence: O(log N) find + O(1)* erase)
```

### Practical Examples
```cpp
void explainMultiSet() {
    multiset<int> ms = {1, 1, 1};
    int cnt = ms.count(1);          // 3, O(log N + K)

    // Remove ONLY one copy (guard against end()!)
    auto it = ms.find(1);
    if (it != ms.end()) ms.erase(it); // {1, 1}

    // Remove ALL remaining copies
    ms.erase(1);                      // {}
}
```

> [!WARNING]
> **Bidirectional Iterator Trap (`set`, `multiset`, `map`, `multimap`):** Tree-based container iterators do **not** support `+ k` pointer arithmetic (even though the lecture sketches `ms.find(1) + 2` conceptually).
> ```diff
> - ms.erase(ms.find(1), ms.find(1) + 2);        // Compile error! Not random-access
> + ms.erase(ms.find(1), next(ms.find(1), 2));   // Valid: advances iterator 2 steps
> ```
> Also guard against advancing past `ms.end()` if fewer than 2 copies exist!

---

## 12. Unordered Set (`<unordered_set>`)

### Core Intuition & Why It Matters
An `unordered_set` keeps **unique** values inside a **hash table** (buckets), dropping sorted order in exchange for **`O(1)` average** insert, find, and erase (worst-case `O(N)` on hash collisions).

```cpp
unordered_set<int> seen;
seen.insert(7);
cout << seen.count(7) << '\n'; // 1 (present) or 0 (absent)
seen.erase(7);
// Traversal order is unspecified; lower_bound() / upper_bound() do NOT exist.
```

---

## 13. Map (`<map>`)

### Core Intuition & Why It Matters
A `map` stores unique **keys** paired with **values** (`{key, value}`), automatically sorted by **key**. Analogy: multiple students can share the name `"raj"`, but each student has a unique **roll number** (key) mapped to their name (value).

```text
Insertions: (1, 2), (3, 1), (2, 4)

Stored sorted by key (bidirectional iterators — use ++it, NOT it + 1!):
+--------+--------+--------+
| {1, 2} | {2, 4} | {3, 1} |
+--------+--------+--------+
   ^        ^        ^
   it     ++it     next(it, 2)
```

> [!IMPORTANT]
> **`mpp[missing]` Silently Mutates the Map!** Reading `cout << mpp[12];` does **not** just return `0` — it **inserts `{12, 0}`** into `mpp` and increases `mpp.size()`. Always use `mpp.find(key)` for read-only existence checks.

### Practical Examples
```cpp
void explainMap() {
    map<int, int> mpp;
    map<pair<int, int>, int> mppPair;

    mpp[1] = 2;              // key 1 -> value 2 (overwrites if present)
    mpp.emplace(3, 1);       // key 3 -> value 1 (keeps existing if key exists)
    mpp.insert({2, 4});      // key 2 -> value 4 (keeps existing if key exists)
    mppPair[{2, 3}] = 10;

    // Printed sorted by key: (1, 2), (2, 4), (3, 1)
    for (auto it : mpp) {
        cout << it.first << ' ' << it.second << '\n';
    }

    auto it = mpp.find(3);
    if (it != mpp.end()) {
        cout << it->second << '\n'; // 1 (same as (*it).second)
    }

    auto lb = mpp.lower_bound(2);   // O(log N)
    auto ub = mpp.upper_bound(3);   // equals mpp.end()
}
```
- **Complexity:** `O(log N)` for insert, find, erase, bounds; `O(1)` for `size()`, `empty()`.
- **Sorts by key, never value.** Both key and value can be any type (e.g., `pair<int, int>`).

---

## 14. Multimap & Unordered Map

### 14.1 `multimap` (`<map>`)
- Same as `map`, except **duplicate keys are allowed** (still sorted by key).
- `mpp[key]` is **unavailable** because a key can map to multiple values.
- Use **`equal_range(key)`** to iterate over all entries sharing a key:
```cpp
multimap<int, string> clubs = {{7, "Asha"}, {7, "Ravi"}, {9, "Mira"}};
auto group = clubs.equal_range(7);
for (auto pos = group.first; pos != group.second; ++pos) {
    cout << pos->second << ' '; // Asha Ravi
}
```
- **Complexity:** `O(log N)` to locate range, `+ O(K)` to visit `K` matching entries.

### 14.2 `unordered_map` (`<unordered_map>`)
- Hash-table counterpart of `map`: **unique keys**, **unspecified order**.
- Staple for **frequency counting**:
```cpp
unordered_map<int, int> freq;
for (int score : {40, 20, 40, 30}) {
    ++freq[score];
}
cout << freq[40] << '\n'; // 2
```
- **Complexity:** `O(1)` average per insert/lookup/erase, **`O(N)` worst case** on hash collisions (consider `map` or custom hash on adversarial CP tests). No `lower_bound` / `upper_bound`, and `pair<int, int>` has no built-in `std::hash`!

---

## 15. STL Algorithms & Helpers

### 15.1 `sort()` (`<algorithm>`)
Sorts `[start, end)` in `O(N log N)` comparisons (`O(log N)` typical stack space).
```cpp
sort(a, a + n);                          // Ascending array
sort(v.begin(), v.end());                // Ascending vector
sort(a + 2, a + 4);                      // Subarray indices [2, 4)
sort(a, a + n, greater<int>());          // Descending
// For std::list, use member ls.sort() instead!
```

### 15.2 Custom Comparator (`comp`)
Given `pair<int, int> a[] = {{1, 2}, {2, 1}, {4, 1}};`, sort by:
1. `second` **ascending**.
2. Tie-break: `first` **descending** → expected `{{4, 1}, {2, 1}, {1, 2}}`.

**Mental model:** Ignore the whole array. Assume `p1` currently appears **before** `p2`. Return `true` if they are already in the right order, `false` if they must be swapped.

```cpp
bool comp(pair<int, int> p1, pair<int, int> p2) {
    if (p1.second < p2.second) return true;
    if (p1.second > p2.second) return false;
    return p1.first > p2.first; // Strict '>' (equal elements MUST return false!)
}
sort(a, a + n, comp);
```

> [!IMPORTANT]
> **Strict Weak Ordering Rule:** A comparator **must return `false` for equal elements**. Writing `<=` or `>=` causes undefined behavior (and crashes in `std::sort` on large inputs).

### 15.3 `find()`, `count()`, `accumulate()`, `min_element()`, `max_element()`
*(Expanded from blog)* All run in `O(N)` time and `O(1)` auxiliary space on integers.
```cpp
vector<int> values = {2, 4, 4, 8};
auto pos = find(values.begin(), values.end(), 4);
if (pos != values.end()) cout << pos - values.begin() << '\n'; // Index 1

cout << count(values.begin(), values.end(), 4) << '\n';        // 2
cout << accumulate(values.begin(), values.end(), 0LL) << '\n'; // 18 (<numeric>; 0LL prevents int overflow!)

int maxi = *max_element(values.begin(), values.end());         // 8 (check !empty() first!)
int mini = *min_element(values.begin(), values.end());         // 2
```

### 15.4 `binary_search()`, `lower_bound()`, `upper_bound()` (`O(log N)`)
*(Added from blog)* Require a **sorted** range (see SVG diagram in `§3`):
```cpp
vector<int> values = {2, 4, 4, 8};
bool exists = binary_search(values.begin(), values.end(), 4); // true
auto first  = lower_bound(values.begin(), values.end(), 4);   // idx 1 (first >= 4)
auto after  = upper_bound(values.begin(), values.end(), 4);   // idx 3 (first > 4)
cout << (after - first) << '\n';                              // 2 copies of 4
```

### 15.5 `reverse()` & `next_permutation()`
- `reverse(v.begin(), v.end());` flips elements in `O(N)` time, `O(1)` space.
- `next_permutation(s.begin(), s.end())` advances to the next lexicographical ordering (`O(N)` worst case per call, `O(1)` space). After the final descending permutation (e.g., `"321"`), it **wraps the container back to the sorted ascending permutation (`"123"`)** and returns `false` *(clarifying the video's informal "goes to null" wording)*.
```cpp
string s = "231";
sort(s.begin(), s.end()); // ALWAYS sort first to emit all 3! = 6 permutations
do {
    cout << s << '\n';
} while (next_permutation(s.begin(), s.end()));
```

### 15.6 `unique()` & `remove()` — Erase-Remove Idiom
*(Added from blog)* Neither function changes `vector::size()` — both compact kept elements to the front and return `newEnd`, which you pass to `erase()`.
```cpp
vector<int> scores = {40, 20, 40, 30, 20};
sort(scores.begin(), scores.end());                      // {20, 20, 30, 40, 40}
auto newEnd = unique(scores.begin(), scores.end());
scores.erase(newEnd, scores.end());                      // {20, 30, 40}

// Remove every occurrence of a specific value:
scores.erase(remove(scores.begin(), scores.end(), 30), scores.end()); // {20, 40}
```

### 15.7 `fill()`, `iota()`, `partial_sum()`
*(Added from blog)* All run in `O(N)` time (`<numeric>` for `iota` and `partial_sum`).
```cpp
vector<int> v(4);
fill(v.begin(), v.end(), 7);                 // {7, 7, 7, 7}
iota(v.begin(), v.end(), 1);                 // {1, 2, 3, 4}

vector<int> prefix(v.size());
partial_sum(v.begin(), v.end(), prefix.begin()); // {1, 3, 6, 10}
```

### 15.8 `__builtin_popcount()` & `__builtin_popcountll()`
Counts set bits (`1`s) in binary (GCC/Clang built-in).
```cpp
int cnt    = __builtin_popcount(7);                  // 111 -> 3
int cnt2   = __builtin_popcount(6);                  // 110 -> 2
int cntBig = __builtin_popcountll(165786578687LL);   // ALWAYS use 'll' for long long!
```

### 15.9 `gcd()`, `lcm()` (C++17) & `pow()` Caution
*(Added from blog)*
- `gcd(12, 18)` → `6` (`O(log min(a, b))`, `<numeric>`).
- `lcm(12, 18)` → `36` (watch for integer overflow).
- `pow(2.0, 3.0)` → `8.0` (**floating-point**! For exact integer squares/cubes, use `1LL * x * x` instead).

### 15.10 `transform()` & `for_each()`
*(Added from blog)* Both run in `O(N)` time (`transform` writes mapped results into a destination range; `for_each` executes a side-effect callback per item).
```cpp
vector<int> marks = {20, 30, 40}, doubled(marks.size());
transform(marks.begin(), marks.end(), doubled.begin(), [](int m) { return 2 * m; });
for_each(doubled.begin(), doubled.end(), [](int m) { cout << m << ' '; }); // 40 60 80
```

---

## Overall Complexity Comparison

| Container / Algorithm | Ordering | Duplicates | Insert / Erase / Find | Key Note |
|---|---|---|---|---|
| `vector` | Insertion | Yes | `O(1)*` back, `O(N)` mid | Contiguous; supports `[i]` & `std::sort` |
| `list` | Insertion | Yes | `O(1)` at known iter, `O(N)` search | Doubly linked; use `ls.sort()`, no `[i]` |
| `deque` | Insertion | Yes | `O(1)` both ends, `O(1)` `[i]` | Ideal for monotonic deque / sliding window |
| `stack` / `queue` | LIFO / FIFO | Yes | `O(1)` push/pop/peek | `pop()` returns `void`; no indexing |
| `priority_queue` | Heap (top max/min) | Yes | `O(log N)*` push, `O(log N)` pop, `O(1)` top | `greater<int>` for min-heap |
| `set` | Sorted | No | `O(log N)` | Use member `st.lower_bound()` |
| `multiset` | Sorted | Yes | `O(log N)` find, `O(log N + K)` erase(val) | `erase(it)` removes 1 copy; `erase(val)` removes all |
| `unordered_set` | Randomized | No | Avg `O(1)`, Worst `O(N)` | No `lower_bound` / `upper_bound` |
| `map` | Sorted by key | Unique keys | `O(log N)` | `mpp[missing]` inserts `{key, 0}`! |
| `multimap` | Sorted by key | Dup keys | `O(log N)` (+ `O(K)` range) | No `mpp[key]`; use `equal_range(key)` |
| `unordered_map` | Randomized | Unique keys | Avg `O(1)`, Worst `O(N)` | No bounds; no default hash for `pair` |
| `sort()` | N/A | N/A | `O(N log N)` | Comparator must return `false` on equality |
| `binary_search` / bounds | Sorted required | N/A | `O(log N)` | `upper_bound - lower_bound` = frequency |
| `find` / `count` / `reverse` / `accumulate` | N/A | N/A | `O(N)` | Pass `0LL` to `accumulate` to prevent overflow |

*\*Amortized.*

---

## Common Pitfalls & Edge Cases

- **Half-open ranges `[start, end)`:** Always exclude the end iterator across `sort`, `erase`, `find`, `max_element`, and `next_permutation`.
- **Dereferencing `.end()`:** Check `it != container.end()` after `find()`, `lower_bound()`, `upper_bound()`, and before `*max_element()` on possibly empty ranges.
- **`multiset::erase(val)` vs `erase(it)`:** Passing a value wipes **all** copies; pass an iterator to remove one copy.
- **Bidirectional iterators (`set`, `multiset`, `map`, `list`):** Never write `it + 2` — use `next(it, 2)` or `++it`.
- **`map[missing]` mutation:** Silently creates a default-valued entry; prefer `find()`.
- **Custom comparator `<=` / `>=`:** Violates strict weak ordering and causes undefined behavior; always compare strictly (`<` or `>`).
- **`__builtin_popcount` truncation:** Use `__builtin_popcountll` for 64-bit `long long` values.
- **`next_permutation` without `sort()`:** Misses earlier dictionary permutations (always sort first for all `N!`).
- **Forgetting `erase()` after `unique()` / `remove()`:** Leaves trailing garbage elements at the back of the vector.

---

## Quick Revision Summary

- **Four STL Pillars:** Containers (storage), Iterators (positions, `[begin, end)`), Algorithms (`sort`, `lower_bound`, `next_permutation`), Functions/Comparators.
- **Ordered vs Unordered:** Use `set`/`map` for sorted order, bounds, and guaranteed `O(log N)`; use `unordered_set`/`unordered_map` for `O(1)` average lookup when order isn't needed.
- **Heap Quick Syntax:** `priority_queue<int>` = max-heap; `priority_queue<int, vector<int>, greater<int>>` = min-heap.
- **Frequency Counting in Sorted Vector:** `upper_bound - lower_bound` in `O(log N)`.
- **Deduplicating Vector:** `sort` → `unique` → `erase`.

### Self-Test Q&As

<details>
<summary><b>Q1:</b> On <code>multiset&lt;int&gt; ms = {1, 1, 1, 2};</code>, what differs between <code>ms.erase(1);</code> and <code>ms.erase(ms.find(1));</code>?</summary>

- `ms.erase(1);` deletes **all** copies of `1` (`O(log N + K)`), leaving `{2}`.
- `ms.erase(ms.find(1));` deletes only **one** copy, leaving `{1, 1, 2}`.
</details>

<details>
<summary><b>Q2:</b> Why do <code>lower_bound()</code> and <code>upper_bound()</code> not exist on <code>unordered_set</code>, and why should you call <code>st.lower_bound(x)</code> on a <code>set</code>?</summary>

Hash tables are unsorted, so bounds cannot be binary-searched. On a sorted `set`, the member function `st.lower_bound(x)` walks the balanced BST in `O(log N)`, whereas free `std::lower_bound(st.begin(), st.end(), x)` degrades to `O(N)` because `set` iterators are not random-access.
</details>

<details>
<summary><b>Q3:</b> What happens to <code>mpp.size()</code> if you run <code>cout &lt;&lt; mpp[99];</code> when key <code>99</code> is absent from <code>map&lt;int, int&gt; mpp</code>?</summary>

It **increases by 1** — `operator[]` silently inserts `{99, 0}` into the map and returns `0`. Use `mpp.find(99)` for a non-mutating check.
</details>

<details>
<summary><b>Q4:</b> What does <code>next_permutation(s.begin(), s.end())</code> leave inside <code>s</code> when <code>s == "321"</code>?</summary>

It **wraps `s` back to `"123"`** (the first lexicographical permutation) and returns `false` — terminating the `do-while` loop.
</details>
