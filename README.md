## Simple Malloc: A Fixed-Size Memory Allocator

This project implements a basic memory allocator, `mymalloc`, that manages a **5KB** memory pool using a **singly-linked free list**.

-----

### How It Works

The allocator uses a fixed memory pool. It finds a free block to satisfy an allocation request. If the free block is larger than needed, it gets **split**. When a block is freed, it's marked as available and then **coalesced** (merged) with any adjacent free blocks to prevent fragmentation.

-----

### Functions

  * `my_malloc(size_t size)`: Allocates `size` bytes. Finds the first available block that's large enough, splits it if necessary, and returns a pointer.

  * `my_free(void *ptr)`: Frees the memory at `ptr`. Marks the block as free and merges it with any neighboring free blocks.

  * `split_block(block *b, size_t new_size)`: A helper function to divide a free block into two.

  * `check_heap_size()`: A utility function that prints the size and status of each block for debugging.

-----

### How to Run

1.  **Compile the code**:
    Use the provided `Makefile` to compile the project. Open terminal in the project directory and run the `make` command:

    ```bash
    make
    ```

    This will compile `mymalloc.c` into a library (`libmymalloc.a`) and link it with `main.c` to create an executable named `main`.

2.  **Run the program**:
    After a successful compilation, execute the program with the following command:

    ```bash
    ./main
    ```

3.  **Clean up**:
    To remove the compiled files (`.o`, `.a`, and `main`), use the `clean` command:

    ```bash
    make clean
    ```