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
	if (!a) return;
	for (size_t i = 0; i < s; ++i)
		std::printf(" %d ", a[i]);
	std::putchar('\n');
}

int
main(void)
{
	std::srand((unsigned)std::time(NULL));

	int status, step;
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
		arr[i] = std::rand() % 50000;

	std::printf("Изначальный массив: ");
	printarr(arr, size);

	std::printf("Введите шаг: ");
	getfromcin(step);
	int *o = arr;
	int *end = arr -1 + size;
	std::printf("Элементы массива с шагом %d: ", step);
	do {
		std::printf(" %d ", arr[0]);
		arr += step;
	} while (arr <= end); // shouldnt segfault
	std::putchar('\n');
	std::free(o);
	return 0;
}