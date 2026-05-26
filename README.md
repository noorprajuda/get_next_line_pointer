*This project has been created as part of the 42 curriculum by mnoorpra*

<h1 align="center">  get_next_line </h1>

<p align="center"><i>"Reading a line from a file descriptor is way too tedious."</i></p>




# Description

Get next line is a function that reads and returns one line at a time from a file descriptor.
It returns a dynamically allocated string containing the next line, including the newline character (\n) if present, or NULL when the end of the file is reached or an error occurs.

This project is part of the 42 curriculum and focuses on:

- static variables
- memory management
- file descriptor handling
- buffer management
- string manipulation

The function keeps reading from the file descriptor until it encounters a newline (`\n`) or reaches the end of the file.


## How It Works

1. Read chunks from the file descriptor into a buffer
2. Store accumulated data inside a static string
3. Stop reading when a newline is detected
4. Extract and return one line
5. Preserve remaining data for the next call
6. Free memory when EOF or errors occur

---

## Learning Objectives

This project covers the following concepts:

- File I/O in C
- Static variables
- Dynamic memory allocation
- String manipulation
- Efficient buffer handling
- Memory leak prevention
- Reading from file descriptors
- Managing persistent data between function calls

---

## Function Prototype

```c
char *get_next_line(int fd);
```

### Parameters

- `fd` — File descriptor to read from.

### Return Value

- Returns the next line read from the file.
- Returns `NULL` when:
  - the end of the file is reached
  - an error occurs
  - invalid file descriptor

---

## Features

- Reads and returns one line at a time from a file descriptor
- Supports different `BUFFER_SIZE` values
- Preserves unread data between function calls using a static variable
- Dynamically allocates memory for each returned line
- Handles newline detection and end-of-file cases
- Includes custom string utility functions
- Manages memory carefully to prevent leaks
---

# Bonus Part

The bonus part of get_next_line extends the functionality of the mandatory implementation by introducing support for multiple file descriptors.

Instead of using a single static variable, the program uses an array of static pointers indexed by file descriptor, allowing independent reading states for each file descriptor.

This means the function can correctly alternate between different file descriptors without losing any stored data or mixing their contents.

## Bonus Requirements
Use only one static variable (array of pointers)
Support multiple file descriptors simultaneously
Preserve reading state for each file descriptor independently

## How Bonus Works
A static array stores leftover data for each file descriptor (src[fd])
Each file descriptor maintains its own buffer state
Data is read and appended separately per file descriptor
A newline is searched independently for each fd
One complete line is extracted per call
Remaining data stays stored for the same file descriptor

## Bonus Implementation Idea

Instead of:
```c
static char *src;
```

The bonus uses:
```c
static char *src[OPEN_MAX];
```

Each index corresponds to a file descriptor:

- `src[3]` → stores data for fd 3
- `src[4]` → stores data for fd 4
- `src[5]` → stores data for fd 5

This ensures that switching between file descriptors does not affect their individual reading progress.

## Bonus Features
- Supports multiple file descriptors at the same time
- Keeps independent buffer states per file descriptor
- No data mixing between file descriptors
- Fully compatible with mandatory logic
- Efficient memory handling per fd

## Project Structure

```text
.
├── get_next_line_bonus.c
├── get_next_line_bonus.h
├── get_next_line_utils_bonus.c
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
└── README.md
```

---

# Instruction

## Compilation

Compile with:

```bash
cc -Wall -Wextra -Werror -D BUFFFER_SIZE=42 *.c
```

You can change the buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFFER_SIZE=100 *.c
```

---

## Example Usage
create a `test.txt` file
```txt
This is the first line.
And this is the second line.
But this is the third line.

```
create the main function `main.c` to test
```c
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;
	int		line_count;
	int		is_null;

	printf("=== Testing get_next_line ===\n\n");
	printf("Reading from test.txt\n");
	fd = open("./test.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error: Could not open test.txt\n");
		return (1);
	}
	line_count = 0;
	is_null = 0;
	while (!is_null)
	{
		line = get_next_line(fd);
		line_count++;
		if (line)
			printf("Line %d: %s", line_count, line);
		else
			is_null = 1;
		free(line);
		line = NULL;
	}
	close(fd);
	printf("\nTotal lines read: %d\n\n", line_count);
	printf("\n=== Test completed ===\n");
	return (0);
}

```
compile it

```bash
cc -Wall -Wextra -Werror -D BUFFFER_SIZE=42 *.c

```
display

```bash
./a.out

```

## Tests
Test with francinette on the shell

```bash
francinette

```
## Memory Leaks `Still reachable` in Bonus File (Valgrind)

When testing the bonus version with valgrind, you may see messages like:

```c
still reachable: X bytes in Y blocks
```
This means that some memory was not freed before program termination, but it is still accessible through pointers at exit.

In the context of get_next_line, this is often expected and acceptable because:

- Static buffers (used to store leftover data per file descriptor) may not be freed explicitly at program exit
- The operating system automatically reclaims memory when a program ends
- It does not indicate a functional memory leak during execution

According to Valgrind behavior:

“still reachable means your program is probably ok — it didn't free some memory it could have. This is quite common and often reasonable.”

Therefore, <b>“still reachable” is not considered a critical error</b> for this project, as long as there are no:

- “definitely lost” blocks
- invalid reads/writes
- or memory corruption

---


## Included Functions


The following functions are used in the `get_next_line` project.

| Function | Description |
|----------|-------------|
| `get_next_line` | Reads and returns the next line from a file descriptor. |
| `ft_getnewlineindex` | Finds the index of the newline character (\n) in a string. |
| `ft_getline` | Extracts one line from the stored source string and updates the remainder. |
| `ft_extractline` | Extracts a line including the newline character. |
| `ft_getremainder` | Returns the remaining content when no newline exists. |
| `ft_strjoin` | Concatenates two strings into a newly allocated string. |
| `ft_substr` | Creates a substring from a given string. |
| `ft_strdup` | Duplicates a string into newly allocated memory. |
| `ft_strlen` | Returns the length of a string. |
| `ft_freeme` | Frees a string pointer and sets it to NULL. |	

## Resources

### References

- [42 Norm](https://github.com/42School/norminette): coding standard enforced at 42

* [Valgrind Documentation](https://valgrind.org/docs/?utm_source=chatgpt.com)
  For detecting memory leaks


* [42 GitBook - get_next_line Overview](https://42-cursus.gitbook.io/guide/1-rank-01/get_next_line?utm_source=chatgpt.com)
  Explanation and breakdown of get_next_line project
* [Francinette](https://github.com/xicodomingues/francinette?utm_source=chatgpt.com) Tester for checking get_next_line project


### AI Usage

AI was used to get explanations of new difficult concepts after reading man, stackoverflow, and asked friend.


---
Made by mnoorpra: mnoorpra@student.42.fr | LinkedIn: [Marsetio Noorprajuda](https://id.linkedin.com/in/marsetio-noorprajuda-5633401b9) | Github: [noorprajuda](https://github.com/noorprajuda)