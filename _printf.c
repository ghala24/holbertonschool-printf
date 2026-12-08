#include "main.h"

/**
 * handle_format - Handles a conversion specifier
 * @specifier: Conversion character
 * @args: Pointer to variadic arguments
 *
 * Return: Number of bytes printed, or -1 on failure
 */
static int handle_format(char specifier, va_list *args)
{
	int result;

	if (specifier == 'c')
		return (print_char(va_arg(*args, int)));

	if (specifier == 's')
		return (print_string(va_arg(*args, char *)));

	if (specifier == '%')
		return (print_percent());

	if (specifier == 'd' || specifier == 'i')
		return (print_int(va_arg(*args, int)));

	result = print_percent();
	if (result < 0)
		return (-1);

	result = print_char(specifier);
	if (result < 0)
		return (-1);

	return (result + 1);
}

/**
 * _printf - Produces output according to a format
 * @format: Format string
 *
 * Return: Number of bytes printed, or -1 on failure
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0, result;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
				result = -1;
			else
				result = handle_format(format[i], &args);
		}
		else
			result = print_char(format[i]);

		if (result < 0)
		{
			va_end(args);
			return (-1);
		}
		count += result;
		i++;
	}
	va_end(args);
	return (count);
}
