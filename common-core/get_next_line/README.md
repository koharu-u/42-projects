*This project has been created as part of the 42 curriculum by kpiwan.*

# get_next_line

## Description

**get_next_line** is a 42 School C programming project whose goal is to implement a function that reads and returns a single line at a time from a file descriptor (`fd`).

Repeated calls to `get_next_line(fd)` allow reading a text file (or standard input) line by line until reaching End-of-File (EOF) or encountering an error. Each returned line includes the terminating newline character (`\n`), except when the end of the file is reached and does not end with a `\n`.

This project introduces and reinforces key C concepts:
- **Static variables** and persistent state across function calls.
- **Low-level file I/O** using the `read()` system call and understanding how the OS kernel tracks the file offset per file descriptor.
- **Dynamic memory management** (`malloc` / `free`) with strict leak prevention and error handling.
- **Compile-time macros** (`BUFFER_SIZE`) and handling arbitrary buffer sizes (from `1` to `10000000+`).

### Project Files

| File | Description |
| :--- | :--- |
| `get_next_line.h` | Function prototypes, standard headers, and default `BUFFER_SIZE` macro definition. |
| `get_next_line.c` | Core `get_next_line()` implementation along with `read_to_saved()`, `extract_line()`, `update_saved()`, and `free_all()`. |
| `get_next_line_utils.c` | NULL-safe string helper functions: `ft_strlen()`, `ft_strchr()`, and `ft_strjoin()`. |

---

## Instructions

### Compilation

Compile the source files together with your own `main.c` using `cc`. You can specify any positive buffer size with the `-D BUFFER_SIZE=n` flag:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

It also compiles without the `-D` flag, falling back to the default `BUFFER_SIZE` defined in `get_next_line.h`:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Usage Example

Include `get_next_line.h` in your program, call `get_next_line(fd)` in a loop, and free each returned line after use:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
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

### Testing

Test with edge-case buffer sizes and memory leak detectors (such as AddressSanitizer or Valgrind):

```bash
# Test with BUFFER_SIZE=1 and AddressSanitizer
cc -Wall -Wextra -Werror -fsanitize=address -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c -o gnl && ./gnl

# Test with a very large BUFFER_SIZE
cc -Wall -Wextra -Werror -fsanitize=address -D BUFFER_SIZE=10000000 get_next_line.c get_next_line_utils.c main.c -o gnl && ./gnl
```

---

## Algorithm & Implementation Details

### Overview

Because `read()` reads fixed chunks of up to `BUFFER_SIZE` bytes without stopping at `\n`—and advances the OS file offset irreversibly—a single `read()` call may either capture less than one line or overshoot into the next line.

To solve this, the implementation uses a **static stash** (`static char *saved_buffer`) to preserve unread leftover bytes between calls, structured into three distinct phases:

1. **Read & Accumulate (`read_to_saved`)**
   - Allocates a temporary buffer of `BUFFER_SIZE + 1` bytes.
   - Loops while `saved_buffer` does not yet contain a `'\n'` (checked via `ft_strchr`).
   - Calls `read(fd, buffer, BUFFER_SIZE)`. On error (`bytes == -1`), frees both `buffer` and `saved_buffer` and returns `NULL`. On EOF (`bytes == 0`), breaks out of the loop.
   - Null-terminates `buffer` (`buffer[bytes] = '\0'`) and appends it to `saved_buffer` via `ft_strjoin`, which frees the previous `saved_buffer` to prevent leaks.
   - Frees the temporary `buffer` before returning `saved_buffer`.

2. **Extract Line (`extract_line`)**
   - Measures the length of `saved_buffer` up to and including the first `'\n'` (or `'\0'` at EOF).
   - Allocates a new string of exact length (`n_line + 1`), copies the line, null-terminates it, and returns it to the caller.

3. **Trim & Update Stash (`update_saved`)**
   - Locates the first `'\n'` in `saved_buffer`.
   - If no `'\n'` is present (EOF reached), frees `saved_buffer` and returns `NULL`.
   - Otherwise, allocates a new string containing only the characters *after* `'\n'`, frees the old `saved_buffer`, and returns the new remainder for the next call.

### Justification

- **Clean separation of concerns & 42 Norm compliance:** Splitting the logic into `read_to_saved`, `extract_line`, `update_saved`, and `free_all` keeps every function under 25 lines and within the 5-function-per-file limit.
- **Minimal memory footprint:** Only the unprocessed remainder is retained in memory between calls; every returned line is tightly allocated to its exact size.
- **Robust NULL and error handling:** Making `ft_strlen`, `ft_strchr`, and `ft_strjoin` safely handle `NULL` eliminates special-case initialization logic on the first call and simplifies error cleanup.

---

## Resources

### References
- `man 2 read` — Linux Programmer's Manual for the `read()` system call.
- `man 3 malloc` — Dynamic memory allocation documentation.
- [GNU C Library: Low-Level Input/Output](https://www.gnu.org/software/libc/manual/html_node/Low_002dLevel-I_002fO.html) — File descriptors and file offsets.
- [Static Variables in C (GeeksforGeeks)](https://www.geeksforgeeks.org/static-variables-in-c/) — Lifetime and scope of `static` variables.

### AI Usage
AI (Gemini) was used as a learning assistant during this project for:
- Explaining underlying concepts (OS file offsets, file descriptors, `static` variables, and UTF-8 byte handling with small `BUFFER_SIZE` values).
- Reviewing code for edge cases, pointer bugs, memory leaks, and 42 Norminette compliance.
- Assisting in structuring and formatting this `README.md`.