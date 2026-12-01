#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <iostream>

#define FAILMSG "Ошибка ввода, введите еще раз: "
#define CINRETVAR cinstatus
#include "../../util.h"

int
search(int *arr, int size, int num, int *status)
{
  if (!arr || !size || !status) return -1;
  *status = 0;

  int res, left, right;
  left = 0;
  right = size - 1;
  while (left <= right) {
    res = left + (right - left) / 2;
    if (arr[res] == num) {
      *status = 1;
      return res;
    }
    if (num < arr[res]) {
      right = res - 1;
    } else {
      left = res + 1;
    }
  }
  return -1;
}

int
main(void)
{
  size_t size;
#ifndef TEST
  std::printf("Введите размер массива: ");
#endif
  int cinstatus;
  getfromcin(size);

  int *numbers = (int *)malloc(size * sizeof(int));

  int tmp, prev;
  tmp = prev = INT_MIN;
  for (size_t i = 0; i < size; ++i) {
#ifndef TEST
    std::printf("Введите элемент массива #%zu : ", i);
#endif
    do {
      getfromcin(tmp);
      if (tmp < prev)
        std::printf("Каждый следующий массив должен быть больше предыдущего\n%s", FAILMSG);
    } while (tmp < prev);
    numbers[i] = tmp;
    prev = tmp;
  }
#ifndef TEST
  std::printf("Введите число для поиска: ");
#endif
  int tofind;
  getfromcin(tofind);

#ifdef TEST
  std::printf("Массив длинной %zu:", size);
  for (size_t i = 0; i < size; ++i)
    std::printf(" %d ", numbers[i]);
  std::printf("\nЧисло для поиска: %d\n", tofind);
#endif

  size_t index;
  int status;
  index = status = 0;
  index = search(numbers, size, tofind, &status);
  if (status) {
    std::printf("Число %d найдено в массиве на индексе %zu\n", tofind, index);
  } else {
    std::printf("Число %d не найдено в массиве\n", tofind);
  }
  return 0;
}
