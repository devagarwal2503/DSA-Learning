# Python Tutorial for Beginners

> **Sources:** [Read Article](https://takeuforward.org/blogs/programming-languages/python-tutorial-for-beginners?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 01 - Learn the Basics | **Module:** 1.02 Language Basics | **Type:** Concept  
> **Key Topics:** `python-setup`, `syntax`, `data-types`, `control-flow`, `collections`, `functions`, `oop-basics`

---

## 1. Core Intuition & Why It Matters

**Python** is a high-level, general-purpose programming language designed around readability. Whether you are automating tasks, building web backends, analyzing data, or writing DSA solutions, Python's clean, English-like syntax lets you focus on **problem-solving logic** rather than verbose boilerplate.

**Real-World Analogy:** Think of programming languages like vehicles. C++ is a manual race car—you control every gear and memory allocation for maximum raw speed. Python is a modern automatic car—it handles memory management and low-level details under the hood so you can reach your destination faster with fewer syntax errors.

---

## 2. Deep-Dive Breakdown

### 2.1 Environment Setup & Execution Model

Three tools work together when you write and run Python:

| Tool | Purpose |
| --- | --- |
| **Python Interpreter** | Software that reads and executes Python code. |
| **Code Editor** | Workspace for writing, linting, and formatting code (e.g., VS Code, IDLE). |
| **Terminal** | Command-line interface used to launch programs and manage environments. |

- **CPython:** The standard Python implementation. It automatically compiles your `.py` source code into **bytecode** (an internal instruction set) and executes it via its runtime.
- **Installation & Verification:**
  - **Windows:** Install via the Python Install Manager (ensure Python is added to `PATH`, the list of folders searched for commands). Check with `python --version` or `py --version`.
  - **macOS:** Use the official macOS installer. Check with `python3 --version`.
  - **Linux (Ubuntu/Debian):** Run `sudo apt update && sudo apt install python3-full`. Check with `python3 --version`.
  - A `command not found` error means Python is either missing or not in your system `PATH`.
- **Editor Setup (VS Code):** Install the **Python** extension by Microsoft, open the Command Palette, and run **Python: Select Interpreter**. Enable **linting** (flags typos/style issues like `prnt` before running) and **formatting** (auto-aligns spacing; does not fix logic bugs).
- **Two Execution Modes:**
  1. **Interactive Mode:** Run `python` (Windows) or `python3` (macOS/Linux) to enter the `>>>` prompt. Evaluates expressions immediately (e.g., `>>> 2 + 3` prints `5`). Exit with `exit()`.
  2. **Script Mode:** Save code in a `.py` file (e.g., `main.py`) and run `python main.py` or `python3 main.py`. Expressions like `2 + 3` are not displayed unless wrapped in `print(2 + 3)`.
- **Virtual Environments (`.venv`):** Isolate project packages managed by `pip` so different projects do not clash.
  - Create: `python -m venv .venv` (or `python3 -m venv .venv`), where `-m` runs `venv` as a module.
  - Run with `.venv`: `.\.venv\Scripts\python.exe main.py` (Windows) or `.venv/bin/python main.py` (macOS/Linux).

### 2.2 Comments, Indentation, Variables & Data Types

- **Comments:** Start with `#` and run to the end of the line. Triple-quoted strings (`"""..."""`) are string literals, not special comments—when placed first inside a module, class, or function, they act as **docstrings**.
- **Indentation:** Python uses leading spaces (conventionally **4 spaces** per level) to group statements into **blocks** (conditions, loops, functions, classes). Never mix tabs and spaces.
- **Variables & Dynamic Typing:** Variables are names bound to values via `=`. Python is **dynamically typed**: you do not declare types upfront, and a variable can be reassigned to a different type later.
  - Case-sensitive (`marks` != `Marks`).
  - Cannot start with a digit or use reserved keywords (`if`, `for`, `class`).
  - Never shadow built-in names like `list` or `str`.
  - Constants use `UPPER_SNAKE_CASE` by convention (e.g., `PASS_MARK = 40`), though Python does not enforce immutability.

| Type | Stores | Example |
| --- | --- | --- |
| `int` | Whole numbers | `85` |
| `float` | Floating-point decimals | `85.5` |
| `str` | Text | `"Asha"` |
| `bool` | Truth values | `True`, `False` |
| `NoneType` | Absence of a value | `None` |

### 2.3 Input, Type Conversion & File Redirection

- `input()` always reads a line from standard input and returns a **`str`**.
- Convert explicitly when numeric values are needed:
  - `int("85")` -> `85`
  - `float("85.5")` -> `85.5`
  - `str(85)` -> `"85"`
  - `int(85.9)` -> `85` (truncates toward zero, does not round)
  - `int("85.5")` -> raises `ValueError` (string is not a valid integer literal)
- **Terminal I/O Redirection** (Command Prompt / Bash / Zsh; not directly supported in PowerShell):
  - `python3 main.py < input.txt > output.txt` reads input from `input.txt` and overwrites `output.txt` with the program's output.

### 2.4 Numbers & Operators

| Operator | Purpose | Example | Result |
| --- | --- | --- | --- |
| `+` / `-` / `*` | Add / Subtract / Multiply | `85 + 72` | `157` |
| `/` | True division (always `float`) | `157 / 2` | `78.5` |
| `//` | Floor division (rounds down) | `-5 // 2` | `-3` |
| `%` | Remainder (modulo) | `157 % 2` | `1` |
| `**` | Exponentiation | `2 ** 3` | `8` |

- Use parentheses `(...)` to control precedence: `(85 + 72) / 2`.
- **Augmented assignment:** `marks += 5`, `marks -= 5`, `marks *= 2`. Python has **no** `++` or `--` operators.
- **Floating-point precision:** Binary floating-point arithmetic cannot represent every decimal exactly, so small rounding differences can occur.

### 2.5 Strings, Indexing, Slicing & Methods

Strings are **immutable** sequences of characters enclosed in single or double quotes.

- **Formatting:** Use **f-strings** (`f"{name}: {marks}"`) or format specifiers like `f"{78.5:.2f}"` -> `"78.50"`.
- **Operations:** Concatenation (`+`), repetition (`"-" * 3` -> `"---"`), length (`len(name)`).
- **Indexing & Slicing:** Zero-based indexing from the left; negative indexing from the right (`name[-1]` is the last character). In `s[start:stop]`, `start` is **inclusive** and `stop` is **exclusive**.
- **Common Methods** (return new strings without modifying the original):
  - `.upper()`, `.lower()`, `.strip()` (removes surrounding whitespace)
  - `.replace("Sen", "Rao")`
  - `.find("Sen")` (returns first index or `-1` if not found)
  - `.split()` (returns a `list` of substrings)
- **Escape Sequences:** `\n` (newline), `\t` (tab), `\\` (backslash), `\"` (double quote), `\'` (single quote).

### 2.6 Conditions, Indentation Blocks & Logical Operators

Comparison operators: `==`, `!=`, `<`, `>`, `<=`, `>=`. (`=` assigns; `==` compares values, while `is` compares object identity such as `x is None`.)

```mermaid
flowchart TD
    A["marks = 85"] --> B{"if marks >= 40:"}
    B -- "True (4-space indent)" --> C["print('Pass')"]
    B -- "False (else, 4-space indent)" --> D["print('Fail')"]
    C --> E["print('Done') (unindented)"]
    D --> E
```

- **Logical Operators:** `and`, `or`, `not`. Both `and` and `or` use **short-circuit evaluation** (e.g., `name != "" and name[0] == "A"` safely skips indexing if `name` is empty).
- **Chained Comparisons:** `0 <= marks <= 100` checks both bounds cleanly.
- **Truthy & Falsy Values:** `None`, `0`, and empty collections (`""`, `[]`, `{}`) evaluate to `False`; non-empty values (even the string `"False"`) evaluate to `True`. Note that `and`/`or` can return one of their operands rather than a strict `bool`.
- **Conditional Expression (Ternary):** `status = "Pass" if marks >= 40 else "Fail"`.

### 2.7 Collections: Lists, Tuples, Sets & Dictionaries

| Collection | Example | Ordered? | Mutable? | Key Trait |
| --- | --- | --- | --- | --- |
| **List** | `[85, 72, 91]` | Yes | Yes | Dynamic array; supports indexing/slicing/duplicates |
| **Tuple** | `("Asha", 85)` | Yes | No | Fixed positions; elements inside may still be mutable |
| **Set** | `{85, 72, 91}` | No | Yes | Unique elements only; no positional indexing |
| **Dictionary** | `{"name": "Asha", "marks": 85}` | Yes (3.7+) | Yes | Key-value pairs; keys must be unique & hashable |

![Python List Indexing, Slicing & Reference Semantics](./assets/03_python_list_slicing_aliasing.svg)

> [!TIP]
> Slice ranges `[start:stop]` are always half-open (`start` included, `stop` excluded), matching `range(start, stop)` and keeping slice length equal to `stop - start`.

- **List Copying Pitfall:** `backup = marks` only copies the **reference** (both names point to the same list). Use `backup = marks.copy()` for a **shallow copy** (new outer list, though nested mutable objects are still shared).
- **Dictionaries:** `student["missing"]` raises `KeyError`. Use `student.get("grade", "Not assigned")` for a safe fallback. Keys must be **hashable** (`str`, `int`, `tuple` of immutables work; `list` does not).
- **Empty Set:** Always use `set()`, because `{}` creates an empty **dictionary**.

### 2.8 Loops, Loop Control & Comprehensions

- **`for` Loop:** Iterates over any **iterable** (`list`, `str`, `tuple`, `dict`, `range`).
  - `range(start, stop, step)`: `start` is inclusive, `stop` is exclusive. `range(3)` yields `0, 1, 2`; `range(1, 4)` yields `1, 2, 3`.
- **`while` Loop:** Repeats while condition is `True`. Interrupt infinite loops in the terminal with `Ctrl+C`.
- **Control Statements:**
  - `break`: Exits the nearest enclosing loop immediately.
  - `continue`: Skips the rest of the current iteration and moves to the next.
  - `pass`: No-op placeholder where syntax requires a statement (does **not** skip the iteration).
- **Loop `else`:** Executes only if the loop completes **normally** (without hitting `break`), including when the iterable is empty.
- **Nested Loops:** Inner loop runs completely for every single step of the outer loop.
- **List Comprehensions:** Compact syntax to build a new list without mutating the original:
  - `high_marks = [mark for mark in marks if mark >= 75]`

### 2.9 Functions, Arguments & Scope

- Defined with `def`. **Parameters** are names in the definition; **arguments** are values passed at the call site.
- Supports **default values** (`def has_passed(marks, pass_mark=40):`) and **keyword arguments** (`has_passed(marks=35, pass_mark=40)`).
- `return` sends a value back to the caller and exits the function; omitting `return` returns `None`. (`print()` only displays output—it does not return a value.)
- **Variadic Arguments:** `*marks` collects extra positional arguments into a `tuple`; `**kwargs` collects extra keyword arguments into a `dict`.
- **Scope & Mutability:** Names assigned inside a function are local. Mutating a passed `list` affects the caller's list, whereas reassigning the parameter only rebinds the local name.
- **Mutable Default Argument Trap:** Default values are evaluated **once** at function definition time. Never write `def add_item(items=[]):`—the list will be shared across calls. Use `items=None` and initialize `items = []` inside the function.

> [!WARNING]
> **Mutable Default Trap Fix:**
> ```diff
> - def add_mark(mark, marks=[]):
> + def add_mark(mark, marks=None):
> +     if marks is None:
> +         marks = []
>       marks.append(mark)
>       return marks
> ```

### 2.10 Errors, Exceptions, Modules & File I/O

- **Syntax Errors** violate Python grammar (e.g., missing `:`) and prevent execution. **Exceptions** occur at runtime.
- **`try / except / else / finally`:**
  - `try`: Code that might fail.
  - `except ValueError`: Handles that specific exception.
  - `else`: Runs only if `try` succeeded with no exception.
  - `finally`: Runs on exit regardless of whether an exception occurred or was handled (cleanup; only skipped on abrupt process termination).
- **Common Exceptions:** `NameError` (undefined name), `TypeError` (incompatible types), `ValueError` (right type, bad value), `IndexError` (out-of-bounds sequence index), `KeyError` (missing dict key), `ZeroDivisionError` (division by zero).
- **Traceback:** Stack trace showing how the exception propagated; the final line names the exception and message.
- **Modules & Standard Library:** Reuse `.py` files via `import statistics` (`statistics.mean(marks)`) or `from statistics import mean` (`mean(marks)`).
- **File I/O:** Use the `with` context manager so files close automatically even if an exception occurs. Relative paths resolve from the current working directory.
  - Modes: `"r"` (read), `"w"` (write/overwrite), `"a"` (append). Always specify `encoding="utf-8"`.

### 2.11 Object-Oriented Programming (OOP) Basics

- **Class:** Blueprint defining a type of object.
- **Object:** An instance created from a class.
- **Attribute:** Data stored on an object (`self.name`).
- **Method:** Function defined inside a class (`def has_passed(self):`).
- **`__init__`:** Initializer method called automatically when creating an instance (`Student("Asha", 85)`).
- **`self`:** Refers to the current instance; written as the first parameter of instance methods and passed automatically.
- Python also supports **inheritance** (extending a parent class) and **overriding** (redefining an inherited method in a child class).

---

## 3. Practical Examples

### 3.1 Core Features Combined (Collections, Loop `else`, Exception Handling, File I/O & OOP)

```python
from statistics import mean


class Student:
    """Represents a student with a name and list of marks."""

    def __init__(self, name, marks):
        self.name = name
        self.marks = marks

    def has_passed_all(self, pass_mark=40):
        for mark in self.marks:
            if mark < pass_mark:
                return False
        return True


# 1. List comprehension & loop-else check
marks = [85, 72, 91]
high_marks = [m for m in marks if m >= 75]  # [85, 91]
print(f"High marks: {high_marks}, Average: {mean(marks):.2f}")

for mark in marks:
    if mark < 40:
        print("Failing mark found")
        break
else:
    # Runs only if the loop completes without hitting break
    print("All students passed")

# 2. Exception handling
try:
    score = int("eighty")
except ValueError:
    print("Marks must be a whole number.")
else:
    print(score)
finally:
    print("Check complete.")

# 3. File I/O with context manager
with open("student.txt", "w", encoding="utf-8") as file:
    file.write("Asha: 85\n")

with open("student.txt", "r", encoding="utf-8") as file:
    print(file.read(), end="")

# 4. OOP usage
student = Student("Asha", marks)
print(student.name, student.has_passed_all())
```

### 3.2 Short Practice Tasks (Solved)

```python
# Task 1: Calculate the average of 85 and 72 -> 78.5
avg = (85 + 72) / 2
print(avg)

# Task 2: Check whether 101 is within valid marks range [0, 100] -> False
is_valid = 0 <= 101 <= 100
print(is_valid)

# Task 3: Check whether 72 is even using % -> True
is_even = (72 % 2 == 0)
print(is_even)

# Task 4: Find the total of [85, 72, 91] using a function -> 248
def total_marks(scores):
    return sum(scores)

print(total_marks([85, 72, 91]))
```

---

## 4. Common Pitfalls & Misconceptions

| Mistake | Why It Happens / Correction |
| --- | --- |
| Missing `:` after `if`, `for`, `while`, `def`, `class` | Block headers in Python must end with a colon. |
| Inconsistent indentation | Mixing tabs and spaces or misaligning statements triggers `IndentationError`. |
| Treating `input()` as a number | `input()` returns a `str`; wrap in `int()` or `float()`. |
| Using `=` instead of `==` | `=` is assignment; `==` is value comparison. |
| Using `is` to compare values | `is` checks **object identity** (same memory object), not equality. Use `==` for values and `is` for `None`. |
| Expecting `range(1, 4)` to include `4` | The stop boundary is always **exclusive** (`range(1, 4)` yields `1, 2, 3`). |
| Assuming `b = a` copies a list | Both variables reference the same list; use `a.copy()` for a shallow copy. |
| Confusing `print()` and `return` | `print()` outputs to the console and returns `None`; `return` sends a value back to the caller. |
| Using `[]` as a default function argument | Mutable defaults are shared across calls; use `None` and create `[]` inside the function. |

---

## 5. Quick Revision Summary

- **Execution & Structure:** CPython compiles `.py` scripts to bytecode; blocks are defined strictly by **4-space indentation** and `:` headers.
- **Dynamic & Strong Typing:** Variables do not need type declarations, but incompatible operations still raise `TypeError` (e.g., `input()` must be cast with `int()`/`float()`).
- **Slicing & Ranges:** Both `seq[start:stop]` and `range(start, stop)` include `start` and **exclude** `stop`.
- **Mutability Matters:** `list`, `dict`, and `set` are mutable (use `.copy()` to avoid aliasing); `str` and `tuple` are immutable.
- **Safe Patterns:** Use `dict.get(key, default)` to avoid `KeyError`, `with open(...)` for safe file handling, and `None` instead of `[]` for default parameters.

### Self-Test Questions

1. **What is the output of `-5 // 2` and `list(range(1, 4))`?**
   <details><summary>Answer</summary><code>-5 // 2</code> evaluates to <code>-3</code> because floor division rounds down toward negative infinity. <code>list(range(1, 4))</code> evaluates to <code>[1, 2, 3]</code> because the stop boundary <code>4</code> is excluded.</details>

2. **Why does `x = {}` followed by `x.add(10)` raise an `AttributeError`?**
   <details><summary>Answer</summary><code>{}</code> creates an empty <b>dictionary</b>, not a set. Dictionaries do not have an <code>.add()</code> method. Use <code>set()</code> to create an empty set.</details>

3. **What happens if you pass a mutable list `[]` as a default argument in a function definition?**
   <details><summary>Answer</summary>Default arguments are evaluated once when the function is defined, not on each call. Every call that omits the argument will share and mutate the exact same list object. Always use <code>None</code> as the default and create a new list inside the function body.</details>