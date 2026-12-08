#include "main.h"

/**
 * print_char - Writes a single character to stdout
 * @c: The character to print
 *
 * Return: 1 on success, -1 on failure
 */
int print_char(char c)
{
	if (write(1, &c, 1) != 1)
		return (-1);
	return (1);
}

/**
 * print_string - Writes a string to stdout
 * @str: The string to print, "(null)" is printed if str is NULL
 *
 * Return: Number of characters printed, or -1 on failure
 */
int print_string(const char *str)
{
	int len = 0;

	if (str == NULL)
		str = "(null)";
	while (str[len] != '\0')
		len++;
	if (len == 0)
		return (0);
	if (write(1, str, len) != len)
		return (-1);
	return (len);
}

/**
 * print_percent - Writes a percent sign to stdout
 *
 * Return: 1 on success, -1 on failure
 */
int print_percent(void)
{
	return (print_char('%'));
}
