
# Crash Report

## Description

`crash_demo` allocates an integer, stores `7`, frees the allocation, assigns
`NULL` to the pointer, and then attempts to write through that null pointer.
The normal run is captured in `crash_run.log`; the Memcheck output is in
`crash_valgrind.log`.

## Root cause

The faulting statement is:

    *owner = 99;

Immediately before it, `owner = NULL`. The write therefore targets address
zero, not the former heap address. There is no live object at that address.
On Linux this produces a segmentation fault (commonly exit status 139).

## Memory and lifetime map

| Point | Stack | Heap |
|---|---|---|
| After allocation | `owner -> H1` | `H1` is one allocated integer |
| After `*owner = 7` | `owner -> H1` | `H1.value = 7` |
| After `free(owner)` | `owner` is no longer a valid pointer to `H1` | `H1` is deallocated |
| After `owner = NULL` | `owner == NULL` | No live allocation |
| At the fault | The stack pointer variable contains `NULL` | The write targets address zero; it does not access `H1` |

The causal chain is allocation, initialization, deallocation, clearing the
pointer, and then an invalid write through `NULL`. The bug is a null-pointer
dereference causing undefined behavior. It is not a use-after-free read/write
through a stale pointer: the pointer was explicitly set to `NULL` first.
The old heap object is part of the history, but it is not the target of the
faulting write.

## AI suggestions reviewed

A first-pass explanation might call this a heap use-after-free because a
`free` appears before the crash. That misses the pointer reassignment:
`owner` is `NULL` at the fault, so the invalid access is to address zero.
Increasing the allocation size would not help.

A valid fix is to remove the write after deallocation. If the program needs
another integer, it must allocate a new object, check the allocation, use it
while its lifetime is active, and free it exactly once.
