Can AI Reliably Review C Code? A Critical Analysis of a Custom printf Implementation
1. Introduction

As part of my learning journey at Holberton School and Tuwaiq Academy, I worked with my teammate to develop a custom implementation of the C standard library function printf.

Our implementation, called _printf, supports five conversion specifiers: %c, %s, %d, %i, and %%.

The purpose of this analysis is not to modify or improve the original code. Instead, it is to evaluate how effectively artificial intelligence can review a C codebase and identify its technical strengths, weaknesses, and limitations.

2. Focus Area

My selected focus area is Format String Parsing and Specifier Resolution.

I chose this area because format parsing is one of the most important responsibilities of a printf implementation. The function must distinguish ordinary characters from conversion specifiers and determine which function should handle each specifier.

Incorrect parsing can cause unexpected output, incorrect argument consumption, or unsafe memory access.

Our implementation uses a loop to examine the format string and a separate function, handle_format, to process conversion specifiers.

3. AI Prompt

The following prompt defines the code review:

Act as a critical C systems programming code reviewer.

Review the entire provided codebase of a custom printf implementation, taking into account the original project requirements and constraints.

Evaluate the following:

Code structure and readability.
Logical correctness.
Memory safety and low-level C concerns.
Edge cases and undefined behavior.
Efficiency and architectural decisions.

My primary focus area is Format String Parsing and Specifier Resolution. Provide a deeper technical analysis of the parsing logic, specifier detection, control flow, and handling of malformed format strings.

For every finding, identify the relevant file or function, explain the technical reasoning, and distinguish verified issues from assumptions.

Respect the original project constraints. Do not classify unsupported features as bugs unless they are explicitly required by the project specification.

Do not rewrite, refactor, optimize, or automatically fix the code.

If a claim cannot be verified from the provided code and requirements, explicitly state your uncertainty.

Your role is to review the code, not to implement changes.

4. Summary of AI Feedback

The preliminary AI-assisted review identified several important aspects of the implementation:

The separation of parsing and printing responsibilities makes the code easier to understand.
The implementation checks for a NULL format string.
A trailing percent character is detected before specifier processing.
Variadic arguments are cleaned up using va_end.
Unsupported conversion specifiers are printed literally.
Negative integer conversion uses unsigned arithmetic.
Some output operations require multiple system calls.
Extremely large outputs could cause integer overflow in the character counter.
The documentation contains an inaccurate comparison with standard printf.

These findings demonstrate that AI can identify both architectural strengths and potential technical problems. However, each finding requires verification.

5. Critical Evaluation

Format String Parsing

The _printf function examines the format string one character at a time. Ordinary characters are printed directly. When a percent character is detected, the function advances to the next character and identifies the conversion specifier.

For example:

_printf("Hello %s", "World");

The parser prints the ordinary characters and then passes the s specifier to the appropriate handler.

The separation between parsing and specifier resolution is a meaningful architectural decision. It reduces the responsibilities of the main function and makes the control flow easier to follow.

Handling Malformed Format Strings

A potential concern in format parsing is reading beyond the end of a string.

However, our implementation checks whether the character following a percent sign is the null terminator before calling handle_format.

Therefore, an input such as:

_printf("Hello %");

does not cause the parser to continue beyond the string terminator. Instead, it returns -1.

An AI reviewer should distinguish this protected case from a genuine out-of-bounds memory access.

It is also important to recognize that returning -1 does not undo characters already written to the output.

Unsupported Conversion Specifiers

Our implementation prints unsupported specifiers literally without consuming a variadic argument.

For example:

_printf("%k");

is expected to produce %k.

This behavior is deliberately implemented in our code. However, our README incorrectly suggests that standard printfguarantees the same behavior.

The C standard does not guarantee the behavior of invalid conversion specifications. Therefore, the custom implementation's behavior should not be presented as standard behavior.

This is a documentation issue rather than necessarily a defect in our custom parser.

Variadic Argument Safety

The implementation retrieves integer arguments using va_arg with the type int. This is appropriate for the supported integer conversions and ordinary character arguments.

The argument list is also passed to the specifier handler by reference, allowing argument consumption to continue in the correct order.

However, the implementation cannot reliably detect missing arguments or arguments of incompatible types. Such misuse can result in undefined behavior.

This limitation is related to the design of variadic functions in C and should not automatically be classified as a project-specific implementation bug.

Memory Management

The reviewed implementation does not use dynamic memory allocation. Consequently, claims about missing calls to freewould not be supported by this codebase.

Nevertheless, the absence of dynamic allocation does not guarantee complete memory safety. Invalid string pointers and incorrect variadic arguments remain possible risks.

Another important detail is the handling of negative integers. The conversion uses unsigned arithmetic rather than directly negating a signed integer. This avoids the common signed overflow problem associated with INT_MIN.

Efficiency and Architectural Constraints

The review identified that ordinary characters and integer digits are printed through individual calls to write.

This creates potential performance limitations because system calls introduce overhead.

However, identifying a performance limitation is not the same as proving that the implementation violates its requirements. Buffering must be evaluated against the original project specification.

Similarly, suggesting support for additional conversion specifiers would not demonstrate a genuine defect if those conversions were outside the required scope.

Remaining Uncertainty

The character counter uses the int type. Extremely large outputs could cause signed integer overflow.

Although this is a technically valid concern, its practical impact was not measured during this static analysis.

No performance benchmarks, runtime memory analysis, or exhaustive tests were conducted as part of this review. Therefore, these findings should not be presented as experimental results.

6. Reflection on AI as a Reviewer

AI can be a useful tool for reviewing systems programming projects. It can quickly identify suspicious patterns, explain unfamiliar concepts, and highlight potential edge cases.

However, AI does not always distinguish between actual implementation defects, theoretical risks, and missing features that were never required.

In low-level C programming, this distinction is particularly important because memory safety, undefined behavior, and variadic argument handling require precise reasoning.

A recommendation that appears reasonable may introduce new problems if it ignores the original architecture or project constraints.

This experience highlights the importance of treating AI as a supporting reviewer rather than a replacement for human technical judgment.

7. Conclusion

AI-assisted code review can provide valuable insights, but its findings should not be accepted without verification.

A reliable review requires understanding the source code, checking the relevant language rules, respecting project constraints, and distinguishing confirmed findings from assumptions.

In systems programming, AI is most useful as an additional perspective. The programmer remains responsible for evaluating the evidence and making informed technical decisions.

Project repository:

https://github.com/ghala24/holbertonschool-printf

Technical reference:

https://en.cppreference.com/w/c/io/fprintf

#CProgramming #SystemsProgramming #CodeReview #ArtificialIntelligence #HolbertonSchool #TuwaiqAcademy

---

# Supplementary Individual Technical Analysis

**Author:** Ghala Alamro

**Project:** AI-Assisted Code Reviewer — printf

**Selected Focus Area:** Format String Parsing and Specifier Resolution

**Analysis Method:** Static source code review

**Original Publication:** December 14, 2026

This supplementary analysis expands on the original
published article and provides additional evidence of
my understanding of the implementation, individual
contributions and evaluation of AI-generated feedback.

## 1. Individual Contribution and Responsibilities

My primary responsibility in the original printf
integration project was the implementation of the core
formatting logic.

I implemented the _printf function, which coordinates
format string traversal, conversion specifier detection,
variadic argument management and return value tracking.

I also integrated the printing functions developed by
my teammate and implemented signed decimal integer
conversions for %d and %i.

### Evidence of Contribution

| Commit | Description |
|--------|-------------|
| `2bdb5dd` | Initialized the project |
| `5d598c5` | Implemented the core printf function |
| `dd9b3c2` | Integrated the printing handlers |
| `68df7d8` | Implemented signed integer conversions |

My teammate, Saad Oshun, implemented the initial
character, string and percent printing handlers,
prepared the header file and created the initial
documentation and flowchart.

His contribution is recorded in commit `1ed5e72`.

Understanding the complete program required examining
the interaction between my formatting logic and the
printing functions developed by my teammate.

## 2. Complete Program Walkthrough

Consider the following function call:

```c
_printf("Hi %s %d", "Ghala", 24);
```

### Step 1. Format Validation

The function begins by checking whether the format
pointer is NULL.

```c
if (format == NULL)
    return (-1);
```

This prevents the program from dereferencing a NULL
format pointer.

### Step 2. Variadic Argument Initialization

The function initializes the argument list using:

```c
va_start(args, format);
```

The format parameter is the last named parameter
before the variadic arguments.

The argument list provides access to the additional
arguments supplied by the caller.

### Step 3. Ordinary Character Processing

The parser examines the format string one character
at a time.

The characters H, i and the following space are
printed using print_char.

The accumulated count becomes 3.

### Step 4. String Conversion

When the parser encounters %s, it advances past the
percent character and calls handle_format.

The corresponding argument is retrieved using:

```c
va_arg(*args, char *)
```

The retrieved pointer is passed to print_string.

The string "Ghala" contains five bytes, so the
accumulated count becomes 8.

### Step 5. Processing the Remaining Space

The next space is printed as an ordinary character.

The accumulated count becomes 9.

### Step 6. Integer Conversion

The parser encounters %d and retrieves the next
argument using:

```c
va_arg(*args, int)
```

The integer 24 is passed to print_int.

The function extracts its decimal digits and prints
them in the correct order.

The accumulated count becomes 11.

### Step 7. Cleanup and Return

When the parser reaches the null terminator, it calls:

```c
va_end(args);
```

The function returns the total number of printed bytes.

Expected output:

```text
Hi Ghala 24
```

Expected return value:

```text
11
```

### Execution Trace

| Operation | Printed Output | Accumulated Count |
|-----------|----------------|-------------------|
| Print H | H | 1 |
| Print i | i | 2 |
| Print space | Space | 3 |
| Process %s | Ghala | 8 |
| Print space | Space | 9 |
| Process %d | 24 | 11 |

This walkthrough demonstrates how the main formatting
function interacts with the printing handlers and
maintains the final return value.

## 3. Selected Focus Area

### Format String Parsing and Specifier Resolution

I selected this focus area because the parser controls
the relationship between the format string, the variadic
arguments and the printing functions.

An incorrect parsing decision can cause:

- Incorrect argument consumption.
- Incorrect output.
- Invalid memory access.
- Unexpected return values.
- Undefined behavior.

The parser must distinguish between ordinary characters,
valid conversion specifiers, unsupported conversion
specifiers and incomplete conversion sequences.

### Parser Control Flow

The main parsing loop is controlled by:

```c
while (format[i] != '\0')
```

The parser checks whether the current character is
a percent sign.

```c
if (format[i] == '%')
```

When a percent sign is detected, the parser advances
the index before evaluating the conversion character.

This additional index movement is necessary because
a conversion sequence contains both the percent sign
and its corresponding specifier.

For ordinary characters, the parser advances once.

For supported two-character conversion sequences,
the parser advances twice.

## 4. Malformed Format Strings

Consider the following input:

```c
_printf("Hello %");
```

After processing the percent sign, the parser increments
the format index.

The next character is the null terminator.

The implementation checks this condition before calling
handle_format.

```c
if (format[i] == '\0')
    result = -1;
```

The function subsequently performs cleanup and returns -1.

The previously printed characters remain visible because
write operations have already occurred.

This distinction is important when evaluating a possible
out-of-bounds access.

Advancing the index to the null terminator is valid for
a properly terminated string. Reading beyond the
terminator would require additional movement that does
not occur along this error path.

## 5. Unsupported Specifiers and Argument Consumption

Consider the following example:

```c
_printf("%k %d", 42);
```

The conversion %k is unsupported.

The dispatcher prints the percent sign and the
unsupported character without calling va_arg.

The following %d conversion retrieves the integer 42.

Expected output:

```text
%k 42
```

Expected return value:

```text
5
```

This example demonstrates why unsupported conversion
handling must preserve the position of the variadic
argument list.

If the unsupported conversion consumed an argument,
the following %d would attempt to retrieve another
argument that was never supplied.

That situation could result in undefined behavior.

The standard printf function does not provide a
portable reference result for invalid conversion
specifications.

## 6. Variadic Arguments and C Semantics

The implementation uses the following macros:

- va_start
- va_arg
- va_end

The argument list is passed to handle_format through
a pointer to va_list.

```c
static int handle_format(char specifier, va_list *args)
```

This design allows the dispatcher to access and advance
the argument list maintained by the main formatting
function.

### Character Argument Promotion

The implementation retrieves character arguments using:

```c
va_arg(*args, int)
```

In variadic function calls, arguments of types such
as char undergo integer promotion.

On the target platform, an ordinary char argument is
promoted to int.

Retrieving it directly as char would therefore be
technically incorrect.

### String Arguments

String arguments are retrieved using:

```c
va_arg(*args, char *)
```

The implementation expects the corresponding argument
to provide a suitable character pointer.

Although the function handles NULL string pointers,
it cannot generally verify whether an arbitrary
non-NULL pointer refers to accessible, null-terminated
memory.

### Missing or Incompatible Arguments

Consider the following invalid call:

```c
_printf("%d %d", 42);
```

The format requests two integer arguments, but only
one argument is supplied.

The second va_arg operation would attempt to retrieve
a nonexistent argument.

This produces undefined behavior.

Standard variadic argument facilities do not provide
a general mechanism for detecting the number or types
of arguments supplied by the caller.

## 7. Dispatcher Logic and Function Pointers

The current implementation uses conditional dispatch.

For example:

```c
if (specifier == 'd' || specifier == 'i')
    return (print_int(va_arg(*args, int)));
```

The dispatcher explicitly checks the conversion
specifier and directly calls the appropriate function.

A function pointer provides an alternative mechanism
for selecting a function at runtime.

A possible common function pointer type would be:

```c
typedef int (*handler_t)(va_list *);
```

A dispatch table could associate each conversion
specifier with a compatible handler.

However, the current implementation contains functions
with different parameter types.

```c
int print_char(char c);
int print_string(const char *str);
int print_percent(void);
int print_int(int n);
```

These functions cannot safely be called through a
single incompatible function pointer type.

A function pointer architecture would require compatible
wrapper functions or a redesigned handler interface.

### Technical Evaluation

Conditional dispatch provides a straightforward solution
for the current number of conversion specifiers.

A function pointer table could improve extensibility
when additional conversion specifiers are introduced.

However, replacing the existing architecture would
require implementation changes outside the scope of
this review.

The absence of function pointers alone does not
demonstrate incorrect formatting behavior.

## 8. Integer Conversion and INT_MIN

The integer printing function contains the following
expression:

```c
num = 0U - (unsigned int)n;
```

This expression is important when handling the smallest
representable signed integer.

For a 32-bit signed int:

```text
INT_MIN = -2147483648
INT_MAX =  2147483647
```

The positive mathematical magnitude of INT_MIN cannot
be represented by a signed 32-bit int.

Therefore, directly evaluating -n when n equals INT_MIN
can cause signed integer overflow.

The conversion to unsigned int occurs before subtraction.

Unsigned arithmetic is defined modulo UINT_MAX + 1.

For a 32-bit unsigned int, the calculation produces
the unsigned magnitude 2147483648.

This allows the function to process the decimal digits
without performing an overflowing signed negation.

### Reverse Digit Extraction

The implementation extracts digits using:

```c
digits[i++] = (num % 10) + '0';
num /= 10;
```

The modulo operator obtains the final decimal digit.

Adding the character constant '0' converts the numeric
digit to its corresponding character representation.

For example, the value 456 produces the following
extraction sequence:

| Number | Extracted Digit |
|--------|-----------------|
| 456 | 6 |
| 45 | 5 |
| 4 | 4 |

The digits are stored in reverse order.

The subsequent printing loop traverses the stored
digits backward.

```c
result = print_char(digits[--i]);
```

The final printed result is 456.

The do-while loop also ensures that zero produces
one printed decimal digit.

## 9. Critical Classification of AI Feedback

The following classification expands on the feedback
summarized in the original article.

The findings were evaluated against the actual source
code and the documented project constraints.

### Finding 1. Separation of Responsibilities

**Classification:** Correct and useful.

The AI review identified the separation between parsing
and printing responsibilities as a strength.

I verified this by examining _printf.c, print_handlers.c
and print_int.c.

The parsing function determines the requested operation,
while the printing handlers perform the output.

This observation is supported by the implementation.

### Finding 2. Handling of Trailing Percent Signs

**Classification:** Correct and useful.

The review identified the check for incomplete conversion
sequences.

I verified that the parser checks for the null terminator
before calling handle_format.

The function also calls va_end before returning through
the relevant error path.

This finding is supported by the control flow.

### Finding 3. Multiple Write Operations

**Classification:** Correct observation requiring context.

The review identified repeated write operations as
a potential performance limitation.

I agree that individual system calls can introduce
additional overhead.

However, I would challenge any conclusion that this
automatically represents a correctness defect or a
violation of the project requirements.

The current implementation performs direct output,
and no performance measurements were included in
the original review.

The observation identifies a possible optimization
opportunity, but its practical impact remains unverified.

### Finding 4. Character Counter Overflow

**Classification:** Technically valid but unverified
in practice.

The review identified the possibility of signed integer
overflow in the character counter.

The implementation stores the accumulated byte count
in an int.

```c
count += result;
```

If the mathematical result exceeds INT_MAX, signed
integer overflow can occur.

The concern is technically valid.

However, the original static review did not establish
a practical input that reproduced the condition.

I therefore distinguish the potential risk from an
experimentally demonstrated failure.

### Finding 5. Unsupported Conversion Specifications

**Classification:** Correct documentation concern.

The review identified an inaccurate comparison between
the custom implementation and standard printf.

The original README implied that standard printf
guarantees literal output for unsupported conversion
specifiers.

According to ISO C, an invalid conversion specification
results in undefined behavior.

The custom implementation deliberately prints unsupported
conversion sequences literally.

My conclusion is that the original documentation required
correction, while the custom behavior itself must be
evaluated against the assignment requirements.

### Finding 6. Unsigned Integer Arithmetic

**Classification:** Correct and technically important.

The review recognized that unsigned arithmetic is used
to handle negative integer conversion.

I verified the expression in print_int.c and examined
its behavior for INT_MIN.

The use of unsigned subtraction avoids performing a
potentially overflowing signed negation.

This finding is supported by C integer conversion
and arithmetic rules.

## 10. Challenging Potentially Misleading Conclusions

A critical reviewer should distinguish an observed
implementation detail from an unsupported conclusion.

The following examples illustrate conclusions that
would require rejection or further evidence. They are
independent technical counterexamples and are not
presented as quotations from the original AI response.

### Claim 1. A trailing percent sign necessarily causes
an out-of-bounds read.

**Evaluation:** Incorrect for this implementation.

The parser checks the null terminator immediately after
advancing past the percent sign.

The error path performs cleanup before returning -1.

### Claim 2. Missing free calls necessarily indicate
a memory leak.

**Evaluation:** Unsupported by the implementation.

The reviewed source files do not allocate heap memory.

The integer digit buffer has automatic storage duration.

Consequently, calling free on this buffer would be
technically invalid.

### Claim 3. All unsupported conversion specifiers are
implementation bugs.

**Evaluation:** Misleading without project context.

The required set of conversions determines the scope
of the implementation.

Additional conversions may represent optional features.

Their absence alone does not establish a violation
of the assignment requirements.

### Claim 4. Directly negating a negative integer is
always safe.

**Evaluation:** Technically unsafe.

Direct negation can overflow when the input is INT_MIN
on a platform with an asymmetric signed integer range.

The existing unsigned arithmetic avoids this risk.

## 11. Limitations of the Review

The original analysis was primarily based on static
inspection of the source code.

The following limitations must be acknowledged:

- No performance benchmarks were conducted as part
  of the original AI review.
- Runtime memory analysis was not performed as part
  of that review.
- Extremely large output conditions were not reproduced.
- Theoretical risks were distinguished from verified
  implementation defects.
- The review does not establish correctness for every
  possible input.

Further validation could include controlled boundary
testing, return value comparisons and runtime analysis.

## 12. Individual Reflection

Reviewing a codebase that I helped implement required
me to examine both my own design decisions and the
interaction between different project components.

The most important technical consideration was the
relationship between format string parsing and variadic
argument consumption.

A small parsing mistake can affect subsequent arguments,
produce incorrect output or trigger undefined behavior.

The review also demonstrated the importance of examining
the assumptions behind AI-generated feedback.

A performance observation does not automatically
establish a correctness defect.

A theoretical risk does not establish that a failure
has occurred.

A suggested feature does not establish that an assignment
requirement has been violated.

My responsibility as the developer is to verify each
technical claim against the source code, language
semantics and project requirements before accepting it.

## 13. Technical References

- [ISO C Committee Draft N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)
- [C Variadic Functions](https://en.cppreference.com/w/c/variadic)
- [va_arg](https://en.cppreference.com/w/c/variadic/va_arg)
- [C Integer Conversions](https://en.cppreference.com/w/c/language/conversion)
- [Formatted Output Functions](https://en.cppreference.com/w/c/io/fprintf)

Relevant ISO C sections:

- Section 6.2.5 — Types and unsigned arithmetic.
- Section 6.3.1.3 — Signed and unsigned integer conversions.
- Section 6.5.2.2 — Function calls and argument promotions.
- Section 7.16 — Variable arguments.
- Section 7.21.6.1 — Formatted output.

## 14. Project Links

- [Original Published Article](https://www.linkedin.com/pulse/can-ai-reliably-review-c-code-critical-analysis-mohammed-alamro--zt48f)
- [Project Repository](https://github.com/ghala24/holbertonschool-printf)
- [Project Documentation](README.md)
- [Core Implementation](_printf.c)
- [Printing Handlers](print_handlers.c)
- [Integer Conversion](print_int.c)

