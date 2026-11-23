*This project has been created as part of the 42 curriculum by tbiais-l.*

# ft_printf

## Description

`ft_printf` is a reimplementation of the standard C `printf` function,
developed as part of the 42 curriculum. Its goal is to practise variadic
functions, formatted output, type handling, and low-level I/O with the
`write` system call.

The project exposes `ft_printf`, which parses a format string and writes the
corresponding output to standard output. The supported conversions are:

| Conversion | Meaning |
| --- | --- |
| `%c` | A character |
| `%s` | A string, or `(null)` for a null string |
| `%p` | A pointer in hexadecimal with a `0x` prefix |
| `%d`, `%i` | A signed decimal integer |
| `%u` | An unsigned decimal integer |
| `%x` | A lowercase hexadecimal integer |
| `%X` | An uppercase hexadecimal integer |
| `%%` | A literal percent sign |

## Instructions

### Compilation

Build the static library with:

```sh
make
```

The resulting library is `libftprintf.a`. Remove object files with
`make clean`, remove all generated files with `make fclean`, and rebuild from
scratch with `make re`.

### Usage

Include the project header and link the library when compiling a program:

```c
#include "ft_printf.h"

int main(void)
{
	ft_printf("Hello %s, number: %d\n", "42", 42);
	return (0);
}
```

For example:

```sh
cc -Wall -Wextra -Werror main.c -I. -L. -lftprintf -o example
./example
```

## Algorithm and data structures

The implementation uses a single left-to-right pass over the format string.
When it encounters an ordinary character, it writes that character directly.
When it encounters `%`, it reads the following conversion character and
dispatches to the corresponding output helper. The return value from each
helper is added to the total number of characters written; a write failure or
an invalid format conversion is reported with `-1`.

No dynamic data structure is needed: the parser keeps only the current
format-string position, a `va_list`, and integer counters. This gives
constant auxiliary space, `O(n)` time for a format string and its output
(where `n` includes the converted values), and avoids allocation overhead.

Numeric conversions use recursive division by the target base. Decimal
values are divided by 10 and hexadecimal values by 16; the recursive call
prints the higher-order digits before the remainder is mapped through a
decimal or hexadecimal digit table. This naturally produces the correct
left-to-right order while using `O(log_b(v))` call-stack space for a value
`v` in base `b`. Pointer output reuses the hexadecimal conversion after
writing its `0x` prefix. Character and string output are written directly
with `write`.

## Project structure

- `ft_printf.c`: format-string traversal and conversion dispatch.
- `allput.c`: character, string, decimal, hexadecimal, and pointer helpers.
- `ft_printf.h`: public declarations and required standard headers.
- `Makefile`: compilation and static-library targets.

## Resources

- [C standard library `printf` reference](https://en.cppreference.com/w/c/io/fprintf)
- [C variable arguments (`stdarg.h`)](https://en.cppreference.com/w/c/variadic)
- [POSIX `write` specification](https://pubs.opengroup.org/onlinepubs/9699919799/functions/write.html)
- [GNU C Library: Variable Arguments Output](https://sourceware.org/glibc/manual/html_node/Variable-Arguments-Output.html)
- 42 subject: *ft_printf* (the project specification supplied by the 42
  campus)

AI was used to help write and structure this README. In particular, it helped
summarize the project goal, describe the conversion dispatch and recursive
base-conversion strategy, explain the complexity and data structures, and
organize the build and usage instructions. The implementation and its
conversion behavior remain grounded in the source files in this repository.
