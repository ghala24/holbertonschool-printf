#include "main.h"

/**
 * print_int - Prints a signed integer
 * @n: Integer to print
 *
 * Return: Number of bytes printed, or -1 on failure
 */
int print_int(int n)
{
	unsigned int num;
	int count = 0, result;
	char digits[sizeof(int) * 8];
	int i = 0;

	if (n < 0)
	{
		if (print_char('-') < 0)
			return (-1);
		count++;
		num = 0U - (unsigned int)n;
	}
	else
		num = (unsigned int)n;

	do {
		digits[i++] = (num % 10) + '0';
		num /= 10;
	} while (num != 0);

	while (i > 0)
	{
		result = print_char(digits[--i]);
		if (result < 0)
			return (-1);
		count += result;
	}
	return (count);
}
