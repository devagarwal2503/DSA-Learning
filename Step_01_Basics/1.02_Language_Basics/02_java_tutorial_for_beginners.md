# Java Tutorial for Beginners

> **Sources:** [Read Article](https://takeuforward.org/blogs/programming-languages/java-tutorial-for-beginners?source=strivers-a2z-dsa-sheet)  
> **Step:** Step 1: Learn the Basics | **Module:** 1.02 Language Basics | **Type:** Concept  
> **Key Topics:** `java-basics`, `jvm-jdk-jre`, `data-types`, `control-flow`, `arrays-arraylist`, `oop`, `exception-handling`

---

## 1. Core Intuition & Why It Matters

**Java** is a general-purpose, object-oriented programming language used to build backend services, Android apps, enterprise systems, and competitive/DSA solutions. A Java program is a structured set of instructions that tells the computer how to store values, make decisions, repeat work, and organize logic into reusable **methods** and **classes**.

**Real-World Analogy:** Think of Java like a standardized shipping container system:
- Your **source code** (`.java` file) is the blueprint of goods.
- The **compiler** (`javac`) packs those goods into a universal container format called **bytecode** (`.class` file).
- Any port (operating system: Windows, macOS, Linux) that has a compatible crane—the **JVM (Java Virtual Machine)**—can unload and run that exact same container without repacking it. This is Java's **"Write Once, Run Anywhere"** principle.

---

## 2. Deep-Dive Breakdown

### 2.1 Java Setup: JDK, JRE, JVM & Execution Pipeline

| Term | Full Form | Purpose |
| :--- | :--- | :--- |
| **JDK** | Java Development Kit | Complete toolkit for developing and running Java programs, including the compiler (`javac`), debugger, and JRE. |
| **JRE** | Java Runtime Environment | Contains the JVM plus supporting standard libraries needed to run Java programs. |
| **JVM** | Java Virtual Machine | Executes compiled Java **bytecode** (`.class` files) on the host operating system. |

```text
+-------------------+     javac      +--------------------+      JVM       +------------------+
|   Main.java       | -------------> |    Main.class      | -------------> |  Running Program |
| (Human-readable   |   (Compile)    | (Platform-neutral  |   (Execute)    |  (OS-specific    |
|   Source Code)    |                |     Bytecode)      |                |    Execution)    |
+-------------------+                +--------------------+                +------------------+
```

- **Verification Commands:** Run `java -version` and `javac -version` in your terminal. If either fails, ensure the JDK's `bin` folder is added to your system **`PATH`** environment variable and reopen the terminal.
- **Portability Caveat:** While bytecode is cross-platform, compatibility still depends on having a matching Java version (e.g., Java 21+), required external libraries, and OS-level features.

---

### 2.2 First Java Program & Anatomy

Every standalone Java program needs a class and a `main` method as its entry point. The `public` class name **must** match the filename (Java is case-sensitive: `Main` != `main`).

| Token | Meaning |
| :--- | :--- |
| `public class Main` | Defines a publicly accessible class named `Main` (must live in `Main.java`). |
| `public` | Access modifier allowing external access (so the JVM can invoke `main`). |
| `static` | Ties the method to the class itself rather than an instance, so no object is needed to call it. |
| `void` | Indicates the method returns no value. |
| `main` | Fixed method name where program execution begins. |
| `String[] args` | Array of text arguments passed from the command line when launching the program. |
| `System.out.println(...)` | `System` (built-in class) -> `out` (standard output stream) -> `println` (prints value + newline). |
| `{ }` and `;` | Braces enclose code blocks; semicolons terminate statements. |

**Compile & Run:**
1. `javac Main.java` (produces `Main.class`)
2. `java Main` (runs the class—omit `.class`)

---

### 2.3 Comments, Variables, Data Types & Type Conversion

- **Comments:** `// single-line` and `/* multi-line */` are ignored by the compiler.
- **Variables:** Named storage locations with a strict **data type**.
- **Constants:** Declared with `final` (e.g., `final int PASS_MARK = 40;`). A `final` primitive cannot be reassigned; a `final` object reference cannot be pointed to a different object, though the object's internal state can still change if mutable.

#### Java's 8 Primitive Data Types

| Type | Stores | Example Literal | Notes |
| :--- | :--- | :--- | :--- |
| `byte` | 8-bit whole numbers (`-128` to `127`) | `100` | Memory-compact integers |
| `short` | 16-bit whole numbers (`-32,768` to `32,767`) | `1200` | Rarely used in DSA |
| `int` | 32-bit whole numbers | `85` | Default for counts, marks, indices |
| `long` | 64-bit whole numbers | `3000000000L` | Requires `L` suffix for large literals |
| `float` | 32-bit decimal (limited precision) | `85.5f` | Requires `f` suffix |
| `double` | 64-bit decimal (higher precision) | `85.5` | Default for decimals |
| `char` | Single UTF-16 code unit | `'A'` | Uses single quotes; some emojis need 2 `char`s |
| `boolean` | Logical truth value | `true` / `false` | Exact bit size is JVM-dependent |

- **Reference Types:** `String` (e.g., `"Asha"`) is **not** a primitive—it is a class/reference type pointing to an object.
- **Type Conversion:**
  - **Widening (Automatic):** Smaller type to larger type (e.g., `int` -> `double`: `double d = 85;` becomes `85.0`). Note: converting very large `int`/`long` to `float`/`double` can still lose precision.
  - **Narrowing (Explicit Cast):** Larger type to smaller type (e.g., `int whole = (int) 85.9;` becomes `85`—truncates, does **not** round).

---

### 2.4 Operators & Integer Division

| Group | Operators | Purpose |
| :--- | :--- | :--- |
| **Arithmetic** | `+`, `-`, `*`, `/`, `%` | Math operations (`%` is remainder/modulo) |
| **Comparison** | `==`, `!=`, `<`, `>`, `<=`, `>=` | Compare values, return `boolean` |
| **Logical** | `&&`, `||`, `!` | Logical AND, OR, NOT |
| **Assignment** | `=`, `+=`, `-=`, `*=`, `/=`, `%=` | Assign or compound-update |
| **Unary Inc/Dec** | `++`, `--` | Increase or decrease by `1` |
| **Ternary** | `cond ? val1 : val2` | Inline conditional expression |

- **Integer Division Rule:** Dividing two integers discards the fractional part (`157 / 2` evaluates to `78`). To get `78.5`, cast at least one operand **before** dividing: `(double) totalMarks / studentCount` or divide by `2.0`. Casting after (`(double) (157 / 2)`) yields `78.0` because truncation already occurred.

---

### 2.5 Strings (Immutable Reference Type)

- **Creation:** Double quotes (`String name = "Asha";`) or from a `char[]` (`new String(letters)`).
- **Immutability:** Once created, a `String`'s contents cannot be modified. Operations like concatenation (`+`) or `substring` produce a **new** `String`.
- **Zero-Based Indexing:**
  - `name.length()`: Number of UTF-16 `char` units.
  - `name.charAt(0)`: Character at index `0`.
  - `name.substring(0, 2)`: Characters from index `0` (inclusive) to `2` (exclusive) -> `"As"`.
- **Equality:** Always use `name.equals("Asha")` to compare text content. `==` compares **object references** (memory addresses), not characters.

---

### 2.6 Input and Output (`Scanner` & `BufferedReader`)

- **`Scanner`:** `Scanner input = new Scanner(System.in);`
  - `next()` -> reads one whitespace-delimited token.
  - `nextLine()` -> reads the rest of the current line.
  - `nextInt()` / `nextDouble()` -> reads numeric tokens (throws `InputMismatchException` if non-numeric text is entered).
  - `hasNextInt()` -> safely checks if the next token is a valid integer.
- **Newline Buffer Trap:** `nextInt()` leaves the trailing newline character (`\n`) in the input buffer. If you call `nextLine()` immediately after `nextInt()`, it will read an empty string unless you add an extra `input.nextLine()` to consume the leftover newline.
- **Closing:** `input.close()` closes `System.in` as well—only close it when all input reading is complete.
- **`BufferedReader`:** Faster alternative for competitive programming; reads lines as text, which you parse via `Integer.parseInt("85")`.

---

### 2.7 Control Flow: Conditionals & Loops

- **Conditionals:**
  - `if / else if / else`: Evaluates conditions top-to-bottom and executes the **first** matching branch.
  - `switch (choice)`: Matches discrete values with `case`, `break` (prevents fall-through to the next case), and `default`.
- **Loops:**
  - `for (init; condition; update)`: Best when iteration count is known.
  - `while (condition)`: Checks condition **before** each iteration (0 or more runs).
  - `do { ... } while (condition);`: Checks condition **after** the body (guaranteed **at least 1** run).
  - `break` exits the nearest enclosing loop; `continue` skips to the next iteration.

---

### 2.8 Arrays, 2D Arrays & `ArrayList`

- **Arrays:** Fixed-length containers of a single type (`int[] marks = {85, 72, 91};`).
  - Valid indices: `0` to `marks.length - 1`.
  - **Enhanced `for` loop:** `for (int mark : marks)` iterates over copies of elements—reassigning `mark` does **not** modify the array.
  - **2D Arrays:** Arrays of arrays (`int[][] marks = {{85, 80}, {72, 76}};`). Rows can even have different lengths (jagged arrays).
- **`ArrayList<E>`:** Resizable list from `java.util.ArrayList`.
  - Must use **wrapper classes** (`Integer`, `Double`, `Character`) instead of primitives (`ArrayList<int>` is invalid). Java handles `int` <-> `Integer` conversion automatically (**autoboxing/unboxing**).
  - Key methods: `.add(val)`, `.get(index)`, `.size()`.

**Length/Size Cheat Sheet:**
- Array: `arr.length` (field)
- String: `str.length()` (method)
- ArrayList: `list.size()` (method)

---

### 2.9 Methods, Parameters & Exception Handling

- **Methods:** Reusable named blocks (`static int addMarks(int a, int b)`). **Parameters** are variables in the method signature; **arguments** are actual values passed at the call site. **Scope** restricts local variables/parameters to their enclosing block or method.
- **Exception Handling:**
  - `try { ... }` wraps risky code; `catch (NumberFormatException e) { ... }` handles specific failures; `finally { ... }` runs cleanup code regardless of whether an exception occurred (unless JVM exits abruptly).
  - **Checked Exceptions:** Must be caught or declared with `throws` in the method signature.
  - **Unchecked Exceptions:** Runtime errors (e.g., `NumberFormatException`, `NullPointerException`, `IllegalArgumentException`) without compiler enforcement.
  - `throw` actively raises an exception; `throws` declares that a method may propagate one.

---

### 2.10 Object-Oriented Programming (OOP) Fundamentals

1. **Classes, Objects & Encapsulation:**
   - A **class** is a blueprint; an **object** is an instance created via `new`.
   - **Encapsulation** hides fields using `private` and exposes validated access through getters/setters (`this.name = name;` distinguishes the instance field from the parameter).
2. **Objects, References & Pass-by-Value:**
   - Variables hold **references** to objects, not the objects themselves. `Student alias = first;` makes both variables point to the **same** object in memory.

```text
   Stack Variables                 Heap Memory
  +---------------+             +------------------------+
  | first  -------+-----------> | Student Object 1       |
  +---------------+      +----> | name: "Asha", marks:85 |
  | alias  -------+------+      +------------------------+
  +---------------+
  | second -------+-----------> +------------------------+
  +---------------+             | Student Object 2       |
                                | name: "Ravi", marks:72 |
                                +------------------------+
```

   - **Java is ALWAYS Pass-by-Value:** Primitives pass a copy of their value; objects pass a copy of their **reference**. A method can mutate the referenced object, but reassigning the parameter inside the method does not change the caller's reference.
   - **`null` & GC:** A `null` reference points to no object (calling a method on it throws `NullPointerException`). Unreachable objects are reclaimed automatically by **Garbage Collection**.
3. **Constructor Rules:**
   - Same name as the class, **no return type** (not even `void`).
   - **Default constructor** is auto-generated *only* if you write zero constructors. **Constructor overloading** allows multiple constructors with different parameter lists.
4. **Access Modifiers & `static`:**
   - `public` (everywhere), `protected` (same package + subclasses), *no modifier / package-private* (same package), `private` (same top-level class).
   - `static` members belong to the **class** (shared across all instances; cannot directly access instance fields without an object reference).
5. **Inheritance, Overriding & Polymorphism:**
   - `class Student extends Person` inherits behavior (single direct parent class only). Constructors are not inherited; use `super(...)` to call a parent constructor.
   - **`@Override`:** Subclass replaces a parent instance method. When `Person p = new Student(); p.role();` runs, Java selects `Student`'s `role()` at runtime (**runtime polymorphism**).
   - **Overloading vs. Overriding:** Overloading = same name, different parameter list (return type alone isn't enough). Overriding = subclass redefines an inherited instance method.
6. **Abstraction (`abstract` Classes & `interface`):**
   - **Abstract Class:** Cannot be instantiated directly; can hold fields, constructors, concrete methods, and `abstract` methods (no body). Concrete subclasses must implement all inherited abstract methods.
   - **Interface:** Contract using `implements` (a class can implement **multiple** interfaces). Methods without bodies are implicitly `public abstract`. Modern interfaces can also include `default`, `static`, and `private` methods.

---

## 3. Practical Examples

### Example 1: Input, Integer Division, ArrayList & Exception Handling

```java
import java.util.ArrayList;
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        ArrayList<Integer> marksList = new ArrayList<>();

        System.out.println("Enter student name:");
        String name = input.nextLine();

        System.out.println("Enter two marks (e.g., 85 72):");
        try {
            int m1 = Integer.parseInt(input.next());
            int m2 = Integer.parseInt(input.next());
            marksList.add(m1);
            marksList.add(m2);

            // Cast before dividing to preserve decimal precision
            double average = (double) (marksList.get(0) + marksList.get(1)) / marksList.size();
            System.out.println(name + " Average: " + average);
        } catch (NumberFormatException e) {
            System.out.println("Invalid input: marks must be whole numbers.");
        } finally {
            input.close();
        }
    }
}
```

### Example 2: Encapsulation, Inheritance, Polymorphism & Interfaces

```java
interface Result {
    String status(); // implicitly public abstract
}

abstract class Person {
    abstract String role();
}

class Student extends Person implements Result {
    private String name;
    private int marks;

    Student(String name, int marks) {
        this.name = name;
        setMarks(marks);
    }

    public int getMarks() {
        return marks;
    }

    public void setMarks(int newMarks) {
        if (newMarks < 0 || newMarks > 100) {
            throw new IllegalArgumentException("Marks must be from 0 to 100.");
        }
        this.marks = newMarks;
    }

    @Override
    String role() {
        return "Student";
    }

    @Override
    public String status() {
        return marks >= 40 ? "Pass" : "Fail";
    }
}

public class Main {
    public static void main(String[] args) {
        Person person = new Student("Asha", 85);
        System.out.println(person.role()); // Runtime polymorphism -> "Student"

        Result res = (Student) person;
        System.out.println(res.status());  // Interface dispatch -> "Pass"
    }
}
```

---

## 4. Common Pitfalls & Misconceptions

| Mistake | Why It Fails | Correct Approach |
| :--- | :--- | :--- |
| Filename != `public` class name | Compile-time error (`Main` must be in `Main.java`). | Always match filename and `public class` name exactly (case-sensitive). |
| Comparing strings with `==` | Checks if two references point to the same object, not text equality. | Use `str1.equals(str2)`. |
| Integer division `total / count` | Both `int` operands truncate the decimal before assignment/printing. | Cast an operand first: `(double) total / count`. |
| `nextLine()` right after `nextInt()` | `nextInt()` leaves `\n` in the buffer; `nextLine()` consumes that empty line. | Call an extra `input.nextLine()` to clear the buffer before reading the next line. |
| Uninitialized local variables | Local variables have no default values (unlike class fields/arrays). | Always initialize local variables before reading them. |
| Thinking `Student b = a;` copies object | Only copies the reference; mutating `b` mutates `a`'s object too. | Construct a new object (`new Student(...)`) when independent state is needed. |
| Thinking `final` makes objects immutable | `final` only locks the reference variable, not the object's fields. | Make fields `private` without setters for true immutability. |
| `ArrayList<int>` | Java generics only accept reference types, not primitives. | Use wrapper class `ArrayList<Integer>`. |

**Three Error Categories:**
- **Compile-time error:** Caught by `javac` (e.g., missing `;`, type mismatch).
- **Runtime exception:** Crashes during execution if unhandled (e.g., `ArrayIndexOutOfBoundsException`, `NullPointerException`).
- **Logic error:** Compiles and runs cleanly, but produces the wrong answer.

---

## 5. Quick Revision Summary

- **Execution Flow:** `.java` source -> `javac` -> `.class` bytecode -> `JVM` executes across platforms.
- **Primitives vs. References:** 8 primitives store raw values; reference variables (`String`, arrays, objects) store memory addresses. Java is **always pass-by-value** (passing a copy of the value or a copy of the reference).
- **Core Gotchas:** Use `.equals()` for `String`s, cast before integer division, use `Integer` in `ArrayList<Integer>`, and remember `.length` (array) vs `.length()` (String) vs `.size()` (ArrayList).
- **OOP Pillars:** Encapsulation (`private` + getters/setters), Inheritance (`extends`), Polymorphism (`@Override` + dynamic dispatch), Abstraction (`abstract` classes for shared state/code vs `interface` for shared capabilities).

<details>
<summary>Self-Test Q1: What does `(double) (157 / 2)` output vs `(double) 157 / 2`?</summary>

- `(double) (157 / 2)` outputs `78.0` because `157 / 2` is evaluated first using integer division (`78`), and only then cast to `double`.
- `(double) 157 / 2` outputs `78.5` because `157` is cast to `double` *before* division, promoting `2` to `2.0`.

</details>

<details>
<summary>Self-Test Q2: Why does `ArrayList&lt;int&gt;` fail to compile, and how do you fix it?</summary>

Java collections and generics require **reference types** as type arguments, not primitives. Fix it by using the `Integer` wrapper class: `ArrayList<Integer> list = new ArrayList<>();`. Java handles `int` <-> `Integer` conversion automatically via autoboxing.

</details>

<details>
<summary>Self-Test Q3: If `Student a = new Student("Asha", 85);` and `Student b = a;`, what happens when `b.setMarks(90)` is called?</summary>

`a.getMarks()` will also return `90`. `b = a` copies the **reference**, not the object, so both `a` and `b` point to the exact same `Student` instance on the heap.

</details>