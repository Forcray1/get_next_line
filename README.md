*This project has been created as part of the 42 curriculum by mlorenzo.*

# get_next_line

## Description

`get_next_line` is a 42 school project whose goal is to implement a function that
returns one line at a time from a file descriptor.

The mandatory prototype is:

```c
char *get_next_line(int fd);
```

Each call must:
1. Read from `fd` only when needed.
2. Return the next available line, including the trailing `\n` when present.
3. Keep internal state between calls so reading continues where it stopped.
4. Return `NULL` on end-of-file (when no line remains) or on error.

This repository contains:
1. `get_next_line.c`: main logic and persistent buffer handling.
2. `get_next_line_utils.c`: helper string functions.
3. `get_next_line.h`: declarations and `BUFFER_SIZE` configuration.

## Instructions

### Requirements

1. A C compiler (`cc`, `gcc`, or `clang`).
2. Standard C library headers available on your system.

### Compilation

Compile the files with your test program (`main.c`) and optionally set a custom
`BUFFER_SIZE`.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=3 main.c get_next_line.c get_next_line_utils.c -o gnl_test
```

You can test different buffer sizes:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 main.c get_next_line.c get_next_line_utils.c -o gnl_test
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1024 main.c get_next_line.c get_next_line_utils.c -o gnl_test
```

### Minimal Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
	int     fd;
	char    *line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

### Execution

```bash
./gnl_test
```

## Algorithm And Implementation Strategy

### High-Level Design

The implementation follows a persistent-buffer strategy:
1. A static pointer stores unread data between calls.
2. New chunks are read and appended until a newline is found or EOF is reached.
3. The current line is returned to the caller.
4. The remaining data after `\n` is saved for the next call.

### Step-By-Step Behavior

1. `get_next_line(int fd)` validates input (`fd`, `BUFFER_SIZE`, and `read(fd, 0, 0)`).
2. `ft_fill(...)` reads from `fd` into a temporary buffer and appends to the persistent string.
3. Reading stops as soon as a newline appears in the newly read chunk.
4. `make_line(...)` isolates the leftover substring after the first `\n`.
5. The returned string is truncated right after `\n` (`buff[i + 1] = '\0'`).
6. The leftover becomes the new static state for the next function call.

### Why These Choices

1. Static leftover storage avoids losing partial lines between function calls.
2. Reading in chunks controlled by `BUFFER_SIZE` keeps memory usage predictable.
3. Early stop when newline is found avoids unnecessary reads.
4. Splitting returned line and leftover keeps call behavior deterministic.

### Error And Edge-Case Handling

1. Invalid file descriptor or invalid `BUFFER_SIZE` returns `NULL`.
2. Read errors free persistent memory to avoid stale state.
3. EOF with no remaining content returns `NULL`.
4. Final line without trailing `\n` is still returned correctly.

### Complexity Notes

1. Time complexity is proportional to the amount of data read for each line.
2. Space complexity is proportional to the current accumulated line plus leftover.
3. Small `BUFFER_SIZE` values increase system calls; large values reduce them but may allocate more temporary memory.

## Visual Representation Features

This project has no graphical user interface, but visual representations are used
in this documentation to improve understanding and debugging.

### Line Extraction Flow (Conceptual)

```text
Call get_next_line(fd)
		|
		v
Use static leftover (if any)
		|
		v
Read + append until '\n' or EOF
		|
		v
Return current line ------> Save remaining tail for next call
```

### Buffer State Example

```text
Input file content: "abc\ndef\nXYZ"

Call #1 returns: "abc\n"
Leftover after call #1: "def\nXYZ"

Call #2 returns: "def\n"
Leftover after call #2: "XYZ"

Call #3 returns: "XYZ"
Leftover after call #3: NULL
```

These visual aids improve user experience by making state transitions explicit,
which is especially useful for understanding static storage behavior.

## Resources

### Classic References

1. 42 subject PDF and intranet project page for official rules.
2. `man 2 read` for low-level file descriptor reading behavior.
3. `man 3 malloc` and `man 3 free` for dynamic memory management.
4. `man 3 strchr` and string-manipulation references for helper behavior.
5. The Linux Programming Interface (Michael Kerrisk), chapters on file I/O.

### AI Usage Disclosure

AI was not used to implement or auto-generate the core `get_next_line` C source code
in this repository.
