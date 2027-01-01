# C++ STL for Beginners

> **Sources:** [Watch on YouTube](https://youtu.be/RRVYpIET_RU) | [Read Article](https://takeuforward.org/blogs/data-structure-and-algorithm/programming-fundamentals/c-stl-for-beginners?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Basics | **Module:** 1.06 Standard Libraries & Collections | **Type:** Concept  
> **Key Topics:** `cpp-stl`, `containers`, `iterators`, `pairs`, `vectors`, `list`, `deque`, `stack`, `queue`, `priority-queue`, `set`

---

## Part 1: 00:00:00 - 00:40:00

### 1. Introduction to C++ STL & Program Skeleton

#### Core Intuition & Why It Matters
The **C++ Standard Template Library (STL)** is a pre-built, minimized compilation of commonly used **algorithms**, **containers**, **iterators**, and **functions**. Instead of writing hundreds of lines of boilerplate code from scratch every time you need a dynamic array, a heap, a set, or a sorting routine, STL gives you ready-made, thoroughly tested, and highly optimized building blocks.

Think of the same four quiz scores: `40, 20, 40, 30`. Sorting them (`20, 30, 40, 40`), finding distinct scores (`20, 30, 40`), and counting frequencies (`20 -> 1`, `30 -> 1`, `40 -> 2`) all operate on the exact same input but need different tools. STL provides `vector`, `sort`, `set`, and `map` to solve each task cleanly. The word **template** explains why a single container works across different data types (e.g., `vector<int>` for integers, `vector<string>` for strings).

#### Deep-Dive Breakdown
1. **The C++ Code Skeleton**
   - **`#include <bits/stdc++.h>`**: In C++, individual library headers must be included separately (e.g., `#include <math.h>` for math functions, `#include <string.h>` for string functions, `#include <iostream>` for `cout`, `#include <vector>` for `vector`, `#include <algorithm>` for `sort`). Including `<bits/stdc++.h>` is a GCC/GNU shortcut popular in competitive programming that brings virtually all standard library headers in a single line.
   - **`using namespace std;`**: Standard library identifiers live inside the `std` namespace (`std::cin`, `std::cout`, `std::vector`, `std::sort`). Writing `using namespace std;` lets you omit the `std::` prefix throughout your program.
   - **`int main()`**: The entry point where program execution starts and returns `0` to signal successful completion.

2. **Quick Refresher on Functions**
   - **`void` Functions**: Perform an action (like printing) and **do not return** any value.
   - **Return-Type Functions**: Specify a data type (`int`, `double`, `char`, etc.) and **return** a computed value back to the caller.

3. **The Four Pillars of C++ STL**
   ```
   +-------------------------------------------------------+
   |              C++ Standard Template Library            |
   +-------------+-------------+-------------+-------------+
   | Algorithms  | Containers  |  Functions  |  Iterators  |
   +-------------+-------------+-------------+-------------+
   | sort(),     | vector,     | comparators | .begin(),   |
   | find(),     | list, deque,| (functors), | .end(),     |
   | count(),    | stack,      | greater<T>  | .rbegin(),  |
   | reverse()   | queue, set  |             | .rend()     |
   +-------------+-------------+-------------+-------------+
   ```
   In this lecture, **Containers** and **Iterators** are taught together first, followed by Algorithms and Functions.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

// Void function: prints to stdout, returns nothing
void printName() {
    cout << "raj\n";
}

// Return-type function: returns the sum of two integers
int sum(int a, int b) {
    return a + b;
}

int main() {
    printName();                // Prints: raj
    int s = sum(1, 5);          // s receives 6
    cout << s << '\n';          // Prints: 6

    // Minimal STL example: container + iterator + algorithm
    vector<int> scores = {40, 20, 40, 30};
    sort(scores.begin(), scores.end());
    for (int score : scores) {
        cout << score << ' ';   // Prints: 20 30 40 40
    }
    return 0;
}
```

#### Common Pitfalls & Misconceptions
- **Forgetting `using namespace std;`**: Without it, bare `cin` and `cout` fail to compile — you must write `std::cin` and `std::cout` every time.
- **Portability of `<bits/stdc++.h>`**: This header is GNU-specific (commonly used in GNU C++17 competitive programming judges). On non-GNU compilers (like MSVC or strict Clang setups), include the exact standard headers individually (`<iostream>`, `<vector>`, `<algorithm>`, etc.).

---

### 2. Pairs (`<utility>`)

#### Core Intuition & Why It Matters
Normal primitive variables like `int a = 2;` can hold only **one** value at a time. When you want to group **two related values** together — such as a coordinate `(x, y)` or a student's roll number and name `(7, "Asha")` — STL gives you `pair`, which lives inside the `<utility>` library.

#### Deep-Dive Breakdown
1. **Basic Declaration & Access**
   - Syntax: `pair<Type1, Type2> p = {val1, val2};`
   - Both types can be identical (`pair<int, int>`) or different (`pair<int, string>`).
   - Access the first element using `p.first` and the second using `p.second`.

2. **Nested Pairs (Storing 3+ Values)**
   - Since a `pair` can hold any data type, you can place a `pair` *inside* another `pair` to group 3, 4, or more values.
   ```
   pair<int, pair<int, int>> p = {1, {3, 4}};

        p
   +----+------------+
   | 1  |  +---+---+ |
   |    |  | 3 | 4 | |
   |    |  +---+---+ |
   +----+------------+
    ^        ^   ^
    |        |   |
    |        |   +-- p.second.second (4)
    |        +------ p.second.first  (3)
    +--------------- p.first         (1)
   ```
   Read chained accesses strictly left to right. For `p = {1, {3, 4}}`, `p.second` selects `{3, 4}`, and `.first` selects `3`.

3. **Array of Pairs**
   - Just like `int arr[]`, `char arr[]`, or `string arr[]`, a `pair` acts as a data type itself, so you can declare an array of pairs: `pair<int, int> arr[] = {{1, 2}, {2, 5}, {5, 1}};`.
   - `arr[1]` refers to `{2, 5}`, and `arr[1].second` accesses `5`.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainPair() {
    // 1. Simple pair
    pair<int, int> p = {1, 3};
    cout << p.first << " " << p.second << '\n'; // Output: 1 3

    // 2. Nested pair storing 3 integers
    pair<int, pair<int, int>> nested = {1, {3, 4}};
    cout << nested.first << " "
         << nested.second.second << " "
         << nested.second.first << '\n';        // Output: 1 4 3

    // 3. Array of pairs
    pair<int, int> arr[] = {{1, 2}, {2, 5}, {5, 1}};
    cout << arr[1].second << '\n';              // Output: 5
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| Access `.first` / `.second` | `O(1)` | `O(1)` |
| Printing a string field of length `L` | `O(L)` | `O(1)` |

#### Common Pitfalls & Misconceptions
- **Forgetting nested curly braces**: For `pair<int, pair<int, int>>`, you must write `{1, {3, 4}}`, not `{1, 3, 4}`.
- **Thinking `pair` can only store `int`s**: Both slots can hold any type — `double`, `char`, `string`, another `pair`, or even a `vector`.

---

### 3. Vectors (`<vector>`)

#### Core Intuition & Why It Matters
A standard C++ array (`int a[5]`) has a **fixed size** chosen at declaration; once it is full, you cannot grow it to store a 6th element. A **vector** is a **dynamic container** that stores elements contiguously in memory just like an array, while automatically resizing itself whenever you add more elements.

#### Deep-Dive Breakdown
1. **Declaration & Appending (`push_back` vs `emplace_back`)**
   - `vector<int> v;` creates an **empty** container `{}`.
   - `v.push_back(1);` appends `1` to the back -> `{1}`.
   - `v.emplace_back(2);` dynamically increases size and constructs `2` in-place at the back -> `{1, 2}`. Generally, `emplace_back` is faster than `push_back`.
   - **Vector of Pairs**: `vector<pair<int, int>> vec;`
     - `vec.push_back({1, 2});` requires curly braces to construct the temporary pair.
     - `vec.emplace_back(1, 2);` automatically assumes the arguments represent a pair and constructs it without extra braces.

2. **Pre-filled Constructors & Copying**
   - `vector<int> v(5, 100);` creates `{100, 100, 100, 100, 100}` (5 instances of `100`).
   - `vector<int> v(5);` creates a size-5 vector initialized with `0` or garbage value depending on the compiler (in standard C++, value-initialized to `0`).
   - `vector<int> v1(5, 20);` -> `{20, 20, 20, 20, 20}`.
   - `vector<int> v2(v1);` creates an **independent copy** of `v1` in `v2`.
   - Even after declaring `vector<int> v(5);`, you can still call `v.push_back(1);` and the vector dynamically expands to size `6`.

3. **Accessing Elements**
   - `v[i]`: Zero-indexed bracket access (`O(1)`). Does **not** perform bounds checking.
   - `v.at(i)`: Zero-indexed access with bounds checking (throws an exception if invalid). Rarely used in competitive programming compared to `v[i]`.
   - `v.front()`: First element.
   - `v.back()`: Last element.

4. **Iterators & Memory Layout**
   An **iterator** points directly to the **memory address** of an element in a container (not the value itself). Since vector elements occupy contiguous memory locations, incrementing an iterator shifts it to the adjacent element's memory address.
   ```
   Vector v = {10, 20, 30, 40}  (contiguous memory)

     [before 10]   [  10  ]   [  20  ]   [  30  ]   [  40  ]   [after 40]
          ^           ^                                ^           ^
          |           |                                |           |
       v.rend()   v.begin()                        v.rbegin()   v.end()
      (rev end)   (start)                         (rev start)   (past end)

   Normal iterator (it++):     moves LEFT  -> RIGHT
   Reverse iterator (it++):    moves RIGHT -> LEFT
   ```
   - `v.begin()`: Points to the memory address of the **first** element.
   - `v.end()`: Points to the memory address **just after the last** element (NOT the last element itself). Decrementing it (`it--`) lands on the last element.
   - `v.rbegin()` (rarely used): Reverse begin — points to the **last** element; `it++` moves backwards to the previous element.
   - `v.rend()` (rarely used): Reverse end — points **just before the first** element.
   - Dereferencing with `*it` reads the value stored at that memory address.
   - `it + 2` jumps directly two positions forward.

5. **Looping & The `auto` Keyword**
   Instead of writing the verbose type `vector<int>::iterator it = v.begin();`, C++ lets you write `auto` so the compiler automatically deduces the type from the initializer (e.g., `auto a = 5;` deduces `int`, `auto a = "raj";` deduces string literal `const char*`).
   - **Explicit iterator loop**: `for (vector<int>::iterator it = v.begin(); it != v.end(); it++)`
   - **Short `auto` iterator loop**: `for (auto it = v.begin(); it != v.end(); it++)`
   - **Range-based for-each loop**: `for (auto it : v)` — iterates directly over **values** (not iterators!), so you print `it` instead of `*it`.

6. **Erasing, Inserting & Utility Functions**
   STL ranges always follow the half-open convention **`[start, end)`** — `start` is **included**, `end` is **excluded** (just past the last element to affect).
   - **Erase single element**: `v.erase(v.begin() + 1);` removes element at index `1` and shifts remaining elements left.
   - **Erase a range `[start, end)`**: On `{10, 20, 12, 23, 35}`, `v.erase(v.begin() + 2, v.begin() + 4);` deletes `12` (index 2) and `23` (index 3), leaving `{10, 20, 35}`.
   - **Insert single element**: `v.insert(v.begin(), 300);` inserts `300` at the beginning.
   - **Insert multiple copies**: `v.insert(v.begin() + 1, 2, 10);` inserts **two** copies of `10` starting at index `1`.
   - **Insert another vector's range**: `v.insert(v.begin(), copy.begin(), copy.end());` inserts all elements of `copy` at the beginning of `v`.
   - **Other vector functions**:
     - `v.size()`: Returns the number of elements currently stored.
     - `v.pop_back()`: Removes the last element.
     - `v1.swap(v2)`: Swaps the entire contents of `v1` and `v2`.
     - `v.clear()`: Erases all elements (size becomes `0`, allocated capacity remains).
     - `v.empty()`: Returns `true` (`1`) if size is `0`, `false` (`0`) if at least one element exists.
     - `v.reserve(100)`: Pre-allocates capacity without changing `size()`.
     - `v.resize(100)`: Changes actual `size()` to `100` (default-filling new `int` slots with `0`).

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainVector() {
    // 1. Creation & appending
    vector<int> v;
    v.push_back(1);         // {1}
    v.emplace_back(2);      // {1, 2}

    // 2. Vector of pairs
    vector<pair<int, int>> vec;
    vec.push_back({1, 2});  // Braces required
    vec.emplace_back(1, 2); // No braces needed

    // 3. Constructors & copying
    vector<int> a(5, 100);  // {100, 100, 100, 100, 100}
    vector<int> b(5);       // {0, 0, 0, 0, 0}
    vector<int> v1(5, 20);  // {20, 20, 20, 20, 20}
    vector<int> v2(v1);     // Copy of v1

    // 4. Iterating over a vector
    for (vector<int>::iterator it = v.begin(); it != v.end(); it++) {
        cout << *(it) << " ";
    }
    for (auto it = v.begin(); it != v.end(); it++) {
        cout << *(it) << " ";
    }
    for (auto it : v) {
        cout << it << " ";  // Note: value directly, no dereference
    }

    // 5. Erase & Insert
    vector<int> nums = {10, 20, 12, 23, 35};
    nums.erase(nums.begin() + 2, nums.begin() + 4); // {10, 20, 35}

    vector<int> ins(2, 100);                        // {100, 100}
    ins.insert(ins.begin(), 300);                   // {300, 100, 100}
    ins.insert(ins.begin() + 1, 2, 10);             // {300, 10, 10, 100, 100}

    vector<int> copy(2, 50);                        // {50, 50}
    ins.insert(ins.begin(), copy.begin(), copy.end());
    // ins is now: {50, 50, 300, 10, 10, 100, 100}

    // 6. Utilities
    cout << ins.size() << '\n';
    ins.pop_back();
    ins.clear();
    cout << ins.empty() << '\n'; // 1 (true)
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| Indexed access (`v[i]`, `v.at(i)`, `front()`, `back()`) | `O(1)` | `O(1)` |
| `push_back()` / `emplace_back()` | Amortized `O(1)` (worst-case `O(N)` on reallocation) | `O(1)` amortized |
| `insert()` / `erase()` (front or middle) | `O(N)` | `O(1)` (erase) / possible reallocation (insert) |
| Iteration (`begin()` to `end()`) | `O(N)` | `O(1)` |
| `swap()` (default allocator) | `O(1)` | `O(1)` |

#### Common Pitfalls & Misconceptions
- **Dereferencing `v.end()`**: `v.end()` points *past* the last element, never to the last element itself. Reading `*v.end()` is undefined behavior.
- **Wrong `erase` end bound**: Because ranges are `[start, end)`, passing the index of the last element you want to delete will *leave* that element in the vector — always pass `last_index + 1`.
- **Confusing `auto it : v` with iterators**: In a range-based loop, `it` is a copy of the **element value**, not an iterator; writing `*it` will not compile.
- **Iterator invalidation**: Erasing an element invalidates iterators at and after the erased position; reallocations invalidate all existing iterators.
- **`front()`, `back()`, `pop_back()` on empty vectors**: All three require a non-empty vector.

---

### 4. List (`<list>`)

#### Core Intuition & Why It Matters
A `list` is a dynamic container very similar to a `vector`, except that it also provides **front operations** (`push_front`, `emplace_front`). Internally, a `list` is implemented as a **doubly linked list** (each element sits in its own node linked to the previous and next nodes), which makes inserting at the front dramatically cheaper than using `vector::insert()` at index `0` (note: in the video explanation Striver casually compares vector's internal cost with singly linked list vs doubly linked list for list — the practical takeaway is that `insert()` at the front of a `vector` shifts all elements and is costly, whereas `list::push_front()` is constant time).

#### Deep-Dive Breakdown
- Declared as `list<int> ls;`.
- Supports `push_back`, `emplace_back`, `push_front`, `emplace_front`.
- All other functions — `begin`, `end`, `rbegin`, `rend`, `clear`, `insert`, `size`, `swap` — work the exact same way as in `vector`.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainList() {
    list<int> ls;
    ls.push_back(2);        // {2}
    ls.emplace_back(4);     // {2, 4}
    ls.push_front(5);       // {5, 2, 4}
    ls.emplace_front(1);    // {1, 5, 2, 4}
    // Rest of functions: begin, end, rbegin, rend, clear, insert, size, swap
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| `push_front()` / `emplace_front()` / `push_back()` | `O(1)` | `O(1)` |
| Insert/erase at a known iterator | `O(1)` | `O(1)` |
| Finding a position by traversal | `O(N)` | `O(1)` |

---

### 5. Deque (`<deque>`)

#### Core Intuition & Why It Matters
A **`deque`** (pronounced "deck") stands for **double-ended queue**. It supports fast insertion and deletion at **both** the front and the back, as well as direct element access via `front()`, `back()`, and indexing.

#### Deep-Dive Breakdown
- Declared as `deque<int> dq;`.
- Front & back insertions: `push_back`, `emplace_back`, `push_front`, `emplace_front`.
- Front & back removals: `pop_back`, `pop_front`.
- Peek ends: `back()`, `front()`.
- All remaining functions (`begin`, `end`, `rbegin`, `rend`, `clear`, `insert`, `size`, `swap`) match `vector`.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainDeque() {
    deque<int> dq;
    dq.push_back(1);        // {1}
    dq.emplace_back(2);     // {1, 2}
    dq.push_front(4);       // {4, 1, 2}
    dq.emplace_front(3);    // {3, 4, 1, 2}

    dq.pop_back();          // {3, 4, 1}
    dq.pop_front();         // {4, 1}

    cout << dq.back() << " " << dq.front() << '\n'; // Output: 1 4
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| `push_front` / `push_back` / `pop_front` / `pop_back` | `O(1)` | `O(1)` |
| `front()` / `back()` / indexed read | `O(1)` | `O(1)` |

---

### 6. Stack (`<stack>`)

#### Core Intuition & Why It Matters
A **stack** follows **LIFO — Last In, First Out**. Imagine a stack of plates: the last plate you put on top is always the very first plate you lift off.

```
push(1), push(2), push(3), push(3), emplace(5)

     |     |
     |  5  |  <-- top() returns 5  |  pop() removes 5
     |  3  |
     |  3  |
     |  2  |
     |  1  |
     +-----+
```

#### Deep-Dive Breakdown
- Declared as `stack<int> st;`.
- **Three core operations**:
  1. `push(x)` / `emplace(x)`: Places an element on top of the stack.
  2. `top()`: Returns the top element **without removing it**.
  3. `pop()`: **Removes** the top element and returns nothing (`void`).
- **Additional utilities**: `size()`, `empty()`, `st1.swap(st2)`.
- **No random indexing**: Expressions like `st[2]` are **invalid** and will not compile.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainStack() {
    stack<int> st;
    st.push(1);                 // {1}
    st.push(2);                 // {2, 1}
    st.push(3);                 // {3, 2, 1}
    st.push(3);                 // {3, 3, 2, 1}
    st.emplace(5);              // {5, 3, 3, 2, 1}

    cout << st.top() << '\n';   // Prints: 5 (5 is still on stack)
    st.pop();                   // Removes 5 -> {3, 3, 2, 1}
    cout << st.top() << '\n';   // Prints: 3
    cout << st.size() << '\n';  // Prints: 4
    cout << st.empty() << '\n'; // Prints: 0 (false)

    stack<int> st1, st2;
    st1.swap(st2);
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| `push()` / `emplace()` | `O(1)` | `O(1)` |
| `pop()` | `O(1)` | `O(1)` |
| `top()` / `size()` / `empty()` / `swap()` | `O(1)` | `O(1)` |

#### Common Pitfalls & Misconceptions
- **Expecting `st.pop()` to return the popped element**: It returns `void`. Always read `st.top()` *before* calling `st.pop()`.
- **Using index notation (`st[0]`)**: Stacks strictly disallow indexing.

---

### 7. Queue (`<queue>`)

#### Core Intuition & Why It Matters
A **queue** follows **FIFO — First In, First Out**. Just like a ticket counter line, the first person to join the line is the first person to get served and leave.

```
push(1), push(2), emplace(4)

Front (leaves first)              Back (joins here)
   [ 1 ] -> [ 2 ] -> [ 4 ]
     ^                 ^
  front()            back()
  pop() removes 1
```

#### Deep-Dive Breakdown
- Declared as `queue<int> q;`.
- `push(x)` / `emplace(x)`: Inserts at the **back**.
- `back()`: Returns a reference to the **last** element inserted (can be modified directly, e.g., `q.back() += 5;`).
- `front()`: Returns the **first** element without deleting it.
- `pop()`: **Deletes** the **front** element.
- `size()`, `empty()`, and `swap()` behave identically to `stack`.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainQueue() {
    queue<int> q;
    q.push(1);                  // {1}
    q.push(2);                  // {1, 2}
    q.emplace(4);               // {1, 2, 4}

    q.back() += 5;              // Modifies last element: {1, 2, 9}
    cout << q.back() << '\n';   // Prints: 9
    cout << q.front() << '\n';  // Prints: 1 (not deleted)

    q.pop();                    // Removes 1 -> {2, 9}
    cout << q.front() << '\n';  // Prints: 2
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| `push()` / `emplace()` | `O(1)` | `O(1)` |
| `pop()` | `O(1)` | `O(1)` |
| `front()` / `back()` / `size()` / `empty()` / `swap()` | `O(1)` | `O(1)` |

---

### 8. Priority Queue (`<queue>`) — Max-Heap & Min-Heap

#### Core Intuition & Why It Matters
In a `priority_queue`, elements are ordered by **priority** rather than arrival order. By default, the **largest element** always stays at the top (**max-heap**). Internally, elements are **not** stored linearly — a **tree data structure (heap)** is maintained under the hood.

#### Deep-Dive Breakdown
1. **Default Max-Heap**
   - Syntax: `priority_queue<int> pq;`
   - Pushing `5, 2, 8, 10` guarantees `10` sits at `pq.top()`.
   - For strings, the lexicographically largest string stays at the top.

2. **Min-Heap (Smallest Element at Top)**
   - Syntax: `priority_queue<int, vector<int>, greater<int>> pq;`
     - `int`: stored data type.
     - `vector<int>`: underlying container.
     - `greater<int>`: comparator that gives smaller elements higher priority.
   - Pushing `5, 2, 8, 10` puts `2` at `pq.top()`.

3. **Operations**
   - `push(x)` / `emplace(x)`, `top()`, `pop()`, plus `size()`, `empty()`, and `swap()`.

#### Practical Examples
```cpp
#include <bits/stdc++.h>
using namespace std;

void explainPQ() {
    // Max-Heap (default)
    priority_queue<int> pq;
    pq.push(5);                 // {5}
    pq.push(2);                 // {5, 2}
    pq.push(8);                 // {8, 5, 2}
    pq.emplace(10);             // {10, 8, 5, 2}

    cout << pq.top() << '\n';   // Prints: 10
    pq.pop();                   // Removes 10 -> {8, 5, 2}
    cout << pq.top() << '\n';   // Prints: 8

    // Min-Heap
    priority_queue<int, vector<int>, greater<int>> minPQ;
    minPQ.push(5);              // {5}
    minPQ.push(2);              // {2, 5}
    minPQ.push(8);              // {2, 5, 8}
    minPQ.emplace(10);          // {2, 5, 8, 10}

    cout << minPQ.top() << '\n'; // Prints: 2
}
```

#### Complexity Table
| Operation | Time Complexity | Auxiliary Space |
|---|---|---|
| `push()` / `emplace()` | `O(log N)` (amortized with vector backing) | `O(1)` typical |
| `top()` / `size()` / `empty()` | `O(1)` | `O(1)` |
| `pop()` | `O(log N)` | `O(1)` |

---

### 9. Set (`<set>`) — Introduction

#### Core Intuition & Why It Matters
A **`set`** container guarantees exactly **two rules**:
1. **Sorted**: Every element is automatically maintained in sorted (ascending) order.
2. **Unique**: Duplicate values are ignored — only one copy of each distinct value is stored.

Like `priority_queue`, a `set` is **not** stored linearly in memory; a **tree data structure** is maintained internally.

#### Deep-Dive Breakdown (up to 00:40:00)
- Declared as `set<int> st;`.
- Inserting `1`, emplacing `2`, inserting `2` (ignored because `2` already exists!), inserting `4`, and inserting `3` automatically organizes the container into `{1, 2, 3, 4}`.
```cpp
set<int> st;
st.insert(1);   // {1}
st.emplace(2);  // {1, 2}
st.insert(2);   // {1, 2} (duplicate ignored)
st.insert(4);   // {1, 2, 4}
st.insert(3);   // {1, 2, 3, 4} (auto-sorted)
```
*(Set search/erase operations and remaining STL containers continue in Part 2.)*

---

## Part 2: 00:40:00 - 01:07:00

### 1. Set (Continued)

#### Core Intuition & Why It Matters
A `set` in C++ STL stores **unique** elements in **sorted** order. Internally, it is maintained as a tree structure, which ensures every lookup, insertion, and deletion runs in logarithmic time (`O(log N)`).

Think of a `set` like a sorted attendance sheet where duplicate entries are automatically ignored and every name stays in alphabetical order.

#### Deep-Dive Breakdown

1. **`find(val)`**
   - Searches for `val` inside the set and returns an **iterator** pointing to its address.
   - If `val` is **not present**, it returns `st.end()` (an iterator pointing right after the last element).

   ```text
   Set st = {1, 2, 4, 5}
             ^        ^   ^
             |        |   |
        st.begin()    5  st.end()

   st.find(2) -> points to 2
   st.find(3) -> points to st.end() (right after 5)
   ```

2. **`erase()`**
   - **Erase by value:** `st.erase(5);` deletes `5` from the set and maintains the sorted order. Takes `O(log N)` time.
   - **Erase by iterator:** `auto it = st.find(3); st.erase(it);` deletes the element pointed to by `it` (takes constant amortized time).
   - **Erase by range:** `st.erase(it1, it2);` deletes all elements in the half-open range `[first, last)` — `it1` is **included**, `it2` is **excluded**.

   ```text
   Set st = {1, 2, 3, 4, 5}
   it1 = st.find(2) -> points to 2
   it2 = st.find(4) -> points to 4

   st.erase(it1, it2) deletes [2, 4) -> deletes 2 and 3
   Remaining set: {1, 4, 5}
   ```

3. **`count(val)`**
   - Returns `1` if `val` exists in the set, otherwise returns `0`.
   - Since a `set` only holds unique elements, the count can never exceed `1`.

4. **Standard Vector-like Functions**
   - `begin()`, `end()`, `rbegin()`, `rend()`, `size()`, `empty()`, and `swap()` all work identically to `vector`.

5. **`lower_bound(val)` and `upper_bound(val)`**
   - Work in the exact same way as they do in `vector` (both return iterators and run in `O(log N)`).

#### Practical Examples (C++)

```cpp
void explainSet() {
    set<int> st;
    st.insert(1);  // {1}
    st.emplace(2); // {1, 2}
    st.insert(2);  // {1, 2} (duplicate ignored)
    st.insert(4);  // {1, 2, 4}
    st.insert(3);  // {1, 2, 3, 4}

    // {1, 2, 3, 4, 5}
    auto it = st.find(3);   // iterator pointing to 3
    auto it2 = st.find(6);  // points to st.end() (not found)

    st.erase(5);            // erases 5, takes O(log N)

    int cnt = st.count(1);  // returns 1 if present, else 0

    // Erase by iterator
    auto it3 = st.find(3);
    st.erase(it3);          // constant amortized time

    // Erase by range [first, last)
    // Suppose st is {1, 2, 3, 4, 5}
    auto it1 = st.find(2);
    auto it4 = st.find(4);
    st.erase(it1, it4);     // leaves {1, 4, 5}

    // lower_bound and upper_bound
    auto lb = st.lower_bound(2);
    auto ub = st.upper_bound(3);
}
```

#### Common Pitfalls & Misconceptions
- **Expecting `st.erase(it1, it2)` to delete `it2`:** Range deletion follows `[first, last)` — the element at `it2` is NOT erased.
- **Dereferencing `st.end()`:** Always check `if (it != st.end())` before accessing `*it` when using `find()`.

---

### 2. Multiset

#### Core Intuition & Why It Matters
A `multiset` obeys the **sorted** property of `set`, but does **not** enforce uniqueness. It stores duplicate elements while keeping everything in sorted order.

#### Deep-Dive Breakdown
- Inserting `1`, `1`, `1` results in `{1, 1, 1}`.
- **`ms.erase(val)` (by value):** Erases **all** occurrences of `val`.
- **`ms.erase(it)` (by iterator):** Erases **only the single occurrence** pointed to by `it`.
- **`ms.count(val)`:** Returns the exact number of occurrences of `val`.
- All other functions (`begin`, `end`, `size`, `empty`, `swap`, `find`, `lower_bound`, `upper_bound`) behave identically to `set`.

```text
ms = {1, 1, 1}

ms.erase(1)           -> {}        (all 1s erased!)
ms.erase(ms.find(1))  -> {1, 1}    (only ONE 1 erased!)
```

#### Practical Examples (C++)

```cpp
void explainMultiSet() {
    multiset<int> ms;
    ms.insert(1); // {1}
    ms.insert(1); // {1, 1}
    ms.insert(1); // {1, 1, 1}

    int cnt = ms.count(1); // cnt = 3

    // Erase only a single occurrence
    ms.erase(ms.find(1));  // {1, 1}

    // Erase all occurrences of 1
    ms.erase(1);           // {}
}
```

#### Common Pitfalls & Misconceptions
- **Using `ms.erase(x)` to delete just one copy:** Passing a value deletes every copy of `x`. Pass an iterator (`ms.erase(ms.find(x))`) when you only want to remove one instance.
- **Pointer arithmetic on iterators:** In the lecture, deleting two occurrences is sketched conceptually as `ms.erase(ms.find(1), ms.find(1) + 2)`. Note that in standard C++, `multiset` iterators are **bidirectional** (not random-access), so `+ 2` does not compile; use `std::next(ms.find(1), 2)` in actual code.

---

### 3. Unordered Set

#### Core Intuition & Why It Matters
An `unordered_set` keeps elements **unique**, just like `set`, but drops the **sorted** requirement. Elements are stored in a randomized order (using hashing). This trade-off gives `O(1)` average time complexity for most operations.

#### Deep-Dive Breakdown
- Properties: **Unique**, **Not Sorted**.
- **Unsupported functions:** `lower_bound()` and `upper_bound()` do **not** work because there is no sorted order.
- **All other functions:** Identical to `set` (`insert`, `emplace`, `find`, `erase`, `count`, `size`, `empty`, `swap`).
- **Time Complexity:**
  - Average case: `O(1)` (better than `set`'s `O(log N)`).
  - Worst case: `O(N)` (occurs very rarely when hash collisions happen).

#### Practical Examples (C++)

```cpp
void explainUSet() {
    unordered_set<int> st;
    st.insert(1);
    st.insert(5);
    st.insert(2);
    st.insert(3);
    st.insert(1); // duplicate ignored

    // Elements stored in arbitrary/randomized order, e.g., {6, 1, 2, 5, 3}
    // lower_bound and upper_bound do NOT work here.
}
```

#### Common Pitfalls & Misconceptions
- **Assuming elements stay ordered:** Never rely on iteration order in an `unordered_set`.
- **Forgetting worst-case collisions:** In competitive programming, specially crafted test cases can trigger hash collisions, degrading `unordered_set` to `O(N)`.

---

### 4. Map

#### Core Intuition & Why It Matters
A `map` stores data as `{key, value}` pairs.
- **Real-world analogy:** In a college class, multiple students can share the exact same name (e.g., `"raj"`). To distinguish them uniquely, every student is assigned a unique **roll number** (`1, 2, 3, ..., 50`). Here, the roll number is the **key** (unique) and the name is the **value** (can be duplicated).

#### Deep-Dive Breakdown

1. **Key Properties**
   - Keys are **unique** and stored in **sorted order** (sorted by **key**, similar to `set`).
   - Values can contain duplicates.
   - Both `key` and `value` can be of **any data type** (`int`, `double`, `pair<int, int>`, etc.).

2. **Declarations**
   ```text
   map<key_type, value_type> name;

   map<int, int> mpp;                  // key: int,   value: int
   map<int, pair<int, int>> mpp2;      // key: int,   value: pair<int, int>
   map<pair<int, int>, int> mpp3;      // key: pair,  value: int
   ```

3. **Internal Sorted Representation**
   ```text
   Insertions: (1, 2), (3, 1), (2, 4)

   Stored in map sorted by key:
   +--------+--------+--------+
   | {1, 2} | {2, 4} | {3, 1} |
   +--------+--------+--------+
      ^        ^        ^
      it     it+1     it+2
   ```

4. **Iterating & Accessing**
   - Each element is stored as a pair (`it.first` is the key, `it.second` is the value).
   - `mpp[key]` accesses the value associated with `key`.
   - If `key` does **not exist**, `mpp[key]` returns `0` (or default/null value).
   - `mpp.find(key)` returns an iterator to that pair, or `mpp.end()` if `key` is not found.

#### Practical Examples (C++)

```cpp
void explainMap() {
    map<int, int> mpp;
    map<pair<int, int>, int> mpp2;

    // Different ways to insert
    mpp[1] = 2;          // key 1 -> value 2
    mpp.emplace(3, 1);   // key 3 -> value 1
    mpp.insert({2, 4});  // key 2 -> value 4

    // For pair as key
    mpp2[{2, 3}] = 10;

    // Iterate over map (printed sorted by key: 1 2, 2 4, 3 1)
    for (auto it : mpp) {
        cout << it.first << " " << it.second << endl;
    }

    cout << mpp[1]; // outputs 2
    cout << mpp[5]; // outputs 0 (or null/default, key 5 doesn't exist)

    // Find iterator
    auto it = mpp.find(3);
    cout << (*it).second; // outputs 1 (equivalent to it->second)

    auto it_end = mpp.find(5); // points to mpp.end()

    // lower_bound and upper_bound
    auto lb = mpp.lower_bound(2);
    auto ub = mpp.upper_bound(3);
    // erase, swap, size, empty are same as set/vector
}
```

#### Common Pitfalls & Misconceptions
- **Thinking `map` sorts by value:** `map` always sorts strictly by **key**, never by value.
- **Forgetting `find()` returns an iterator:** Use `(*it).second` or `it->second` to read the value after checking `it != mpp.end()`.

---

### 5. Multimap & Unordered Map

#### Deep-Dive Breakdown

1. **`multimap`**
   - Exact same as `map`, except it can store **duplicate keys** (still sorted by key).
   - Example: `{1, 2}` and `{1, 3}` can both exist in the same `multimap`.
   - **Important limitation:** `mpp[key]` syntax cannot be used here because a key may map to multiple values.

2. **`unordered_map`**
   - Has the exact same relationship to `map` as `unordered_set` has to `set`.
   - Stores **unique keys**, **not sorted** (randomized order).
   - **Time Complexity:** `O(1)` in almost all cases; `O(N)` only in the rare worst case when collisions occur.

---

### 6. STL Algorithms & Helpers

The STL consists of 4 parts: **Containers**, **Iterators**, **Algorithms**, and **Functions** (Functions/functors can be omitted as a beginner). Below are the mandatory algorithms used daily in DSA.

#### 6.1 `sort()`
Sorts elements in a half-open range `[start, end)` — `start` is included, `end` is excluded.

```cpp
// Sort entire array of size n (ascending)
sort(a, a + n);

// Sort entire vector (ascending)
sort(v.begin(), v.end());

// Sort only a subarray [a+2, a+4)
// e.g., {1, 3, 5, 2} -> sorts {5, 2} -> {1, 3, 2, 5}
sort(a + 2, a + 4);

// Sort in descending order using inbuilt comparator
sort(a, a + n, greater<int>());
```

#### 6.2 Custom Comparator (`comp`)
When you need to sort in a custom order ("my way")—neither purely ascending nor purely descending—write a boolean comparator function and pass it to `sort()`.

**Example Requirement:**
Given `pair<int, int> a[] = {{1, 2}, {2, 1}, {4, 1}};`
1. Sort according to the **second element** in ascending order.
2. If the second element is equal, sort according to the **first element** in descending order.
- Expected output: `{{4, 1}, {2, 1}, {1, 2}}`

**Mental Model for Writing Comparators:**
- Do **not** think about the whole array.
- Always imagine **two elements**: `p1` (placed before) and `p2` (placed after).
- Return `true` if `p1` and `p2` are already in the correct order; return `false` if they need to be **swapped**.

```text
  p1          p2
{ _, _ }    { _, _ }   (assume p1 occurs before p2)

If p1.second < p2.second -> correct order -> return true
If p1.second > p2.second -> wrong order   -> return false (STL swaps them)
If p1.second == p2.second:
   If p1.first > p2.first -> correct order -> return true
   Else                   -> wrong order   -> return false (swap)
```

```cpp
bool comp(pair<int, int> p1, pair<int, int> p2) {
    if (p1.second < p2.second) return true;
    if (p1.second > p2.second) return false;

    // second elements are same
    if (p1.first > p2.first) return true;
    return false;
}

// Usage:
sort(a, a + n, comp); // yields {{4, 1}, {2, 1}, {1, 2}}
```

#### 6.3 `__builtin_popcount()` & `__builtin_popcountll()`
Counts the number of **set bits (`1`s)** in the binary representation of an integer.

```cpp
int num = 7; // binary: 000...0111 (32-bit)
int cnt = __builtin_popcount(num); // returns 3

int num2 = 6; // binary: 110
int cnt2 = __builtin_popcount(num2); // returns 2

// For long long integers, append 'll'
long long bigNum = 165786578687;
int cntBig = __builtin_popcountll(bigNum);
```

#### 6.4 `next_permutation()`
Rearranges elements into the next lexicographically (dictionary) greater permutation. Returns `true` if such a permutation exists, or `false` if the container was already at the last permutation.

```text
Starting string: "123" (3! = 6 permutations)

"123" -> "132" -> "213" -> "231" -> "312" -> "321" -> false (loop ends)
```

```cpp
string s = "123";
sort(s.begin(), s.end()); // ALWAYS sort first to print all permutations!

do {
    cout << s << endl;
} while (next_permutation(s.begin(), s.end()));
```

- **Important Catch:** If you start with `"231"` without sorting, it will only print `"231"`, `"312"`, and `"321"` and stop.

#### 6.5 `max_element()` & `min_element()`
Returns an **iterator** pointing to the maximum (or minimum) element in `[start, end)`. Dereference with `*` to obtain the actual value.

```cpp
int maxi = *max_element(a, a + n); // returns max value in array
int mini = *min_element(a, a + n); // returns min value in array
```

---

## Overall Complexity Comparison

| Container / Algorithm | Ordering | Duplicates Allowed | Time Complexity (Insert / Erase / Find) | Notes |
|---|---|---|---|---|
| `set` | Sorted | No (unique) | `O(log N)` | Tree-based; supports `lower_bound` / `upper_bound` |
| `multiset` | Sorted | Yes | `O(log N)` | `erase(val)` deletes all copies; `erase(it)` deletes one |
| `unordered_set` | Randomized | No (unique) | Avg `O(1)`, Worst `O(N)` | No `lower_bound` / `upper_bound`; rare hash collisions |
| `map` | Sorted by key | Unique keys (dup values) | `O(log N)` | Key-value pairs; `mpp[missing]` gives `0`/default |
| `multimap` | Sorted by key | Duplicate keys allowed | `O(log N)` | `mpp[key]` syntax not available |
| `unordered_map` | Randomized | Unique keys | Avg `O(1)`, Worst `O(N)` | Fastest lookups on average; rare hash collisions |
| `sort()` | N/A | N/A | `O(N log N)` | Accepts custom comparator `comp` |
| `max_element()` / `min_element()` | N/A | N/A | `O(N)` | Returns iterator; dereference with `*` |

---

## Common Pitfalls & Edge Cases
- **Range bounds are half-open `[start, end)`:** Applies to `set::erase(it1, it2)`, `sort(a, a + n)`, `max_element(a, a + n)`, and `next_permutation(s.begin(), s.end())`. The ending iterator/pointer is never included.
- **`find()` on missing elements:** Always returns `.end()` (past-the-end iterator) for `set` and `map`.
- **`multiset::erase(value)` vs `multiset::erase(iterator)`:** Passing a value deletes every copy; pass `ms.find(val)` to delete just one copy.
- **Unordered containers:** Neither `unordered_set` nor `unordered_map` support `lower_bound()` or `upper_bound()`.
- **`next_permutation()` without sorting:** Only generates permutations lexicographically greater than or equal to the initial string. Always sort first if all `N!` permutations are needed.
- **`__builtin_popcount` on `long long`:** Using `__builtin_popcount` instead of `__builtin_popcountll` silently truncates 64-bit numbers to 32-bit.
- **Writing custom comparators:** Always reason strictly in terms of two adjacent pairs `(p1, p2)`—return `true` if `p1` should appear before `p2`, else `false`.

---

## Quick Revision Summary
- Use **`set`** for sorted unique items (`O(log N)`), **`multiset`** for sorted duplicates, and **`unordered_set`** for `O(1)` average unique items (no sorting).
- Use **`map`** for sorted unique key-value pairs (`O(log N)`), **`multimap`** for duplicate keys, and **`unordered_map`** for `O(1)` average key-value lookups.
- **`sort(a, a + n, comp)`** sorts `[a, a + n)` using a boolean comparator evaluating whether `p1` is correctly placed before `p2`.
- **`__builtin_popcount(x)`** / **`__builtin_popcountll(x)`** counts `1` bits in `x`.
- **`next_permutation`** produces permutations in dictionary order—always sort the container first to get all permutations.

<details>
<summary><b>Self-Test Q1:</b> In a <code>multiset&lt;int&gt; ms = {1, 1, 1, 2};</code>, what happens after <code>ms.erase(1);</code> vs <code>ms.erase(ms.find(1));</code>?</summary>

- `ms.erase(1);` deletes **all** occurrences of `1`, leaving `{2}`.
- `ms.erase(ms.find(1));` deletes only the **single** element pointed to by the iterator, leaving `{1, 1, 2}`.
</details>

<details>
<summary><b>Self-Test Q2:</b> Why do <code>lower_bound()</code> and <code>upper_bound()</code> not work on <code>unordered_set</code>?</summary>

Because `unordered_set` stores elements in a randomized order (via hashing) instead of a sorted order. Binary search bounds require a sorted sequence.
</details>

<details>
<summary><b>Self-Test Q3:</b> If <code>string s = "231";</code> and you immediately run the <code>do-while next_permutation</code> loop without sorting, what gets printed?</summary>

It only prints permutations starting from `"231"` in dictionary order: `"231"`, `"312"`, and `"321"`. To print all 6 permutations, you must run `sort(s.begin(), s.end());` first.
</details>