# Step 1.2 — Language Basics (Module Hub)

> **Step:** Step 1: Learn the Basics | **Module:** 1.02 Language Basics | **Type:** Concept Overview & Navigation Hub (3 Language Tracks)  
> **Key Topics:** `cpp-basics`, `java-basics`, `python-basics`, `execution-pipelines`, `types-and-memory`, `collections`, `oop-basics`  
> **Tracker:** [problems.md](./problems.md) | **Previous Module:** [1.01 Fundamentals of Programming](../1.01_Fundamentals_of_Programming/notes.md) | **Next Module:** [1.03 Logic Building (Patterns)](../1.03_Logic_Building_Patterns/notes.md)

> [!NOTE]
> Use this hub to compare the three Striver A2Z language tracks at a glance and jump into the detailed tutorial for your chosen language. Detailed STL / Java Collections notes live later in **1.06 Standard Libraries & Collections**.

---

## 1. Core Intuition & Module Map

Every programming language in this folder teaches the **same core toolkit** needed before solving DSA problems: **how code executes**, **how types and memory behave**, **how to read input cleanly**, **how to structure decisions, loops, and functions**, and **how basic containers and OOP classes work**. Pick **one** primary language track and master these building blocks thoroughly instead of switching mid-way.

### Execution Models Across Tracks
```mermaid
flowchart LR
    CPP["C++ (.cpp)"] -->|"Preprocessor + Compiler + Linker"| BIN["Native Machine Binary"]
    JAVA["Java (.java)"] -->|"javac Compiler"| BYTE["Java Bytecode (.class) -> JVM"]
    PY["Python (.py)"] -->|"CPython Automatic Compile"| PYB["Python Bytecode -> Runtime"]
```

### Topic Navigation Map

| # | Track | Core Focus | Detailed Note | Visual Guide |
| :---: | :--- | :--- | :--- | :--- |
| 01 | **Learn C++ (C++17)** | Build pipeline, static types, `std::vector`, references/pointers, `class` vs `struct` | [01_cpp_tutorial_for_beginners.md](./01_cpp_tutorial_for_beginners.md) | [Value, Ref & Pointer](./assets/01_cpp_value_ref_pointer.svg) |
| 02 | **Learn Java** | JDK/JRE/JVM, primitives vs references, `String`, `ArrayList`, exception handling, 4 OOP pillars | [02_java_tutorial_for_beginners.md](./02_java_tutorial_for_beginners.md) | [Stack & Heap References](./assets/02_java_stack_heap_references.svg) |
| 03 | **Learn Python** | CPython & indentation blocks, dynamic types, slicing, `list`/`tuple`/`set`/`dict`, `with open`, OOP | [03_python_tutorial_for_beginners.md](./03_python_tutorial_for_beginners.md) | [Slicing & Reference Aliasing](./assets/03_python_list_slicing_aliasing.svg) |
| — | **Module Progress** | Topic checklist and A2Z sheet status (`0 / 3` tracker) | [problems.md](./problems.md) | — |

---

## 2. Deep-Dive Breakdown (Directory Topics)

### 2.1 C++ Tutorial for Beginners (`C++17`)
- **Build & Execution:** Two-phase **Build -> Run** model (`Preprocessing -> Compilation -> Linking`). Every edit requires rebuilding, or you risk executing a stale binary; compile with warnings enabled (`-Wall -Wextra`).
- **Types, Operators & I/O:** Statically typed; initialize local variables before use and cast (`static_cast<double>(x)`) before dividing integers. Use `getline(cin >> ws, str)` after `cin >>` so leftover newlines don't produce empty reads.
- **Containers, Memory & OOP:** Prefer `std::vector` (dynamic sizing, `.at()` bounds checking) over raw arrays. Understand **pass-by-value** (copy), **references** (`Type&` / `const Type&`), and **pointers** (`Type*`, never dereference `nullptr`), plus `class` (`private` by default) vs `struct` (`public` by default).
- **Navigate to Details:**
  - [Full C++ Guide](./01_cpp_tutorial_for_beginners.md) — [Build vs Run](./01_cpp_tutorial_for_beginners.md#21-how-a-c-program-runs-build-vs-run) | [Types & Casting](./01_cpp_tutorial_for_beginners.md#24-variables-data-types-and-constants) | [Vectors & Strings](./01_cpp_tutorial_for_beginners.md#29-arrays-vectors-and-strings) | [References & Pointers](./01_cpp_tutorial_for_beginners.md#210-functions-scope-references-and-pointers) | [OOP & Pitfalls](./01_cpp_tutorial_for_beginners.md#4-common-pitfalls--misconceptions)

### 2.2 Java Tutorial for Beginners
- **JDK / JRE / JVM:** `javac` compiles `.java` source (filename must match the `public class` name) into `.class` **bytecode**, which the **JVM** runs across platforms ("Write Once, Run Anywhere").
- **Primitives vs References:** 8 primitive types store raw values; reference types (`String`, arrays, `ArrayList<Integer>`, objects) store heap addresses. Java is **always pass-by-value**—for objects, a copy of the reference is passed (`Student b = a` aliases the same object).
- **Strings, Collections & OOP:** `String` is immutable (compare with `.equals()`, never `==`). Watch size syntax (`.length` on arrays, `.length()` on `String`, `.size()` on `ArrayList`). Covers `Scanner` (`nextInt()` + `nextLine()` newline trap) / `BufferedReader`, exception handling, and the 4 OOP pillars (`Encapsulation`, `Inheritance`, `Polymorphism`, `Abstraction`).
- **Navigate to Details:**
  - [Full Java Guide](./02_java_tutorial_for_beginners.md) — [JDK/JRE/JVM](./02_java_tutorial_for_beginners.md#21-java-setup-jdk-jre-jvm--execution-pipeline) | [Strings](./02_java_tutorial_for_beginners.md#25-strings-immutable-reference-type) | [Input & Output](./02_java_tutorial_for_beginners.md#26-input-and-output-scanner--bufferedreader) | [Arrays & ArrayList](./02_java_tutorial_for_beginners.md#28-arrays-2d-arrays--arraylist) | [OOP & Pitfalls](./02_java_tutorial_for_beginners.md#4-common-pitfalls--misconceptions)

### 2.3 Python Tutorial for Beginners
- **Execution & Blocks:** CPython compiles `.py` scripts to bytecode automatically. Code blocks rely strictly on `:` headers and consistent **4-space indentation** rather than braces `{}`.
- **Dynamic Typing & Sequences:** Variables bind dynamically, and `input()` always returns `str` (cast explicitly with `int()`/`float()`). Both `seq[start:stop]` and `range(start, stop)` are half-open (`start` included, `stop` excluded); floor division `-5 // 2` rounds down to `-3`.
- **Collections, Functions & Safety:** `list`, `set` (`set()`, because `{}` creates a `dict`), and `dict` (use `.get(k, default)`) are mutable—assignment (`b = a`) creates an **alias**, so use `.copy()` for a shallow copy. Covers loop-`else`, list comprehensions, `*args`/`**kwargs`, `None` instead of mutable `[]` defaults, `try/except/else/finally`, `with open(...)`, and basic OOP (`__init__`, `self`).
- **Navigate to Details:**
  - [Full Python Guide](./03_python_tutorial_for_beginners.md) — [Setup & Execution](./03_python_tutorial_for_beginners.md#21-environment-setup--execution-model) | [Strings & Slicing](./03_python_tutorial_for_beginners.md#25-strings-indexing-slicing--methods) | [Collections](./03_python_tutorial_for_beginners.md#27-collections-lists-tuples-sets--dictionaries) | [Functions & Scope](./03_python_tutorial_for_beginners.md#29-functions-arguments--scope) | [Exceptions, Files & OOP](./03_python_tutorial_for_beginners.md#210-errors-exceptions-modules--file-io)

---

## 3. Cross-Language Quick-Reference Cheat Sheet

| Feature | C++ (`C++17`) | Java | Python 3 |
| :--- | :--- | :--- | :--- |
| **Execution** | Compiled to native binary | Compiled to `.class` bytecode -> JVM | CPython compiles `.py` -> bytecode runtime |
| **Typing** | Static (`int x = 85;`) | Static (`int x = 85;`) | Dynamic (`x = 85`) |
| **Division** | `85 / 2 == 42` (`static_cast<double>` for `42.5`) | `85 / 2 == 42` (`(double) 85 / 2` for `42.5`) | `85 / 2 == 42.5`; floor `85 // 2 == 42` (`-5 // 2 == -3`) |
| **Dynamic Array** | `std::vector<int>` | `ArrayList<Integer>` (wrapper required) | `list` (`[85, 72, 91]`) |
| **String Equality** | `a == b` (content comparison) | `a.equals(b)` (`==` checks reference) | `a == b` (`is` checks object identity) |
| **Null Sentinel** | `nullptr` | `null` | `None` |
| **File & Class Rule** | Any `.cpp` name; max one `main()` per build | Filename must match `public class` name | Any `.py` name; blocks via `:` + indentation |

---

## 4. Common Pitfalls & Cross-Language Gotchas

> [!WARNING]
> Most early bugs in Step 1 stem from **type truncation, buffer leftovers, and reference aliasing** rather than complex logic.

- **Integer Division Loss:** In C++ and Java, `total / count` truncates *before* assignment (`double avg = 85 / 2` gives `42.0`); cast one operand first. In Python, `/` always returns `float`, while `//` rounds toward negative infinity (`-5 // 2 == -3`).
- **Reference Aliasing & Copying:** Assigning an object/collection variable in Java (`Student b = a;`) or Python (`backup = marks`) copies the **reference**, not the data. In C++, forgetting `&` copies the argument unnecessarily (`Pass by Value`), whereas `Type&` mutates the caller's variable directly.
- **Line-Input Newline Traps:** In C++ (`cin >> age` then `getline`) and Java (`nextInt()` then `nextLine()`), numeric reads leave `'\n'` in the input buffer—consume whitespace (`cin >> ws`) or clear the line (`input.nextLine()`) first. In Python, remember `input()` returns a string.
- **Initialization & Empty Containers:** Local primitives in C++ (`int x;`) contain garbage (undefined behavior), and local variables in Java won't compile until initialized. In Python, `{}` creates an empty `dict`—always write `set()` for an empty set, and use `None` instead of `[]` as a default argument.

---

## 5. Quick Revision Summary

> [!TIP]
> **Module Takeaway:** Pick **one** track ([C++](./01_cpp_tutorial_for_beginners.md), [Java](./02_java_tutorial_for_beginners.md), or [Python](./03_python_tutorial_for_beginners.md)), build fluency with I/O, division casting, dynamic lists (`vector` / `ArrayList` / `list`), and value-vs-reference semantics, then move straight into [1.03 Logic Building (Patterns)](../1.03_Logic_Building_Patterns/notes.md).
- **Same DSA Core, Different Guardrails:** C++ prioritizes direct memory and value/reference control, Java enforces strict OOP types and JVM portability, and Python optimizes readability and rapid prototyping.
- **Always Know What Is Copied:** Track whether an assignment or function call copies a **value** or a **reference** to shared heap data.
- **Verify Before Debugging Logic:** Confirm your C++ build didn't reuse a stale binary, your Java `public class` matches the filename, or your Python indentation/types didn't trigger an early error.

### Self-Test Q&A

1. **You evaluate `85 / 2` and `-5 // 2` across C++, Java, and Python. What results do you get?**
   <details><summary>Answer</summary>In C++ and Java, <code>85 / 2</code> performs integer division and yields <code>42</code> (cast one operand to <code>double</code> first to get <code>42.5</code>). In Python, <code>85 / 2</code> yields float <code>42.5</code>, while floor division <code>-5 // 2</code> rounds down toward negative infinity and yields <code>-3</code>.</details>

2. **How do Java (`Student b = a;`), Python (`backup = marks`), and C++ (`vector<int> b = a;`) differ on assignment copying?**
   <details><summary>Answer</summary>In Java and Python, assigning a variable to an object or list only copies the <b>reference</b>—both names point to the same underlying object. In C++, assigning a <code>std::vector</code> by value creates an independent copy unless you explicitly create a reference (<code>vector&lt;int&gt;&amp; b = a;</code>).</details>

3. **Why does reading a line of text right after reading an integer often return an empty string in C++ and Java?**
   <details><summary>Answer</summary>Token-based reads like <code>cin &gt;&gt; age</code> (C++) and <code>input.nextInt()</code> (Java) leave the trailing newline <code>\n</code> in the input buffer, so an immediate <code>getline</code> or <code>nextLine()</code> consumes only that empty remainder. Fix it with <code>getline(cin &gt;&gt; ws, name)</code> in C++ or an extra <code>input.nextLine()</code> in Java.</details>
