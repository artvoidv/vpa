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
	if (!s || !a) return;
	for (size_t i = 0; i < s; ++i)
		std::printf(" %d ", a[i]);
}

int *
getrandarr(size_t s)
{
	if (!s) return NULL;
	int *res;
	try {
		res = new int[s+1];
	} catch (const std::bad_alloc& e) {
		std::cout << "Ошибка: " << e.what() << '\n';
		return NULL;
	}
	res[0] = (int) s;
	for (size_t i = 0; i < s; ++i) {
		res[i+1] = std::rand() % 100;
	}
	return res;
}

int
main(void)
{
	int status;
	std::srand((unsigned)std::time(NULL));
	size_t w,h;
	std::printf("Введите длину: ");
	getfromcin(w);
	std::printf("Введите ширину: ");
	getfromcin(h);
	if (!(w*h)) {
		std::printf("Длина и ширина должныв быть больше нуля\n");
		return 1;
	}
	int **arr;
	try {
		arr = new int *[w*h];
	} catch (const std::bad_alloc& e) {
		std::cout << "Ошибка: " << e.what() << '\n';
		return 1;
	}
	size_t i;
	i = 0;
	for (; i < w*h; ++i) {
#ifndef noprint
		std::printf(" [%c] ", 'A' + (char)i);
#endif
		size_t tmp;
		do {
			tmp = std::rand() % 10;
		} while (!tmp);
		arr[i] = getrandarr(tmp);
		if (arr[i] == NULL)
			goto fail;
		if (!((i+1) % w))
			std::putchar('\n');
	}
	putchar('\n');
	i = 0;
	for (; i < w*h; ++i) {
#ifndef noprint
		std::putchar('A'+(char)i); 
		std::putchar(':');
#else
		std::printf("%6d: ", i);
#endif
		printarr(((arr[i])+1), (arr[i])[0] );
		delete[] arr[i];
		std::putchar('\n');
	}
	delete[] arr;
	return 0;
fail:
/* on fail i not allocated */
	while (i) {
		delete[] arr[--i];
	}
	delete[] arr;
	return 1;
}
