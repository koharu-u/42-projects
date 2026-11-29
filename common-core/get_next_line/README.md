*This project has been created as part of the 42 curriculum by kpiwan.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor. Each call to `get_next_line(fd)` returns the next line, including the terminating `\n` when there is one, and returns `NULL` when there is nothing left to read or when an error occurs.

The goal of the project is to learn about:

- **Static variables**, to keep state between function calls.
- **File descriptors** and the `read` system call.
- **Dynamic memory management**, with no leaks and no double frees.
- Reading input of unknown size with an arbitrary `BUFFER_SIZE`.

### Prototype

```c
char	*get_next_line(int fd);
```

### Files

| File | Content |
| --- | --- |
| `get_next_line.c` | `get_next_line`, `read_to_saved`, `extract_line`, `update_saved`, `free_all` |
| `get_next_line_utils.c` | `ft_strchr`, `ft_strjoin`, `ft_strlen` |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |

## Instructions

### Compilation

Compile the project files together with your own `main.c`. `BUFFER_SIZE` can be set at compile time:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

If `-D BUFFER_SIZE` is not given, it defaults to `1024` (see `get_next_line.h`).

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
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

The caller owns the returned string and must `free` it.

### Testing

Try several buffer sizes, including extreme ones:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1        ... && ./gnl
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42       ... && ./gnl
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999     ... && ./gnl
cc -Wall -Wextra -Werror -D BUFFER_SIZE=10000000 ... && ./gnl
```

Use `valgrind --leak-check=full ./gnl` to check for leaks. Also test an empty file, a file without a trailing newline, a file with only newlines, a very long single line, and an invalid file descriptor.

## Algorithm

The function keeps the data that was read but not yet returned in a `static char *saved_buffer`. Each call does three steps:

1. **`read_to_saved`** reads from `fd` and appends to `saved_buffer` until it contains a `\n` or `read` returns `0` (end of file). If `read` fails, everything is freed and `NULL` is returned.
2. **`extract_line`** allocates and returns a copy of `saved_buffer` up to and including the first `\n` (or up to the end of the string if there is no `\n`).
3. **`update_saved`** removes the returned line from `saved_buffer` by moving the remainder to the front. If nothing is left, the buffer is freed and set to `NULL`.

### Why this approach

- A **single static string** is simple to reason about and uses a single allocation for the leftover data, which keeps the memory handling easy to verify.
- Moving the remainder to the front of the same buffer in `update_saved` avoids an extra allocation per call.
- A plain `ft_strjoin` that frees the old buffer makes ownership clear: `saved_buffer` always owns exactly one allocation.

### Handling very long lines

Appending small chunks to a growing string with ft_strjoin copies the whole string on every read, which is quadratic for very long lines. Instead, read_to_saved reads directly into saved_buffer with a constant BUFFER_SIZE, and ft_grow doubles the buffer capacity only when it is full. Total copying stays linear in the line length, and only the newly read chunk is scanned for \n.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [Static variables in C](https://en.wikipedia.org/wiki/Static_variable)
- [File descriptor](https://en.wikipedia.org/wiki/File_descriptor)
- Valgrind documentation: <https://valgrind.org/docs/manual/>

### Use of AI

AI (Claude) was used to review the code and to diagnose and fix a timeout on very long lines (the quadratic cost of repeated `ft_strjoin` calls), and to draft this README. All code was reviewed, tested and understood before being submitted.
