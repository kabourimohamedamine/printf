*This project has been created as part of the 42 curriculum by mkabouri.*

# ft_printf

## Description

`ft_printf` is a recreation of the standard C library function `printf()`.

The objective of this project is to understand how formatted output works internally by implementing a custom version of `printf()` using low-level system calls.

Unlike ordinary functions, `printf()` accepts a variable number of arguments. It interprets a format string, identifies conversion specifiers, retrieves the corresponding arguments, and formats them before printing the result.

This project focuses on understanding:

- Variadic functions and argument handling using `stdarg.h`.
- Format-string parsing and conversion specifiers.
- Flags, field width, and precision.
- Signed, unsigned, decimal, and hexadecimal conversions.
- Pointer representation.
- Low-level output using `write()`.
- Memory-efficient number conversion without dynamic allocation.

The implementation is divided into specialized functions responsible for parsing, dispatching, formatting, converting, and printing data.

---

## Instructions

### Compilation

The project uses a Makefile to compile the source files and generate a static library named `libftprintf.a`.

To compile the project:

```bash
make
```

### Makefile Rules

| Rule | Description |
|---|---|
| `make` / `make all` | Compiles the project and generates `libftprintf.a`. |
| `make clean` | Removes all object files (`.o`). |
| `make fclean` | Removes object files and the static library. |
| `make re` | Cleans and recompiles the entire project. |

### Compiler Options

The project is compiled using:

```makefile
CC = cc
CFLAGS = -Wall -Wextra -Werror
```

These options enable compiler warnings and treat them as errors.

### Using the Library

To use `ft_printf()` in another C project, include the header file:

```c
#include "ft_printf.h"
```

Example:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s!\n", "42");
    ft_printf("Number: %+08d\n", 42);
    ft_printf("Hexadecimal: %#x\n", 255);
    return (0);
}
```

Compile your program by linking against the generated library:

```bash
cc -Wall -Wextra -Werror main.c -I. -L. -lftprintf -o program
```

Alternatively, link the archive directly:

```bash
cc main.c ./libftprintf.a -o program
```

Execute:

```bash
./program
```

---

## Supported Features

### Conversion Specifiers

| Specifier | Description |
|---|---|
| `%c` | Prints a single character. |
| `%s` | Prints a string. |
| `%p` | Prints a pointer address in hexadecimal. |
| `%d` | Prints a signed decimal integer. |
| `%i` | Prints a signed decimal integer. |
| `%u` | Prints an unsigned decimal integer. |
| `%x` | Prints an unsigned hexadecimal integer using lowercase letters. |
| `%X` | Prints an unsigned hexadecimal integer using uppercase letters. |
| `%%` | Prints a literal percent character. |

### Formatting Flags

| Flag | Description |
|---|---|
| `-` | Left-aligns the output within the specified field width. |
| `0` | Pads numeric output with leading zeros. |
| `#` | Adds the `0x` or `0X` prefix to non-zero hexadecimal values. |
| `+` | Always displays a sign for signed decimal integers. |
| ` ` | Adds a leading space to positive signed decimal integers when `+` is absent. |

### Width

The field width specifies the minimum number of characters used for the output.

```c
ft_printf("%10d", 42);
```

Output:

```text
        42
```

### Precision

Precision controls the minimum number of digits for numeric conversions and the maximum number of characters for string conversions.

```c
ft_printf("%.5d", 42);
ft_printf("%.3s", "Hello");
```

Output:

```text
00042
Hel
```

An explicitly specified precision of zero suppresses the digits when the numeric value is zero.

---

## Algorithm and Data Structures

### 1. General Architecture

The implementation follows a modular approach.

Instead of implementing all the behavior inside `ft_printf()`, the work is divided into different stages:

1. Parse the format string.
2. Extract formatting information.
3. Identify the conversion specifier.
4. Retrieve the corresponding variadic argument.
5. Apply the formatting rules.
6. Print the final output.

The general execution flow is:

```text
                    ft_printf()
                         |
                         v
                       parser()
                         |
                  Read format string
                         |
                  Is character '%'?
                    /         \
                  No           Yes
                  |             |
                  v             v
             write()         all_flag()
                                |
                                v
                          init_flags()
                                |
                                v
                             flags()
                                |
                                v
                           parse_num()
                                |
                                v
                       count_precision()
                                |
                                v
                       valid_specifier()
                                |
                                v
                            dispatch()
                                |
                +---------------+---------------+
                |               |               |
                v               v               v
             Text            Numeric          Pointer
                |               |               |
                v               v               v
          print_char()     print_int()      print_ptr()
          print_str()      print_hex()
                           print_unsigned()
                |               |
                +---------------+
                        |
                        v
                   Output helpers
                        |
                        v
                    write()
```

This architecture separates the interpretation of the format string from the actual conversion and printing operations.

### 2. Data Structure: t_flag

The central data structure is `t_flag`, defined in `ft_printf.h`.

```c
typedef struct s_flag
{
    int     point;
    int     zero;
    int     dash;
    int     hash;
    int     space;
    int     plus;
    int     width;
    int     precision;
    char    spec;
}   t_flag;
```

This structure stores all the information associated with one conversion.

| Member | Purpose |
|---|---|
| `point` | Indicates whether precision was explicitly specified using `.`. |
| `zero` | Stores the `0` flag. |
| `dash` | Stores the `-` flag. |
| `hash` | Stores the `#` flag. |
| `space` | Stores the space flag. |
| `plus` | Stores the `+` flag. |
| `width` | Stores the minimum field width. |
| `precision` | Stores the requested precision. |
| `spec` | Stores the conversion specifier. |

The structure is initialized before processing every conversion.

```c
void init_flags(t_flag *a)
{
    a->point = 0;
    a->zero = 0;
    a->dash = 0;
    a->hash = 0;
    a->space = 0;
    a->plus = 0;
    a->width = 0;
    a->precision = -1;
}
```

The precision is initialized to `-1` instead of `0`.

This is important because an unspecified precision and an explicitly specified precision of zero have different meanings.

For example:

```c
ft_printf("%05d", 42);
ft_printf("%.0d", 0);
```

The first conversion uses zero padding, while the second suppresses the numeric digit.

Using `-1` makes it possible to distinguish these situations.

**Why use a structure?**

Without `t_flag`, every formatting option would have to be passed separately between functions.

Using a structure provides a centralized representation of the conversion state, makes function interfaces simpler, and allows each printing function to access the formatting information it needs.

### 3. Parsing Algorithm

The parsing process is implemented in `parser.c` and `parse_flag.c`.

It consists of two main functions: `parser()` and `all_flag()`.

#### parser()

`parser()` iterates through the format string character by character.

There are two possible situations:

- If the current character is not `%`, it is written directly using `write()`.
- If the current character is `%` and another character follows, the parser delegates the conversion to `all_flag()`.

The function maintains a counter representing the number of characters written.

If a conversion fails and returns `-1`, the parser propagates the error.

#### all_flag()

`all_flag()` handles the complete parsing of a single conversion.

Its responsibilities are:

1. Move past the `%` character.
2. Initialize the `t_flag` structure.
3. Parse the formatting flags.
4. Parse the field width.
5. Parse the precision.
6. Validate the conversion specifier.
7. Store the specifier.
8. Dispatch the conversion.

The parsing order is:

```text
% 
 |
 v
Initialize t_flag
 |
 v
Parse flags
 |
 v
Parse width
 |
 v
Parse precision
 |
 v
Validate specifier
 |
 v
Store specifier
 |
 v
Dispatch conversion
```

#### Flag Parsing

The function `is_flag()` identifies supported flags:

```c
return (a == '-' || a == '+' || a == ' '
    || a == '0' || a == '#');
```

The `flags()` function iterates over consecutive flags and updates the corresponding members of `t_flag`.

Repeated flags do not create additional state because the members are boolean-like integer values.

#### Width and Precision Parsing

The function `parse_num()` reads consecutive decimal digits and converts them into an integer.

It is used for both width and precision.

The function `count_precision()` checks whether the current character is `.`.

If it is, it sets `point` to `1`, advances the format-string pointer, and parses the precision.

### 4. Argument Dispatching

After parsing is complete, `dispatch()` selects the appropriate printing function.

It uses the conversion specifier stored in `t_flag`.

| Specifier | Function |
|---|---|
| `%c` | `print_char()` |
| `%s` | `print_str()` |
| `%p` | `print_ptr()` |
| `%d`, `%i` | `print_int()` |
| `%u` | `print_unsigned()` |
| `%x`, `%X` | `print_hex()` |
| `%%` | `put_padded()` |

The function also retrieves the corresponding argument using `va_arg()`.

For example:

```c
if (f->spec == 'd' || f->spec == 'i')
    return (print_int(f, va_arg(*ap, int)));
```

This separation allows the parser to remain independent of the actual conversion logic.

---

## Project Structure

```text
ft_printf/
│
├── ft_printf.h       # Header file, structure, macros and prototypes
├── ft_printf.c       # Main function and argument dispatching
├── parser.c          # Format-string parsing and specifier validation
├── parse_flag.c      # Flag, width and precision parsing
├── ft_text.c         # Character, string and pointer formatting
├── ft_num.c          # Numeric conversion and formatting
├── ft_put.c          # Low-level output and base conversion helpers
├── Makefile          # Compilation rules
└── README.md         # Project documentation
```

### File Responsibilities

| File | Responsibility |
|---|---|
| `ft_printf.c` | Initializes variadic arguments and dispatches conversions. |
| `parser.c` | Iterates through the format string and processes conversions. |
| `parse_flag.c` | Parses flags, width and precision. |
| `ft_text.c` | Handles characters, strings and pointers. |
| `ft_num.c` | Handles signed, unsigned and hexadecimal numbers. |
| `ft_put.c` | Implements output helpers and recursive base conversion. |
| `ft_printf.h` | Contains declarations, macros and `t_flag`. |
| `Makefile` | Builds the static library and manages compilation. |

---

## Resources

The following resources were useful for understanding the behavior of formatted output, variadic functions, and the C programming language.

### Documentation and References

- **printf(3)** — Linux manual page describing the standard `printf()` function, conversion specifiers, flags, width and precision.
  - https://man7.org/linux/man-pages/man3/printf.3.html

- **stdarg(3)** — Documentation for variadic argument handling, including `va_list`, `va_start`, `va_arg` and `va_end`.
  - https://man7.org/linux/man-pages/man3/stdarg.3.html

- **write(2)** — Linux manual page describing the low-level system call used to write output.
  - https://man7.org/linux/man-pages/man2/write.2.html

- **C Reference** — Reference documentation for C language features and standard library functions.
  - https://en.cppreference.com/w/c

- **42 Norminette** — The 42 coding standard used to enforce formatting and coding conventions.
  - https://github.com/42School/norminette

### AI Usage

AI tools were used as an assistance resource during the documentation process.

Their use included:

- Helping organize the README according to the 42 project documentation requirements.
- Explaining the implementation architecture and the responsibilities of individual functions.
- Improving the clarity of technical explanations concerning parsing, variadic arguments, numeric conversion and formatting logic.
- Reviewing the documentation against the supplied source files to ensure that the described behavior reflects the implementation.

AI-generated explanations were treated as assistance rather than a replacement for understanding the code. The implementation and its behavior should be understood and verified by the project author.

---

## Author

**mkabouri** — 42 Student

