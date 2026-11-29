
# Valgrind and AI Memory Tracer

## Programs and evidence

The programs are in `programs/`. They were built using `programs/Makefile`
and run normally without Valgrind. The run output and Memcheck logs are saved
in this directory. Addresses and source line numbers can vary by build.

## Findings

| Finding | Object | Code cause and memory reasoning |
|---|---|---|
| Use of uninitialized value | Heap integer `uninitialized` | `malloc` reserves space but does not initialize the integer. `printf` reads it before any assignment. This is an uninitialized read, not a use-after-free. |
| Invalid read / use-after-free | Heap integer `released` | The program assigns `17`, frees the allocation, then reads through `released`. The object's lifetime ended at `free`; the later read is invalid. |
| Invalid write / one byte past allocation | Heap block `small`, size 4 | Valid byte offsets are 0 through 3. `small[4]` writes at the first byte past the allocated block. |
| Definitely lost memory | 8-byte allocation in `lose_block` | The block is allocated and written, then its only pointer is set to `NULL`. When the function returns, no pointer to the allocation remains, so it cannot be freed. This is a leak caused by lost ownership. |
| Invalid write through null | `crash_demo`'s `owner` | The heap object is freed and `owner` is set to `NULL`. The subsequent `*owner = 99` writes to address zero, where there is no live object. |

The first four findings come from `valgrind_cases.c`. The null-pointer write
is in `crash_demo.c` and is also detailed in `crash_report.md`.

## AI explanation checked and corrected

An initial explanation might label the read through `released` as a
double-free. That is incorrect: the program calls `free(released)` once and
then reads through the pointer. The code shows a use-after-free because the
read occurs after the heap object's lifetime ended. The allocation for
`small` is a separate object and is the target of the out-of-bounds write.
