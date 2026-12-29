# Register Windows Simulator

A small command-line simulator written in C that explores **register windows**, a computer architecture concept used by some RISC processors

## The basic idea

When a procedure calls another one, parameters have to be passed and registers have to be preserved. Doing this through main memory is slow.

With register windows, the processor has many registers, but each procedure only sees a portion of them: its **window**.

| Group | Name | Used for |
| --- | --- | --- |
| `in` | Parameter registers | Values received from the caller |
| `loc` | Local registers | Values private to the procedure |
| `out` | Temporary registers | Values passed to the called procedure |

## Overlapping windows

The `out` registers of a procedure are **the same physical registers** as the `in` registers of the procedure it calls, so parameters are passed without copying anything.

```
Level J    | in (I) | loc (L) | out (I) |
Level J+1                     | in (I)  | loc (L) | out (I) |
```

## Circular buffer, spill and fill

With `N` windows the register file has `N * (I + L)` physical registers, and the last window wraps around to the first one.

This simulator uses `N = 4`, `I = 2` and `L = 2` (16 registers). Up to 3 windows can be in use at the same time:

- **Spill:** when a `call` finds no free window, the oldest one is saved to a stack.
- **Fill:** when a `ret` needs a saved window, it is restored from the stack.

## How to run

You need a C compiler such as GCC or Clang. 
From the root folder of the project:

### Linux / macOS
```bash
mkdir -p build
gcc -Wall -Wextra -std=c11 -g -Iinclude src/*.c -o build/main
./build/main
```

### Windows
```powershell
mkdir -Force build
gcc -Wall -Wextra -std=c11 -g -Iinclude src\*.c -o build\main.exe
.\build\main.exe
```

## Commands

| Command | Description |
| --- | --- |
| `call` | Call a new procedure |
| `ret` | Return to the previous procedure |
| `set <section> <offset> <value>` | Write a register of the current window |
| `get <section> <offset>` | Read a register of the current window |
| `dump` | Show the machine status, all windows and the stack |
| `exit` | Quit the simulator |

`<section>` is `in`, `loc` or `out`. `<offset>` is `0` or `1`. `<value>` is a non-negative 32-bit integer.

## Try it

Pass a parameter from one procedure to another:

```
set out 0 42
call
get in 0
```

The last command reads `42`.
