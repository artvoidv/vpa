#include <cstdio>
#include <cstddef>
#include <iostream>

#define FAILMSG "Ошибка ввода, введите еще раз: "
#define CINRETVAR status
#include "../../util.h"

int
square(int &value)
{
  value = (value) * (value);
  if (value < 0) return 1;
  return 0;
}

int
main(void)
{
  int number;
  std::printf("Введите число: ");

  int status;
  getfromcin(number);
  std::printf("Изначальное число: %d\n", number);
  if (square(number)) {
    std::fprintf(stderr, "Ошибка: переполнение %lu-байтового int\n", sizeof(int));
    return 1;
  }
  std::printf("Значение после square(): %d\n", number);
  return 0;
}
