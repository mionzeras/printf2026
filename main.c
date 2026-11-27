#include "ft_printf.h"
#include <stdio.h>

/*
** Testes do ft_printf: compara a saída e o retorno com o printf original.
**
** Compilar (depois de rodar `make`):
**     cc -Wall -Wextra -Werror main.c libftprintf.a -o tests && ./tests
**
** Este arquivo NÃO faz parte da entrega (não entra no SRC do Makefile).
*/

int	main(void)
{
	int		a;
	int		b;
	int		x;
	char	*null_str;

	null_str = NULL;
	setbuf(stdout, NULL);

	printf("\n===== %%c =====\n");
	a = ft_printf("[%c] [%c] [%c]\n", 'a', 'Z', '7');
	b = printf("[%c] [%c] [%c]\n", 'a', 'Z', '7');
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%s =====\n");
	a = ft_printf("[%s] [%s]\n", "Gabriel", "");
	b = printf("[%s] [%s]\n", "Gabriel", "");
	printf("retornos: %d %d\n", a, b);
	a = ft_printf("[%s]\n", null_str);
	b = printf("[%s]\n", null_str);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%p =====\n");
	a = ft_printf("[%p] [%p]\n", &x, "");
	b = printf("[%p] [%p]\n", &x, "");
	printf("retornos: %d %d\n", a, b);
	a = ft_printf("[%p]\n", NULL);
	b = printf("[%p]\n", NULL);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%d =====\n");
	a = ft_printf("[%d] [%d] [%d]\n", 0, 42, -42);
	b = printf("[%d] [%d] [%d]\n", 0, 42, -42);
	printf("retornos: %d %d\n", a, b);
	a = ft_printf("[%d] [%d]\n", INT_MIN, INT_MAX);
	b = printf("[%d] [%d]\n", INT_MIN, INT_MAX);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%i =====\n");
	a = ft_printf("[%i] [%i] [%i]\n", 0, 2026, -2026);
	b = printf("[%i] [%i] [%i]\n", 0, 2026, -2026);
	printf("retornos: %d %d\n", a, b);
	a = ft_printf("[%i] [%i]\n", INT_MIN, INT_MAX);
	b = printf("[%i] [%i]\n", INT_MIN, INT_MAX);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%u =====\n");
	a = ft_printf("[%u] [%u] [%u]\n", 0, 42, -1);
	b = printf("[%u] [%u] [%u]\n", 0, 42, -1);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%x =====\n");
	a = ft_printf("[%x] [%x] [%x] [%x]\n", 0, 15, 255, -1);
	b = printf("[%x] [%x] [%x] [%x]\n", 0, 15, 255, -1);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%X =====\n");
	a = ft_printf("[%X] [%X] [%X] [%X]\n", 0, 15, 255, -1);
	b = printf("[%X] [%X] [%X] [%X]\n", 0, 15, 255, -1);
	printf("retornos: %d %d\n", a, b);

	printf("\n===== %%%% =====\n");
	a = ft_printf("[%%] [100%%]\n");
	b = printf("[%%] [100%%]\n");
	printf("retornos: %d %d\n", a, b);

	return (0);
}
