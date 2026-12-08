# holbertonschool-printf

Our own implementation of the C standard library function `printf`, called `_printf`.

## Description

`_printf` writes output to stdout according to a format string. Ordinary characters are copied as they are; each conversion specifier (starting with `%`) takes the next argument from the variadic list and prints it.

## Prototype

```c
int _printf(const char *format, ...);
```

**Return:** the number of characters printed (excluding the null byte), or `-1` on failure (`format` is `NULL`, or it ends with a lone `%`).

## Supported conversion specifiers

| Specifier | Prints |
|-----------|--------|
| `%c` | a single character |
| `%s` | a string (`(null)` if the pointer is `NULL`) |
| `%%` | a literal `%` |

An unknown specifier such as `%r` is printed as is (`%r`), like the standard `printf`.
- `%d`: Prints a signed decimal integer.
- `%i`: Prints a signed decimal integer.
## Flowchart

```mermaid
flowchart TD
    A([Start _printf]) --> B{format == NULL?}
    B -- Yes --> Z1([Return -1])
    B -- No --> C[va_start, count = 0, i = 0]
    C --> D{format i == end of string?}
    D -- Yes --> E[va_end] --> Z2([Return count])
    D -- No --> F{format i == '%'?}
    F -- No --> G[print_char format i]
    F -- Yes --> H[i++]
    H --> I{format i == end of string?}
    I -- Yes --> Z3([va_end, return -1])
    I -- No --> J{specifier?}
    J -- c --> K[print_char va_arg int]
    J -- s --> L[print_string va_arg char *]
    J -- % --> M[print_percent]
    J -- other --> N[print '%' + specifier]
    G --> O[count += printed, i++]
    K --> O
    L --> O
    M --> O
    N --> O
    O --> D
```

## Files

| File | Description |
|------|-------------|
| `main.h` | Header file: includes and all function prototypes |
| `_printf.c` | `_printf`: reads the format string and dispatches each specifier |
| `print_handlers.c` | `print_char`, `print_string`, `print_percent`: print with `write` |

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

## Example

```c
#include "main.h"

int main(void)
{
	_printf("Hello %s, %c%c%c 100%%\n", "Holberton", 'S', 'A', '!');
	return (0);
}
```

Output:

```
Hello Holberton, SA! 100%
```

## Authors

- Ghala Alamro
- Saad Oshun
