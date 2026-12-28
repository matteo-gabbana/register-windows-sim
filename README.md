# Register Windows Simulator

A small simulator written in C that explores **register windows**, a concept from computer architecture used by some RISC processors such as RISC-V.

The goal is to understand the idea by building it, while learning C from the ground up.

## The basic idea

When a function calls another one, parameters have to be passed and registers have to be preserved. Doing this through main memory is slow.

With register windows, the processor has many registers, but each procedure only sees a portion of them: its **window**.

Each window has three groups of registers:

| Group | Name | Used for |
| --- | --- | --- |
| `in` | Parameter registers | Values received from the caller |
| `loc` | Local registers | Values private to the procedure |
| `out` | Temporary registers | Values passed to the called procedure |

## Overlapping windows

The `out` registers of a procedure are **the same physical registers** as the `in` registers of the procedure it calls. Parameters are passed without copying anything.

```
Level J    | in (I) | loc (L) | out (I) |
Level J+1                     | in (I)  | loc (L) | out (I) |
```

## Circular buffer

Since `out` registers belong to the next window too, each window only adds `I + L` new cells. With `N` windows, the register file has:

```
N * (I + L) physical registers
```

The last window wraps around: its `out` registers are the `in` registers of the first one.

For example, with `N = 4`, `I = 2` and `L = 2` there are 16 registers, numbered from 0 to 15.
