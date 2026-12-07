#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <cstddef>
#include <ctime>

#define FAILMSG "Ошибка ввода, введите еще раз: "
#define CINRETVAR status
#include "../util.h"

void
printarr(int *a, size_t s)
{
	if (!a || !s) return;
	for (size_t i = 0; i < s; ++i)
		std::printf(" %d ", a[i]);
	std::putchar('\n');
}

int
multiply_array(int *a, size_t s, int f)
{
	if (!a || !s) return 1;
	if (!f) {
		for (size_t j = 0; j < s; ++j)
			a[j] = 0;
		return 0;
	}
	size_t i;
	i = 0;
	for (; i < s; ++i) {
		if (a[i] > (INT_MAX/f))
			goto fail;
		a[i] *= f;
	}
	return 0;
fail:
	while (i > 0)
		a[i--] /= f;
	return 1;
}

int
main(void)
{
	std::srand((unsigned)std::time(NULL));

	int status, factor;
	size_t size;
	std::printf("Введите размер массива: ");
	getfromcin(size);

	int *arr;
	errno = 0;
	arr = (int *)std::malloc(sizeof(int) * size);
	if (!arr) {
		std::perror("malloc");
		exit(1);
	}
	for (size_t i = 0; i < size; ++i)
		arr[i] = rand() % 50000;

	std::printf("Изначальный массив: ");
	printarr(arr, size);
	std::printf("Введите число на которое умножить: ");
	getfromcin(factor);
	if (multiply_array(arr, size, factor)) {
		std::printf("в результате умножения возникла ошибка intager overflow, массив не изменен\n");
		std::free(arr);
		exit(1);
	}
	std::printf("Массив после умножения: ");
	printarr(arr, size);
	std::free(arr);
	return 0;
}
