#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <ctime>

#define FAILMSG "Ошибка ввода, введите еще раз: "
#define CINRETVAR status
#include "../util.h"

void
printnarr(int *a, size_t s)
{
	if (!a || !s) return;
	for (size_t i = 0; i < s; ++i)
		std::printf(" %d ", a[i]);
	std::putchar('\n');
}
void
printbarr(int *a, size_t s)
{
	if (!a || !s) return;
	do {
		std::printf(" %d ", a[--s]);
	} while (s > 0);
	std::putchar('\n');
}

void
fillrandarr(int *a, size_t s)
{
	if (!a || !s) return;
	for (size_t i = 0; i < s; ++i)
		a[i] = std::rand() % 50000;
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
	} catch (const std::bad_alloc& e) {
		std::cout << "Ошибка: " << e.what() << '\n';
		return 1;
	}
	fillrandarr(arr, size);

	printnarr(arr, size);
	printbarr(arr, size);

	delete[] arr;
	return 0;
}
