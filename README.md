# Simple C++ Calculator

A lightweight desktop calculator built with **C++ and the Win32 API**.

The application provides a simple graphical interface for performing basic arithmetic operations. It uses native Windows controls and requires no external libraries or frameworks.

## Features

- Basic arithmetic operations: addition, subtraction, multiplication, and division.
- Decimal number support.
- Clear (`C`) button to reset calculations.
- Division-by-zero error handling.
- Simple graphical user interface.
- Lightweight and fast execution.

## Built With

- **C++**
- **Windows API (Win32)**
- **Windows Controls**

## Getting Started

### Requirements

- Windows 10 or Windows 11.
- A C++ compiler (MinGW or MSVC).
- Windows SDK (for MSVC).

### Compilation

Using MinGW:

```bash
g++ main.cpp -o Calculator.exe -mwindows -luser32
```

Using MSVC Developer Command Prompt:

```bash
cl /EHsc main.cpp user32.lib /link /SUBSYSTEM:WINDOWS
```

### Running

After compilation, run:

```bash
Calculator.exe
```

## Controls

| Button | Function |
|---|---|
| `0–9` | Enter numbers |
| `.` | Enter decimal point |
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `/` | Division |
| `=` | Calculate result |
| `C` | Clear calculator |

## Project Structure

```text
Simple-CPP-Calculator/
├── main.cpp
└── README.md
```
