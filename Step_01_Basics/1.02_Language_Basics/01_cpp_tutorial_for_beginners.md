# C++ Tutorial for Beginners: Complete Language Fundamentals

> **Sources:** [Read Article](https://takeuforward.org/blogs/programming-languages/cpp-tutorial-for-beginners?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Learn the Basics | **Module:** 1.02 Language Basics | **Type:** Concept  
> **Key Topics:** `cpp-basics`, `data-types`, `control-flow`, `loops`, `arrays-vectors`, `functions`, `pointers`, `oop`

---

## 1. Core Intuition & Why It Matters

A **program** is a step-by-step set of instructions telling a computer how to complete a task—such as adding numbers, validating marks, or displaying results. **C++** (pronounced "C plus plus") is a **general-purpose** programming language used across games, desktop applications, database engines, and hardware-level systems.

**Real-World Analogy:** Think of writing C++ like writing a **blueprint and recipe for a factory**:
- You write human-readable instructions in a `.cpp` file.
- A **compiler toolchain** translates that blueprint into machine-ready executable code before the factory ever starts running.
- Every storage container (variable) must have a clearly labeled size and type (`int`, `double`, `string`) before use so the machine allocates the exact right space.

### Core Characteristics of C++
- **Compiled:** Source code is translated into a standalone machine executable before running.
- **Statically Typed:** Every variable's data type is fixed and checked before execution.
- **Multi-Paradigm:** Supports procedural programming (functions), object-oriented programming (classes/objects), and generic programming.
- **No C Prerequisite:** You do not need to learn C before learning C++. Modern tutorials (including these notes) target **C++17**.

---

## 2. Deep-Dive Breakdown

### 2.1 How a C++ Program Runs (Build vs. Run)

C++ instructions live in a **source file** (e.g., `main.cpp`). Turning readable code into a running program is a two-phase process: **Building** and **Running**.

```text
+------------+     +---------------+     +--------------------------+     +---------+     +------------+
|  main.cpp  | --> | Preprocessing | --> | Compilation & Assembly   | --> | Linking | --> | Executable |
| (Source)   |     | (#include)    |     | (Object files: .o/.obj)  |     | (+Libs) |     | (main.exe) |
+------------+     +---------------+     +--------------------------+     +---------+     +------------+
                                                                                                 |
                                                                                                 v
                                                                                          [ OS Runs It ]
```

| Stage | What Happens |
| --- | --- |
| **Preprocessing** | Handles directives such as `#include` by pulling in header declarations. |
| **Compilation & Assembly** | Translates source code into compiled object files containing machine instructions. |
| **Linking** | Connects compiled object files with required **library** code (e.g., I/O, strings). |
| **Running** | The operating system starts the **executable** (`.exe` on Windows) and executes instructions. |

> **Crucial Rule:** Building and running are **separate steps**. If you edit `main.cpp`, you must rebuild before running, otherwise you will execute the old binary.

---

### 2.2 C++ Environment Setup

Three tools are required: a **Code Editor** (e.g., VS Code), a **Compiler Toolchain** (compiler + linker), and a **Terminal**.
> **Note:** Installing VS Code's C/C++ extension only adds IntelliSense/suggestions; **it does not install a compiler**.

| OS | Setup Steps | Verify Command |
| --- | --- | --- |
| **Windows** | Install MSYS2, run `pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain`, and add `C:\msys64\ucrt64\bin` to User `Path`. | `g++ --version` |
| **macOS** | Install Apple CLI tools via `xcode-select --install` (includes Clang). | `clang++ --version` |
| **Ubuntu / Debian** | Run `sudo apt update && sudo apt install build-essential`. | `g++ --version` |

---

### 2.3 Anatomy of Your First C++ Program & Build Flags

```cpp
#include <iostream>       // Makes standard input/output tools available
using namespace std;      // Allows writing cout instead of std::cout

int main() {              // Entry point returning an integer status code
    cout << "Hello, C++!\n";
    return 0;             // Signals successful completion (does NOT print 0)
}
```

**Recommended Build & Run Commands:**
- **Windows PowerShell:** `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main.exe` then `.\main.exe`
- **Linux:** `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main` then `./main`
- **macOS:** `clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main` then `./main`

**Flag Breakdown:**
- `-std=c++17`: Enforces C++17 language rules.
- `-Wall -Wextra`: Enables helpful compiler warnings.
- `-pedantic`: Requests strict standard-C++ compliance checks.
- `-o <name>`: Names the output executable.

**Text vs. Expressions:**
- `cout << "3 + 2" << '\n';` prints literal text `3 + 2`.
- `cout << 3 + 2 << '\n';` evaluates the expression and prints `5`.

---

### 2.4 Variables, Data Types, and Constants

A **variable** is a named object storing a value. Giving it an initial value at declaration is **initialization**. An uninitialized local numeric variable contains **garbage**, not `0`.

| Type | Stores | Example Literal | Notes |
| --- | --- | --- | --- |
| `int` | Whole numbers | `85` | Standard integer type |
| `long long` | Large whole numbers (>= 64-bit) | `3000000000LL` | Suffix `LL` marks a `long long` literal |
| `float` | Approximate fractional numbers | `82.5f` | Suffix `f` marks a `float` literal |
| `double` | Higher-precision fractional numbers | `82.5` | At least as precise as `float` |
| `char` | Single character unit | `'B'` | Always uses **single quotes** |
| `bool` | Logical value | `true` / `false` | Prints `1`/`0` by default; use `boolalpha` for `true`/`false` |
| `string` | Text sequence | `"Asha Sen"` | Requires `#include <string>`; uses **double quotes** |

**Constants & Naming Rules:**
- Use `const` (e.g., `const int passMark = 40;`) to prevent reassignment after initialization.
- Variable names are **case-sensitive** (`marks` != `Marks`), cannot contain spaces, cannot start with a digit, and cannot be reserved keywords like `int`.

---

### 2.5 Operators & Type Casting

An **operator** acts on values; an **expression** combines values and operators to yield a result.

- **Arithmetic:** `+`, `-`, `*`, `/`, `%` (integer remainder).
  - **Integer Division Trap:** When both operands are integers (`85 / 2`), C++ discards the fractional part and produces `42`.
  - **Fix:** Cast one operand before dividing: `static_cast<double>(marks) / 2` yields `42.5` without mutating `marks`. Assigning an already-truncated `int` result to a `double` does *not* recover lost decimals. Always avoid division by zero.
- **Comparison:** `==` (equal), `!=` (not equal), `>`, `<`, `>=`, `<=`. Remember: `=` **assigns**, `==` **compares**.
- **Logical:** `&&` (AND), `||` (OR), `!` (NOT).
- **Compound Updates:** `total += marks`, `++count`, `--count`. Use parentheses like `(72 + 85 + 91) / 3.0` to make evaluation order explicit.

---

### 2.6 Input, Output, and Validation

- `cin` reads standard input via `>>` (extraction operator).
- `cout` writes standard output via `<<` (insertion operator).

**Validating Input:** Always verify that extraction succeeded before using the variable:
```cpp
int marks = 0;
if (!(cin >> marks)) {
    cout << "A whole number is required.\n";
    return 1; // Non-zero exit status signals an error
}
```
- **Edge Case:** Input like `85abc` will successfully extract `85` and leave `abc` unread in the stream. Strict whole-line validation requires checking for leftover characters.

---

### 2.7 Control Flow: `if / else if / else` and `switch`

- **`if / else if / else`:** Conditions are evaluated **top-to-bottom**; only the **first** matching branch executes.
- **`switch`:** Matches an integer-like value (including `char`) against `case` labels.
  - `break` exits the `switch`. Omitting `break` causes **fall-through** into subsequent cases.
  - `default` handles unmatched values.
  - **Limitation:** `string` and `double` cannot directly control a standard `switch`.

---

### 2.8 Loops (`for`, `while`, `do-while`) & Control Keywords

A **loop** repeats a code block; each execution is an **iteration**.

```text
for (1. init; 2. condition; 4. update)
     |
     v
[ 1. Initialize ] --> [ 2. Check Condition ] --(false)--> [ Exit Loop ]
                             |
                          (true)
                             v
                      [ 3. Run Body ]
                             |
                             v
                      [ 4. Update ] --> (back to step 2)
```

| Loop Type | Condition Checked | Minimum Runs | Key Detail |
| --- | --- | --- | --- |
| `for` | Before each iteration | `0` | Combines init, condition, and update in one header. |
| `while` | Before each iteration | `0` | Must manually update loop variable inside body to avoid infinite loops. |
| `do-while` | **After** each iteration | `1` | Requires a **semicolon** `;` after `while (condition);`. |

- **`break`:** Immediately exits the nearest enclosing loop.
- **`continue`:** Skips the rest of the current iteration. In a `for` loop, it jumps to the **update** step before re-checking the condition; in a `while` loop, it jumps directly to the **condition**.
- **Nested Loops:** A loop inside another loop, useful for 2D rows and columns.

---

### 2.9 Arrays, Vectors, and Strings

- **Built-in Arrays (`int marks[3] = {72, 85, 91};`):**
  - Fixed size, **0-based indexing** (valid indices for size `3` are `0`, `1`, `2`).
  - **No automatic bounds checking:** Accessing `marks[3]` causes **undefined behavior**.
- **Vectors (`#include <vector>`):**
  - Dynamic-size collection: `vector<int> marks = {72, 85};`
  - `marks.push_back(91)` appends to the end; `marks.size()` returns element count.
  - **Range-based `for` loop:** `for (int mark : marks)` iterates over copies of each element.
  - `marks[0]` has no bounds check in C++17; `marks.at(0)` performs a bounds check and throws an **exception** if invalid.
- **Strings (`#include <string>`):**
  - Supports concatenation (`firstName + " " + lastName`), `.size()`, and `[]` indexing.
  - **UTF-8 Caveat:** `.size()` counts bytes (`char` units), not necessarily visible characters for multi-byte UTF-8 text.
  - **Spaces in Input:** `cin >> str` stops at whitespace. Use `getline(cin, fullName)` to read a full line.
  - **Stream Mixing Trap:** A prior `cin >>` leaves a trailing newline `'\n'` in the buffer, causing a subsequent `getline` to read an empty string. Fix with `getline(cin >> ws, fullName)` to skip leading whitespace.

---

### 2.10 Functions, Scope, References, and Pointers

- **Functions:** Group a reusable task. A **parameter** is the named variable in the function definition; an **argument** is the actual value passed at the call site. Functions returning nothing use `void`.
- **Scope:** Local variables and parameters exist only within their enclosing function/block.
- **Pass by Value vs. Pass by Reference:**

```text
Pass by Value:   void f(int x)   --> x is a SEPARATE COPY  --> original unchanged
Pass by Ref:     void f(int& x)  --> x is an ALIAS         --> original modified!
Const Ref:       void f(const string& s) --> read-only alias (no copy, no mutation)
```

- **Pointer Basics:** A **pointer** stores a memory address.
  - `int* ptr = &marks;` (`&` gets the address of `marks`; `int*` declares a pointer to `int`).
  - `*ptr = 90;` (**dereferencing** accesses/modifies the value at that address).
  - A pointer can hold `nullptr` (points to nothing). **Never** dereference a `nullptr` or a pointer/reference to an object whose lifetime has ended.

---

### 2.11 Basic Object-Oriented Programming (`class` vs `struct`)

OOP bundles data (**data members**) and operations (**member functions**) into a single type. Controlling access using `public` and `private` is **encapsulation**.

| Feature | `class` | `struct` |
| --- | --- | --- |
| Default member access | `private` | `public` |
| Typical use | Objects with encapsulated state & methods | Simple data bundles / records |

---

## 3. Practical Examples

### Example 1: Vectors, Range-Based Loops, and Safe Access
```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> marks = {72, 85};
    marks.push_back(91);

    cout << "Count: " << marks.size() << '\n';
    for (int mark : marks) {
        cout << mark << '\n';
    }
    cout << "First (bounds-checked): " << marks.at(0) << '\n';
    return 0;
}
```

### Example 2: Pass by Value vs. Reference & Pointers
```cpp
#include <iostream>
using namespace std;

void changeCopy(int value) { value = 100; }       // Modifies copy only
void changeOriginal(int& value) { value = 100; } // Modifies caller's variable

int main() {
    int number = 10;
    changeCopy(number);
    cout << "After value: " << number << '\n';     // 10

    changeOriginal(number);
    cout << "After reference: " << number << '\n'; // 100

    int* ptr = &number;
    *ptr = 200; // Dereference to update number
    cout << "After pointer: " << number << '\n';   // 200
    return 0;
}
```

### Example 3: Basic `class` and `struct`
```cpp
#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    string name;
    int marks = 0;
    bool hasPassed() { return marks >= 40; }
};

struct StudentRecord {
    string name;
    int marks;
};

int main() {
    Student s;
    s.name = "Asha Sen";
    s.marks = 85;
    cout << s.name << " passed? " << boolalpha << s.hasPassed() << '\n';

    StudentRecord rec{"Asha Sen", 85}; // Aggregate initialization
    cout << "Record: " << rec.name << " - " << rec.marks << '\n';
    return 0;
}
```

---

## 4. Common Pitfalls & Misconceptions

### Error Categories
1. **Compilation Error:** Syntax mistakes (e.g., missing `;`) prevent translation into object code.
2. **Linking Error:** Missing definitions or multiple `main()` functions linked into one executable.
3. **Logic Error:** Program compiles and runs, but produces wrong output (e.g., `=` instead of `==`, or integer division `marks / 2` losing `.5`).
4. **Undefined Behavior:** Out-of-bounds array access (`index <= size`), reading uninitialized variables, or dereferencing `nullptr`.

### Top Beginner Traps
- **Running stale binaries:** Running `./main` after a failed build executes the *previous* executable.
- **Forgetting loop updates:** Causes infinite `while` loops.
- **Mixing `>>` and `getline`:** Leaves `'\n'` in the input buffer; always use `getline(cin >> ws, str)` if skipping leading whitespace.
- **Debugging:** Use compiler warnings (`-Wall -Wextra`), small test inputs, and a **debugger** with **breakpoints** to inspect variable state step-by-step.

---

## 5. Quick Revision Summary

- **Build vs. Run:** C++ is compiled (`Preprocessing -> Compilation -> Linking`); every code edit requires a rebuild before running.
- **Types & Casting:** Initialize local variables before use, use `static_cast<double>(x)` before integer division, and prefer `const` for fixed values.
- **Containers:** Prefer `std::vector` over raw arrays for dynamic sizing and `.at()` bounds checking; use `getline(cin >> ws, s)` for strings with spaces.
- **Memory & Functions:** Pass by value copies data; `Type&` creates a mutable alias; `const Type&` avoids copies safely; pointers (`Type*`) store addresses and must never be dereferenced when `nullptr`.

### Self-Test Q&A

**Q1. Why does `double avg = 85 / 2;` store `42.0` instead of `42.5`?**
<details><summary>Answer</summary>
Both `85` and `2` are `int` literals, so integer division happens first (`85 / 2 == 42`), discarding the fractional part before assignment to `avg`. Fix it with `static_cast<double>(85) / 2` or `85 / 2.0`.
</details>

**Q2. What happens if you call `getline(cin, name)` right after `cin >> age;`?**
<details><summary>Answer</summary>
`cin >> age` leaves the trailing newline character `'\n'` in the input stream, so `getline` immediately reads an empty string. Use `getline(cin >> ws, name)` to discard leading whitespace first.
</details>

**Q3. What is the key difference between `class` and `struct` in C++?**
<details><summary>Answer</summary>
`class` members are `private` by default, whereas `struct` members are `public` by default.
</details>