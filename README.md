# Zenith 🌌

A fast, lightweight, dependency-free terminal text editor written from scratch in C++17. Zenith interfaces directly with the terminal layer using POSIX `termios` to shift input into raw processing mode, rendering complex syntax rules through modern data structures and custom VT100 ANSI engines.

Built deliberately as an architectural exploration of systems-level programming, buffer management, and event-driven patterns.

## Features

*   **POSIX Raw Terminal IO Engine:** Zero external library wrapper dependencies (No `ncurses`). Direct bitwise flags override terminal canonical abstractions.
*   **Encapsulated Core Text Buffer Layout:** Dynamic vector-backed memory model designed to coordinate window geometry transformations and dynamic scrolling parameters seamlessly.
*   **Symmetric Undo/Redo System:** Implements an atomic, transaction-safe **Command Pattern** using synchronized inverse action stacks.
*   **RegEx Syntax Highlighting Driver:** A regex parsing system that processes code buffers into distinct visual lexical scopes using inline ANSI styling colors.

---

## Architectural Breakdown

Zenith decouples system-level standard inputs from the render pipeline by utilizing an explicit data layout map:
