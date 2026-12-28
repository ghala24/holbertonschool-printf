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
