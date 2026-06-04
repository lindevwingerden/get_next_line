*This project has been created as part of the 42 curriculum by lvan-win.*

## Description

`get_next_line` is a C function that reads and returns one line at a time from a file descriptor, making it possible to process text files (or standard input) line by line without loading the entire file into memory at once.

In this project I learned to work with static variables and improved my knowledge of memory allocation and freeing memory.

### Goal

The goal of this project is to implement the following function:

```c
char *get_next_line(int fd);
```

Each call to `get_next_line` returns the next unread line from the file descriptor `fd`, including the terminating newline character `\n` (if present). It returns `NULL` when the end of file is reached or an error occurs. The function is designed to work correctly across multiple successive calls.

### Algorithm

The function uses a **static variable** (`leftover`) to persist unprocessed data between calls.

#### How it works

1. **Read into a buffer.** On each call, `get_next_line` allocates a fixed-size buffer of `BUFFER_SIZE` bytes and reads from `fd` into it.

2. **Append to the leftover.** The freshly read data is joined onto whatever remained from the previous call using `ft_strjoin`.

3. **Scan for a newline.** If a `\n` is found in the accumulated string, `split_new_line` is called. It:
   - Splits the string at the newline.
   - Returns everything up to and including `\n` as the current line.
   - Stores everything after `\n` back into `leftover` for the next call.

4. **No newline yet — keep reading.** If no `\n` was found and the read returned data, the function calls itself recursively until a newline or end-of-file is encountered.

5. **End of file.** When `read` returns 0, the remaining content of `leftover` (if any) is returned as the final line, and `leftover` is cleared.

6. **Error or empty state.** If `read` returns `-1`, or if both `n == 0` and `leftover` is `NULL`, the function frees all memory and returns `NULL`.

#### Why a static variable?

A `static` local variable retains its value between function calls within the same program execution. Without it, any data read past a newline would be lost each time `get_next_line` returns. The static `leftover` acts as a persistent carry-over buffer, allowing the function to be called repeatedly with no external state management required by the caller.

#### Why recursion instead of a loop?

The recursive approach (`get_next_line` calling itself when no newline is found yet) keeps each call's responsibility clear: read once, check, and either return or recurse. It is a clean expression of the "keep reading until done" logic, though it does consume stack space proportional to the number of reads required per line. For typical use cases and reasonable `BUFFER_SIZE` values this is not a concern.

---

## Instructions

### Compilation

There is no `Makefile` included in this project. Compile the source files directly alongside your own program:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c your_main.c
```

The default buffer size is 42. To override the default buffer size at compile time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=100 get_next_line.c get_next_line_utils.c your_main.c
```

### Usage

Include the header in any file that calls `get_next_line`:

```c
#include "get_next_line.h"
```

Then call it in a loop to read a file line by line:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

> **Important:** The caller is responsible for `free`-ing each line returned by `get_next_line`.

### Reading from standard input

Pass `fd = 0` (or `STDIN_FILENO`) to read from standard input instead of a file.

---

## Resources

### Documentation and References

- [open(2) — Linux man page](https://man7.org/linux/man-pages/man2/open.2.html)
- [read(2) — Linux man page](https://man7.org/linux/man-pages/man2/read.2.html)
- [ISO C11 Standard — Static storage duration](https://en.cppreference.com/w/c/language/storage_duration)
- *The C Programming Language*, Kernighan & Ritchie (2nd ed.)

### Use of AI

Claude (Anthropic) was used to explain and discuss specific implementation details, in particular the role of the `static` variable and edge cases such as end-of-file handling and `NULL` leftover states. I also used Claude to write a first draft of this README file, before editing it myself.