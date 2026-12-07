#include <iostream>
#include <stdio.h>

#define FAILMSG "Ошибка ввода, введите еще раз: "
#define CINRETVAR status
#include "../util.h"

void
_swap(int *a, int *b)
{
	if (!a || !b) return;
	int t = *a;
	*a = *b;
	*b = t;
}

int
main(void)
{
	int a, b, status;
	std::printf("Введите значение a: ");
	getfromcin(a);
 	std::printf("Введите значение b: ");
	getfromcin(b);
	std::printf("Изначальные значения:           %p:%d\t%p:%d\n", (void *)&a, a, (void *)&b, b);
	_swap(&a, &b);
	std::printf("Значения после функции _swap(): %p:%d\t%p:%d\n", (void *)&a, a, (void *)&b, b);
	return 0;
}
