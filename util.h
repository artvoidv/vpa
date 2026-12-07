#ifndef UTIL_H
#define UTIL_H 1
#ifdef __cplusplus

#include <iostream>
#include <cstddef>
#include <cstdio>

#ifdef CINRETVAR
#ifdef FAILMSG
#define getfromcin(v) do { \
                      std::cin >> (v); \
                      CINRETVAR = std::cin.fail(); \
                      if (CINRETVAR) { \
                        std::printf(FAILMSG); \
                        std::cin.clear(); \
                        std::cin.ignore(INT_MAX, '\n'); \
                      } \
                    } while(CINRETVAR);
#else /* not FAILMSG */
#define getfromcin(v) do { \
                      std::cin >> (v); \
                      CINRETVAR = std::cin.fail(); \
                      if (CINRETVAR) { \
                        std::cin.clear(); \
                        std::cin.ignore(INT_MAX, '\n'); \
                      } \
                    } while(CINRETVAR);
#endif /* FAILMSG */
#endif /* CINRETVAR */

#endif /* __cplusplus */
#endif /* UTIL_H */
