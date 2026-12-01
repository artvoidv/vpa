#include <cstdio>
#include <cstddef>
#include <iostream>
#include <string>

#define FAILMSG "Ошибка ввода, введите еще раз: "
#define CINRETVAR status
#include "../../util.h"

int
replaceChar(std::string& str, char oldChar, char newChar)
{
  int res;
  res = 0;
  for (size_t i = 0 ; i < str.size(); ++i) {
    if (str[i] == oldChar) {
      str[i] = newChar;
      res++;
    }
  }
  return res;
}

int
main(void)
{
  std::string str;
  std::printf("Введите строку: ");
  if (!getline(std::cin, str, '\n')) { 
    std::fprintf(stderr, "Ошибка: getline");
    return 1;
  }
  std::printf("Оригинальная строка: %s\n", str.c_str());
  std::printf("Введите 2 символа через новую строку или пробел: с какого на какой заменять: ");
  char c[2];
/* indexes inverted */
  for (int i = 2; i; --i) {
    int status;
    getfromcin(c[i-1]);
  }

  int r = replaceChar(str, c[1], c[0]);
  std::printf("Строка после replaceChar() %c -> %c: %s\n",c[1], c[0], str.c_str());
  std::printf("Заменено %d символов\n", r);
  return 0;
}
