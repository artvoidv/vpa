#include <iostream>
#include <cstdio>
#include <cstdlib>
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

void
fillrandarr(int *a, size_t s)
{
	if (!a || !s) return;
	for (size_t i = 0; i < s; ++i)
		a[i] = std::rand() % 50000;
}

void
movearr(int **a, size_t *s, size_t i)
{
	if (!(*a) || !a || !(*s) || !s || i >= (*s)) return;
	if ((*s) < 2) {
		delete[] *a;
		*a = NULL;
		return;
	}
	--(*s);
	int *f = *a;
	try {
		*a = new int[*s];
	} catch (const std::bad_alloc &e) {
		std::cout << "Ошибка: " << e.what() << '\n';
		delete[] f;
		*a = NULL;
		return;
	}
	for (size_t j = 0; j < i; ++j)
		(*a)[j] = f[j];
	for (size_t j = i; j < (*s); ++j)
		(*a)[j] = f[j+1];
	delete[] f;
	return;
}

int
main(void)
{
	std::srand((unsigned)std::time(NULL));

	int status;
	size_t size;
	std::printf("Введите размер массива: ");
	getfromcin(size);
	if (!size) {
		std::printf("Размер должен быть больше нуля\n");
		return 1;
	}
	int *arr;
	try {
		arr = new int[size];
	} catch (const std::bad_alloc &e) {
		std::cout << "Ошибка: " << e.what() << '\n';
		return 1;
	}
	fillrandarr(arr, size);

	size_t todel;
	std::printf("Введите индекс для удаления: ");
	do {
		getfromcin(todel);
		if (todel >= size) std::printf("Индекс должен быть больше 0 и меньше или равен %zu, введите еще раз: ", size-1);
	} while (todel >= size); // arr[size] - segfault
	printarr(arr, size);
	movearr(&arr, &size, todel);
	if (!arr)
		return 1;
	printarr(arr, size);
	return 0;
}
