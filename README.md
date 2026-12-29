# holbertonschool-printf

A custom implementation of the C standard library function
printf, developed as part of the Holberton School curriculum
at Tuwaiq Academy.

## Table of Contents

- Description
- Project Objectives
- Requirements and Constraints
- Function Prototype
- Supported Conversion Specifiers
- Files and Responsibilities
- Program Architecture
- Flowchart
- Compilation and Usage
- Testing and Edge Cases
- Integer Handling
- Function Pointers and Dispatching
- Error Handling
- Team Contributions
- Individual Technical Analysis
- Authors

## Description

_printf is a custom formatted output function written in C.

It processes a format string, identifies supported conversion
specifiers, retrieves the corresponding variadic arguments,
and writes the resulting output to standard output.

The implementation separates format string parsing from
individual printing responsibilities.

## Project Objectives

- Understand variadic functions in C.
- Implement format string parsing.
- Handle multiple conversion specifiers.
- Understand integer representation and conversion.
- Manage function return values.
- Handle invalid input and edge cases.
- Develop modular and maintainable C code.
- Practice collaborative software development using Git.

## Requirements and Constraints

- Programming language: C
- Compiler: GCC
- Language standard: GNU89
- Coding style: Betty
- Standard output is handled using write().
- Function prototypes are declared in main.h.
- The implementation does not call the standard printf function.
- The current implementation does not use dynamic memory allocation.
- A separate main.c file is required for standalone testing.
- The implementation supports five conversion specifiers.

### Compilation Flags

- -Wall
- -Werror
- -Wextra
- -pedantic
- -std=gnu89

### Implementation Limitations

The current implementation does not support:

- Floating-point conversions.
- Field width.
- Precision.
- Length modifiers.
- Hexadecimal conversions.
- Octal conversions.
- Pointer conversions.

These limitations describe the scope of the current implementation.

## Function Prototype

```c
int _printf(const char *format, ...);
```

### Parameters

- format: A pointer to a null-terminated format string.
- ...: Additional arguments corresponding to supported
  conversion specifiers.

### Return Value

- The number of bytes successfully printed.
- 0 when the format string is empty.
- -1 when an error is detected.

## Supported Conversion Specifiers

| Specifier | Description | Example |
|-----------|-------------|---------|
| %c | Prints a character | A |
| %s | Prints a string | Hello |
| %d | Prints a signed decimal integer | -42 |
| %i | Prints a signed decimal integer | 42 |
| %% | Prints a literal percent sign | % |

Unsupported conversion specifiers are printed literally
without consuming an additional variadic argument.

For example, %k produces %k in this implementation.

This is a custom implementation decision. The C standard
does not guarantee this behavior for invalid conversion
specifications passed to the standard printf function.

## Files and Responsibilities

| File | Responsibility |
|------|----------------|
| main.h | Header files and function prototypes |
| _printf.c | Format parsing, argument management and dispatching |
| print_handlers.c | Character, string and percent printing |
| print_int.c | Signed decimal integer conversion and printing |
| README.md | Project documentation |
| POST.md | Individual AI-assisted technical review by Ghala Alamro |

## Program Architecture

The implementation is divided into several responsibilities.

### 1. Main Formatting Function

The _printf function is responsible for:

- Validating the format string.
- Initializing the variadic argument list.
- Iterating through the format string.
- Identifying conversion specifiers.
- Calling the appropriate printing handler.
- Tracking the number of printed bytes.
- Releasing the variadic argument list using va_end.

### 2. Format Dispatcher

The handle_format function receives a conversion specifier
and a pointer to the variadic argument list.

It determines which printing function should be called
using conditional statements.

| Specifier | Handler |
|-----------|---------|
| %c | print_char |
| %s | print_string |
| %d | print_int |
| %i | print_int |
| %% | print_percent |

### 3. Printing Handlers

#### print_char

Writes a single character to standard output using write().

#### print_string

Calculates the string length and writes the string to
standard output.

A NULL string pointer is replaced with "(null)".

#### print_percent

Prints a literal percent character without consuming
a variadic argument.

#### print_int

Handles signed decimal integers, including negative
numbers, zero and integer boundary values.

## Flowchart

```mermaid
flowchart TD
    A([Start _printf]) --> B{Format is NULL?}

    B -->|Yes| C([Return -1])
    B -->|No| D[Initialize va_list and count]

    D --> E{End of format?}

    E -->|Yes| F[Call va_end]
    F --> G([Return count])

    E -->|No| H{Percent sign?}

    H -->|No| I[Call print_char]

    H -->|Yes| J[Advance format index]
    J --> K{End of string?}

    K -->|Yes| L[Call va_end]
    L --> M([Return -1])

    K -->|No| N{Identify specifier}

    N -->|c| O[Retrieve int and call print_char]
    N -->|s| P[Retrieve string and call print_string]
    N -->|d or i| Q[Retrieve int and call print_int]
    N -->|Percent| R[Call print_percent]
    N -->|Unknown| S[Print percent and specifier]

    I --> T{Printing failed?}
    O --> T
    P --> T
    Q --> T
    R --> T
    S --> T

    T -->|Yes| L
    T -->|No| U[Update count and advance index]

    U --> E
```

## Compilation and Usage

### Step 1. Clone the Repository

```bash
git clone https://github.com/ghala24/holbertonschool-printf.git
cd holbertonschool-printf
```

### Step 2. Create a Separate Test File

Create a local file named main.c containing the following
example.

```c
#include "main.h"
#include <limits.h>

/**
 * main - Tests the custom _printf function
 *
 * Return: Always 0
 */
int main(void)
{
    _printf("Hello, %s!\n", "Holberton");
    _printf("Character: %c\n", 'A');
    _printf("Integer: %d\n", 42);
    _printf("Negative: %i\n", -42);
    _printf("Zero: %d\n", 0);
    _printf("Percent: %%\n");
    _printf("Minimum: %d\n", INT_MIN);
    _printf("Maximum: %i\n", INT_MAX);

    return (0);
}
```

The main.c file is a standalone testing example and is
not part of the core implementation.

### Step 3. Compile

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 \
main.c _printf.c print_handlers.c print_int.c -o test_printf
```

### Step 4. Execute

```bash
./test_printf
```

### Expected Output

On a platform with 32-bit int values:

```text
Hello, Holberton!
Character: A
Integer: 42
Negative: -42
Zero: 0
Percent: %
Minimum: -2147483648
Maximum: 2147483647
```

## Testing and Edge Cases

Testing should verify both the generated output and the
return value of the function.

The following table documents expected behavior based
on the current implementation.

| Test Input | Expected Output | Expected Return |
|------------|-----------------|-----------------|
| `_printf("Hello")` | Hello | 5 |
| `_printf("")` | No output | 0 |
| `_printf("%c", 'A')` | A | 1 |
| `_printf("%s", "Hello")` | Hello | 5 |
| `_printf("%d", 42)` | 42 | 2 |
| `_printf("%i", -42)` | -42 | 3 |
| `_printf("%d", 0)` | 0 | 1 |
| `_printf("%%")` | % | 1 |
| `_printf("%k")` | %k | 2 |
| `_printf("%s", (char *)NULL)` | (null) | 6 |
| `_printf(NULL)` | No output | -1 |
| `_printf("%")` | No output | -1 |
| `_printf("ABC%")` | ABC | -1 |
| `_printf("%d", INT_MIN)` | -2147483648 | 11 |
| `_printf("%i", INT_MAX)` | 2147483647 | 10 |

The integer boundary expectations assume a 32-bit int.

### Testing Methodology

- Compare supported conversions against standard printf.
- Verify the number of printed bytes.
- Test positive and negative integer values.
- Test zero and integer boundary values.
- Test consecutive conversion specifiers.
- Test empty format strings.
- Test malformed format strings.
- Verify argument consumption order.
- Verify custom behavior separately from standard printf
  when the standard does not define the corresponding case.

### Return Value Verification

```c
#include "main.h"

/**
 * main - Verifies the return value of _printf
 *
 * Return: 0 on success, 1 on failure
 */
int main(void)
{
    int result;

    result = _printf("Hello %d", 42);

    if (result != 8)
        return (1);

    return (0);
}
```

### Testing Notes

The test cases above document expected behavior and
provide reproducible testing examples.

Invalid conversion specifications and NULL string
arguments should not be compared directly against
standard printf as portable reference cases.

## Integer Handling

The print_int function handles positive integers,
negative integers and zero.

### Handling Negative Numbers and INT_MIN

The implementation uses the following expression:

```c
num = 0U - (unsigned int)n;
```

Directly negating INT_MIN can produce signed integer
overflow because its positive magnitude may not be
representable as a signed int.

The implementation converts the value to unsigned int
before performing subtraction.

Unsigned arithmetic follows modulo arithmetic, allowing
the magnitude of the negative integer to be obtained
without performing signed negation.

For a 32-bit int:

- INT_MIN is -2147483648.
- INT_MAX is 2147483647.
- The unsigned magnitude of INT_MIN is 2147483648.

This allows the function to print INT_MIN safely.

### Reverse Digit Extraction

The function extracts decimal digits using:

```c
digits[i++] = (num % 10) + '0';
num /= 10;
```

The modulo operation extracts the least significant
decimal digit.

Integer division removes the extracted digit.

For example, given the number 123:

| Iteration | Number | Extracted Digit | Remaining Number |
|-----------|--------|-----------------|------------------|
| 1 | 123 | 3 | 12 |
| 2 | 12 | 2 | 1 |
| 3 | 1 | 1 | 0 |

The digits are initially stored in reverse order.

The implementation then prints the stored digits from
the final position to the first position, producing 123.

### Handling Zero

A do-while loop ensures that the extraction process
executes at least once.

This allows zero to be correctly printed as a single
decimal digit.

## Function Pointers and Dispatching

The current implementation uses conditional dispatch
inside handle_format.

Each supported conversion specifier is associated with
a specific printing function through conditional statements.

An alternative design could use a dispatch table containing
conversion specifiers and function pointers.

A function pointer stores the address of a function and
allows that function to be called indirectly.

For example, a possible common handler type would be:

```c
typedef int (*handler_t)(va_list *);
```

The current printing functions have different signatures,
so adopting this design would require compatible wrapper
functions or a redesigned handler interface.

### Design Comparison

| Conditional Dispatch | Function Pointer Dispatch |
|----------------------|---------------------------|
| Straightforward control flow | Table-driven control flow |
| Direct function calls | Indirect function calls |
| Suitable for a small set of specifiers | Easier to extend with additional handlers |
| Requires additional conditions for new handlers | Requires compatible handler signatures |

Conditional dispatch was used in the current implementation.

Function pointers represent an alternative architecture
and are not currently used by this codebase.

## Error Handling

The implementation detects several error conditions.

### NULL Format String

The function returns -1 before initializing the variadic
argument list.

### Trailing Percent Sign

If the format string ends with an incomplete conversion
specifier, the function calls va_end and returns -1.

Previously written output is not reversed.

### Output Failure

Printing functions return -1 when a write operation
does not produce the expected result.

The main function propagates the failure after calling
va_end when the argument list has been initialized.

### NULL String Argument

A NULL string pointer is handled by printing "(null)".

### Unsupported Specifiers

Unsupported specifiers are printed literally without
consuming an additional argument.

## Team Contributions

The project was developed collaboratively by Ghala Alamro
and Saad Oshun.

### Ghala Alamro

Responsibilities:

- Initialized the project repository.
- Implemented the core _printf function.
- Developed format string parsing.
- Implemented conditional specifier dispatch.
- Managed variadic arguments.
- Implemented return value tracking.
- Integrated the printing handlers.
- Implemented %d and %i conversions.
- Implemented signed integer printing.
- Handled zero and integer boundary values.

Relevant commits:

| Commit | Contribution |
|--------|--------------|
| `2bdb5dd` | Initial commit |
| `5d598c5` | Implemented the core printf function |
| `dd9b3c2` | Integrated the print handlers |
| `68df7d8` | Added support for %d and %i |

### Saad Oshun

Responsibilities:

- Created the initial main.h header file.
- Implemented print_char.
- Implemented print_string.
- Implemented print_percent.
- Prepared the initial README documentation.
- Created the initial project flowchart.

Relevant commit:

| Commit | Contribution |
|--------|--------------|
| `1ed5e72` | Added the header, print handlers, README and flowchart |

### Collaboration and Integration

The implementation was divided into core formatting
responsibilities and individual printing handlers.

The core formatting function determines which handler
should process each conversion specifier.

The printing handlers perform the corresponding output
operations and return the number of printed bytes.

The components were developed separately and integrated
using Git branches and merge operations.

## Individual Technical Analysis

Ghala Alamro completed an independent AI-assisted
technical review of the implementation.

Selected focus area:

**Format String Parsing and Specifier Resolution**

The analysis covers:

- Format string parsing.
- Specifier detection.
- Variadic argument consumption.
- Malformed format strings.
- Undefined behavior.
- Integer representation.
- AI feedback evaluation.
- Technical limitations of AI-assisted code review.

The review is available through the following links:

- [Individual Technical Review](POST.md)
- [Published LinkedIn Article](https://www.linkedin.com/pulse/can-ai-reliably-review-c-code-critical-analysis-mohammed-alamro--zt48f)

## References

- [C Standard Library Documentation](https://en.cppreference.com/w/c)
- [Formatted Output Functions](https://en.cppreference.com/w/c/io/fprintf)
- [Variadic Functions](https://en.cppreference.com/w/c/variadic)
- [ISO C Committee Draft N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)

## Authors

- Ghala Alamro
- Saad Oshun

Holberton School — Tuwaiq Academy
