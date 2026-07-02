*This project has been created has part of the 42 curriculum by haraujo-.*

# ft_printf (With Bonus)

## Description

The ft_printf project is a custom recoding of the standard C library function printf. The goal of this project is to understand variable argument lists in C (using stdarg.h) and to master advanced string manipulation, parsing, and formatting.This implementation includes both the mandatory functions and the bonus requirements, handling various data types, flags, field width, and precision modifiers.FeaturesMandatory Specifiers: %c, %s, %p, %d, %i, %u, %x, %X, %%.Bonus Flags: -, 0, ., #,   (space), and +.Dynamic Width & Precision: Fully manages field padding and truncation.

## Instructions

### Compilation

The project compiles into a static library named libftprintf.a. The Makefile includes the standard rules and prevents relinking.To compile the library with all bonus features, run:bash
```
make
```
Clean Rules:
To remove object files: make cleanTo remove object files and the library: make fcleanTo rebuild everything from scratch: make reExecution & UsageTo use ft_printf in your own C projects, include the header and link the compiled library:Include the header in your code:
```
#include "ft_printf.h" or #include "ft_printf_bonus.h" (for bonus)
```
Compile your source files alongside libftprintf.a:bashg
```
cc main.c libftprintf.a -o my_program
```
Usage ExamplesHere are some examples of how this implementation handles complex formatting combining flags, width, and precision:cft_printf("%+d\n", 42);        // Outputs: "+42"

```
ft_printf("%#x\n", 255);       // Outputs: "0xff"
ft_printf("%05d\n", 42);       // Outputs: "00042"
ft_printf("%-10s!\n", "test"); // Outputs: "test      !"
ft_printf("%.5d\n", 42);       // Outputs: "00042"
```

## Resources & AI Use

### Classic References

Man printf(3) - The official Linux programmer's manual for printf.Secrets of printf - A deep dive into formatting mechanics and internal behavior.stdarg.h documentation - Guide on handling variable arguments in C.

### AI Acknowledgment & Use

CaseArtificial Intelligence (Large Language Models) was utilized during the development of this project strictly as a conceptual and educational assistant. No direct code was generated.AI was used for the following tasks:Flag Logic Clarification: Understanding the prioritization and conflicts between overlapping flags (e.g., how - overrides 0, and how + overrides space).Parsing Strategies: Conceptualizing how to efficiently parse width and precision sequentially without breaking the main specifier detection loop.Padding Calculations: Formulating the mathematical logic required to calculate accurate padding sizes for strings and numbers when width and precision interact.