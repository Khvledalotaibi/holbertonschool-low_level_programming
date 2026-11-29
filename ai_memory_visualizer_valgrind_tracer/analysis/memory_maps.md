# Memory Maps

## Programs and method

The programs in `programs/` are `lifetime_alias.c` and `recursion.c`.
They are compiled with `programs/Makefile` and run normally, without Valgrind.

The diagrams below show the source-level memory model. C does not require
a particular physical stack layout.

## Program 1: `lifetime_alias.c`

This program allocates one integer, copies its pointer into an alias, updates
the heap object from a function, then frees the allocation.

| Execution point | Stack state | Heap state | Pointer and lifetime notes |
|---|---|---|---|
| `main` entry | `owner` and `alias` are uninitialized automatic pointer variables. | No allocation yet. | Neither pointer may be read before assignment. |
| `owner = malloc(...)` succeeds | `owner -> H1`; `alias` is still uninitialized. | `H1` is one allocated `int`, initially uninitialized. | The allocation exists until it is freed. |
| `*owner = 10` | `owner -> H1`. | `H1.value = 10`. | The pointer variable is on the stack; its pointee is on the heap. |
| `alias = owner` | `owner -> H1`; `alias -> H1`. | Still only one allocation: `H1.value = 10`. | This is pointer aliasing. The assignment does not allocate or copy the integer. |
| Enter `update_heap(owner)` | A new frame has parameter `heap_value -> H1` and local `local_value = 42`. The caller's `main` frame remains active. | `H1.value = 10`. | The parameter is a copied pointer value; it aliases the caller's pointer. |
| `*heap_value = local_value` | `local_value = 42`; `heap_value -> H1`. | `H1.value = 42`. | Writing through the parameter changes the same heap object. |
| Return from `update_heap` | Its parameter and `local_value` leave their lifetimes. `main`'s `owner` and `alias` remain. | `H1.value = 42` still exists. | Returning destroys the function's stack frame, not the heap allocation. |
| `free(owner)` | `owner` and `alias` both referred to `H1`. | `H1` is deallocated. | All pointers to the allocation are invalid after the free. The program does not use or free `alias`. |
| `owner = NULL` and return | `owner == NULL`; `alias` is not accessed. At `main` return, both local pointer variables leave scope. | No live allocation remains. | Setting `owner` to `NULL` does not update the separate alias. |

### Correcting an AI explanation

An initial explanation might claim that `alias = owner` creates a second
heap allocation. That is incorrect: it copies the pointer value, so both
variables refer to the same allocation `H1`. Consequently, freeing `owner`
also ends the lifetime of the object that `alias` had referred to. The alias
must not be dereferenced or passed to `free`.

## Program 2: `recursion.c`

`sum_to(3)` recursively calls `sum_to(2)`, `sum_to(1)`, and `sum_to(0)`.
There are no heap allocations in this program.

| Execution point | Active conceptual stack frames | Heap state |
|---|---|---|
| `main` calls `sum_to(3)` | `main`; `sum_to(n=3)` | No allocations |
| `sum_to(3)` calls `sum_to(2)` | `main`; `sum_to(3)` waiting; `sum_to(2)` | No allocations |
| `sum_to(2)` calls `sum_to(1)` | `main`; `sum_to(3)` waiting; `sum_to(2)` waiting; `sum_to(1)` | No allocations |
| `sum_to(1)` calls `sum_to(0)` | `main`; frames for `n=3`, `n=2`, `n=1` waiting; `sum_to(0)` | No allocations |
| Base case returns `0` | `sum_to(0)` exits; `sum_to(1)` resumes and returns `1` | No allocations |
| Calls unwind | `sum_to(2)` returns `2 + 1 = 3`; `sum_to(3)` returns `3 + 3 = 6` | No allocations |
| `main` prints and returns | All `sum_to` frames have ended; then `main` ends. | No allocations |

Each recursive invocation has its own parameter value and return point.
When an invocation returns, its frame's lifetime ends; the caller's frame
remains active. The program prints `sum_to(3)=6`.

## Normal output

`lifetime_alias` prints the initial value, the same value through the alias,
the update performed in `update_heap`, and a final message after freeing.
`recursion` prints:

    sum_to(3)=6
