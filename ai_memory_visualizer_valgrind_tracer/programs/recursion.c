
#include <stdio.h>

/**
 * sum_to - recursively sums integers from n down to 1
 * @n: current integer
 * Return: sum from n down to 1
 */
static int sum_to(int n)
{
	if (n <= 0)
		return (0);

	return (n + sum_to(n - 1));
}

/**
 * main - demonstrates recursive stack frames
 * Return: 0 on success
 */
int main(void)
{
	printf("sum_to(3)=%d\n", sum_to(3));
	return (0);
}
