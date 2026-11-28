# C++ Engine Deployment Guide
> **Status: Completed — Certified (November 28, 2026)**
> **Course:** [Beginning C++ Programming - From Beginner to Beyond (46h)](https://www.udemy.com/course/beginning-c-plus-plus-programming/)
> **Certificate:** [UC-a66b007c-eb33-4db9-abec-48da407dbb08](https://ude.my/UC-a66b007c-eb33-4db9-abec-48da407dbb08)

To initialize the logic engine within the Ubuntu (WSL2) environment, the engineering team (me) utilizes a standardized deployment architecture featuring an isolated binary directory for optimal workspace hygiene.

---

## 1. AI-Assisted Development & Code Verification

The vast majority of the C++ code in this repository was written manually by the author.

LLMs were used as development and review tools rather than as replacements for implementation or understanding.

The general development workflow is:

**Human implementation → LLM review → Human verification → Final code**

Code may be reviewed by LLMs for:

- Potential bugs or edge cases
- C++ language correctness
- Code quality and readability
- Alternative implementations
- Performance and algorithmic complexity considerations
- Modern C++ practices (C++17 / C++20)
- Potential undefined behavior
- Opportunities for improvement

The resulting suggestions are then manually reviewed and cross-checked by the author before being accepted.

Comments and documentation may also be created or refined with LLM assistance. Simple initial comments may be written by the author and subsequently reviewed or improved by an LLM, with final human verification.

### Human Understanding Requirement

LLM-generated suggestions are **not treated as authoritative**.

Particularly in languages such as C++, developers should understand what their code does before considering it ready for deployment.

This is especially important when dealing with concepts such as:

- Memory management and alignment
- Object lifetime and RAII
- Ownership and smart pointers
- References and raw pointers
- Copy and move semantics (L-values vs. R-values)
- Constructors, destructors, and virtual dispatch
- Undefined behavior
- Function and class templates
- STL containers, iterators, ranges, and algorithmic complexity
- Functors and closures (Lambda expressions)
- Unscoped and type-safe scoped enumerations (`enum class`)
- Compilation, preprocessing, and linking
- Runtime behavior

The objective is therefore not merely to produce code that compiles or passes a test.

The objective is to understand **what the code does, why it works, and what its relevant consequences are**.

Final responsibility for the code remains with the human author.

---

## 2. Compilation Protocols

The human-readable C++ source code must be translated into an executable binary using the GNU C++ compiler (`g++`).

Two primary deployment methods are supported.

### Method A: Manual Payload Routing (Direct CLI)

Utilize this for one-off scripts or quick experimentation.

Replace `<filename>` with the target source file:

```bash
g++ -std=c++20 <filename>.cpp -o bin/<filename>
```

> **Architecture Note:** The `-o bin/<filename>` flag explicitly routes the compiled executable into the dedicated `bin/` directory. This isolates binaries from source code, preventing workspace clutter and keeping generated artifacts separated from version-controlled source files.

For full compiler diagnostics and debugging symbols, compilation can be performed with warning and debug flags:

```bash
g++ -std=c++20 -Wall -Wextra -g <filename>.cpp -o bin/<filename>
```

---

### Method B: Automated Orchestration (Makefile)

For standardized builds and multi-file projects, utilize the automated `make` pipeline.

The repository Makefile enforces the configured C++20 standard, compiler diagnostics, and debug symbols:

```bash
make
```

---

## 3. System Execution

Upon successful compilation, the generated executable can be launched directly from the Ubuntu environment.

Unix-based systems require the relative path to be explicitly specified when executing a binary located in the current workspace:

```bash
./bin/<filename>
```

A successful compilation confirms that the compiler accepted the program according to the configured language rules and diagnostics.

It does **not** guarantee that the program is free from:

- Logic errors
- Runtime errors
- Undefined behavior
- Incorrect assumptions
- Performance issues
- Incorrect output

Compilation is therefore only one stage of the verification process.

---

## 4. Workspace Maintenance — The Clean Routine

To ensure that stale binaries do not interfere with development, the environment can be fully purged.

This simulates a clean rebuild by removing generated binaries from the `bin/` directory:

```bash
make clean
```

A clean build can subsequently be performed with:

```bash
make clean && make
```

This ensures that the executable is generated from the current source tree rather than relying on previously generated artifacts.

---

## 5. Engineering Specifications

The deployment profile utilizes the following architectural constraints:

| Component | Specification |
| --- | --- |
| **Language** | C++ |
| **Standard** | ISO C++20 (`-std=c++20`) |
| **Compiler** | GNU C++ (`g++`) |
| **Build System** | GNU Make |
| **Diagnostics** | `-Wall`, `-Wextra`, `-g` |
| **Binary Path** | `./bin/` |
| **Environment** | Linux Ubuntu (WSL2) |
| **Source Control** | Git & GitHub CLI (`gh`) |

---

## 6. Development Philosophy

This repository serves as a learning and experimentation environment.

The goal is not simply to make programs work, but to understand the language and the underlying engineering concepts.

C++ provides a particularly good environment for this approach because relatively small pieces of code can expose important concepts involving:

- Compilation and linking
- Stack vs. Heap memory layout
- Object lifetime and RAII
- Value categories and move semantics
- Ownership and resource management
- Zero-cost abstractions
- Performance and cache locality
- The Standard Template Library (STL)
- Hardware-level behavior

Newer language and standard-library features are also used when appropriate.

Although the primary course material associated with this repository targets C++14/C++17, the repository itself uses **C++20** where useful.

For example, C++20 ranges, views, and modern container idioms may be used even when the underlying programming concept was originally introduced using older C++ syntax.

The purpose is to understand both the underlying concept and the modern way of expressing it.

---

## 7. Verification Principle

Before code is considered ready, the following principle applies:

> **If you cannot explain what the code does, you should not deploy it.**

AI assistance can accelerate development, identify potential problems, and provide alternative perspectives.

It does not replace understanding.

The final code must therefore remain explainable by the human who wrote and accepted it.

---

## 8. Repository Intent

This repository serves as a public record of the author's progression through Modern C++.

The exercises and implementations are made available so that other developers and learners can:

- Inspect the solutions
- Study alternative approaches
- Compare implementations
- Experiment with the code
- Use the repository as a learning reference

Feel free to take inspiration from the implementations, modify them, break them, improve them, and most importantly, **understand them**.

---

## 9. Course Context, Completion & C++20 Adaptation

This repository was built while completing **["Beginning C++ Programming - From Beginner to Beyond"](https://www.udemy.com/course/beginning-c-plus-plus-programming/)** (46 total hours) by Dr. Frank Mitropoulos and Tim Buchalka's Learn Programming Academy.

- **Completion Date:** November 28, 2026
- **Course URL:** [udemy.com/course/beginning-c-plus-plus-programming](https://www.udemy.com/course/beginning-c-plus-plus-programming/)
- **Certificate ID:** `UC-a66b007c-eb33-4db9-abec-48da407dbb08`
- **Verification URL:** [ude.my/UC-a66b007c-eb33-4db9-abec-48da407dbb08](https://ude.my/UC-a66b007c-eb33-4db9-abec-48da407dbb08)

While the original course curriculum focuses heavily on foundational Modern C++ (C++14 and C++17) to match industry standards, this repository deliberately adopts **C++20** features, automated build systems (`Makefile`), defensive input parsing, and strict compiler diagnostics.

The exercises contained here solve the instructor's challenges while frequently extending into custom architectures, modular header-only designs, and modern C++ standard library utilities beyond the base material.

---

## 10. Repository Structure

The workspace is organized chronologically by course sections, progressing from low-level fundamentals to advanced Object-Oriented Programming, the Standard Template Library (STL), functional patterns, and type-safe enumerations:

- `section_4` to `section_12`: Language Fundamentals (Control Flow, Arrays, `std::vector`, C-Style & `std::string`, Functions, Raw Pointers, References, and Dynamic Memory Allocation).
- `section_13`: Object-Oriented Programming (Classes, Encapsulation, Constructors/Destructors, Copy & Move Semantics, `const` Correctness, `static` Members, and Friends).
- `section_14`: Operator Overloading (Member vs. Non-Member Overloads, Copy/Move Assignment, Stream Insertion/Extraction).
- `section_15`: Inheritance (Base & Derived Hierarchies, Constructor/Destructor Chaining, Copy/Move with Inheritance, Method Redefinition).
- `section_16`: Polymorphism (Dynamic Binding, `virtual` Functions, `override`/`final` Specifiers, Pure Virtual Functions, Abstract Classes & Interfaces).
- `section_17`: Smart Pointers (RAII, `std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`, Custom Deleters).
- `section_18`: Exception Handling (Stack Unwinding, User-Defined Exception Hierarchies, `noexcept`, `std::exception`).
- `section_19`: I/O and Streams (Stream Manipulators, File I/O via `std::ifstream`/`std::ofstream`, String Streams via `std::istringstream`/`std::ostringstream`).
- `section_20`: Standard Template Library (`standard_template_library/` — Function & Class Templates, Custom Generic `Array<T, N>`, Iterators, STL Algorithms, Sequence Containers [`std::array`, `std::vector`, `std::deque`, `std::list`, `std::forward_list`], Associative Containers [`std::set`, `std::map`], Container Adaptors [`std::stack`, `std::queue`, `std::priority_queue`], and all 4 Section Challenges).
- `section_21`: Lambda Expressions (`lambdas/` — Function Objects/Functors, Stateless & Stateful Lambda Expressions, Capture Lists, and STL Algorithm Integration).
- `section_23`: Enumerations (`enumerations/` — Unscoped Enumerations, Scoped Enumerations [`enum class`], Nested Class Enumerations, `std::underlying_type_t`, Stream Insertion/Extraction, and Runtime Validation).

Each section contains its own isolated implementation files and, where applicable, custom Makefiles for binary orchestration.