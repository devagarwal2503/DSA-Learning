# Fundamentals of Programming & Computer Architecture

[Watch video on YouTube](https://www.youtube.com/watch?v=Wr_P53PRBMU)

---

## Overview & Core Concepts

Welcome to Striver's A2Z DSA Sheet! This module introduces the fundamental concepts of computing, computer architecture, programming, and why programming languages and data structures exist.

### 1. What is Programming?
- **Definition**: Programming is nothing but **ordered instructions**. 
- **Key Insight**: The sequence/order of instructions is critical. Executing instructions out of order will fail to achieve the desired result (e.g., cooking rice requires washing $\rightarrow$ adding water $\rightarrow$ heating $\rightarrow$ serving. Heating raw dry rice first will not work).

### 2. What is a Computer?
- **Definition**: A fast, obedient machine that executes millions of stored instructions at extremely high speeds.
- **Crucial Limitation**: Computers **lack human common sense**. They blindly follow instructions given by the programmer. Precision and edge-case handling are entirely the responsibility of the programmer.

### 3. Hardware vs. Software
- **Hardware**: Physical components (Screen, keyboard, mouse, CPU, memory chips, battery, camera, storage, wires).
- **Software**: Non-physical stored programs and instructions (Operating system, WhatsApp, YouTube, browsers).
- *Analogy*: Hardware is the human body; Software is the brain providing instructions and behavior.

---

## Computer Architecture: CPU, RAM, & Storage

Understanding how computer components interact is vital for writing efficient software and understanding time/space complexities later in DSA.

```
[ Storage (HDD/SSD) ] <---(Slow / Persistent)---> [ Operating System ]
        |
   (Loads App/Data)
        v
   [ RAM (Temporary / Fast) ] <---(Fast / Active)---> [ CPU (Processor) ]
        |
        v
   [ Screen / Output ]
```

1. **Storage (HDD / SSD / External Disk)**:
   - Persistent and permanent storage.
   - Holds all application code, images, galleries, and files even when the system is powered off.
2. **Random Access Memory (RAM)**:
   - Temporary, volatile working memory.
   - Operating systems load active application code and required data from storage into RAM so the CPU can execute instructions rapidly. Accessing storage directly is slow (high latency); accessing RAM is extremely fast.
3. **Central Processing Unit (CPU)**:
   - The brain of the computer that performs calculations, logical operations, and executes instructions stored in RAM.

---

## Programs, Bugs, & Debugging

- **Program**: A step-by-step set of instructions instructing a computer what to do.
- **Bug**: A defect in the program causing wrong or unexpected behavior (e.g., crashing apps, incorrect website output, infinite loops).
- **Debugging**: The systematic process of finding and fixing bugs:
  1. **Observe**: Notice incorrect behavior (e.g., bad taste in chai).
  2. **Reproduce**: Re-run the exact steps to recreate the issue consistently.
  3. **Inspect**: Step through the instructions/code to identify the exact faulty line.
  4. **Fix & Verify**: Correct the logic and re-run to verify the output.

---

## Why Programming Languages Exist

- **Machine Level**: Computers only understand binary instructions (`0`s and `1`s), which is impractical for humans to write complex software in.
- **Abstractions**: Programming languages (C++, Java, Python, etc.) provide human-readable abstractions (functions, classes, loops) that hide low-level complexity.
- **Translators (Compilers / Runtimes)**: Act as translators between human-readable code and machine-executable binary instructions.

---

## Key Takeaways

1. **Precision Matters**: Computers do not have common sense; you must account for all edge cases.
2. **RAM vs Storage**: RAM is fast and temporary; Storage is slow and permanent.
3. **Abstraction**: High-level languages allow us to build complex systems without worrying about low-level hardware register manipulation.
4. **DSA Journey**: Learning a programming language is just the tool; Data Structures & Algorithms (DSA) is about mastering problem-solving and writing efficient, optimized instructions.