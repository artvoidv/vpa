#include <iostream>
#include <string>
#include <cstdio>
#include <ctime>
#include <cstdlib>
#include <cstdint>
#include <errno.h>

class str
{
	private:
		char *s = NULL;
		size_t lenght = 0;
		size_t capacity = 0;
		int initstr(void); /* initializy arr with 1 capacity */
		int realstr(size_t s); /* reallocates with size_t ceiled to power of two, size_t s shouldn't include lenght or capacity */
	public:
		int scat(const char *app);
		int scat(std::string app);
		int print(void);
		char *getStr(void);
		size_t getLenght(void);
#ifndef nopubliccapacity
		size_t getCapacity(void);
#endif
};

size_t
str::getLenght(void)
{
	return this->lenght;
}
#ifndef nopubliccapacity
size_t
str::getCapacity(void)
{
	return this->capacity;
}
#endif
char *
str::getStr(void)
{
	return this->s;
}

int
str::print(void)
{
	if (this->s == NULL || this->capacity == 0) initstr();
	return std::printf("%s\n", this->s);
}

int
str::initstr(void)
{
	if (this->s != NULL || this->capacity != 0) return 0;
	errno = 0;
	char *t = (char *)std::malloc(1);
	if (!t) {
		std::perror("malloc");
		this->capacity = 0;
		this->s = NULL;
		return 1;
	}
	this->s = t;
	this->s[0] = '\0';
	this->lenght = 0;
	this->capacity = 1;
	return 0;
}

int
str::realstr(size_t s)
{
	if (this->s == NULL || this->capacity == 0) return 1; /* str not initialized */
	size_t newsize = this->capacity * (1+((this->lenght+s+1)/(this->capacity)));
	errno = 0;
	char *t = (char *)std::realloc(this->s, newsize);
	if (!t) {
		std::perror("realloc");
		return 1;
	}
	this->s = t;
	this->capacity = newsize;
	return 0;
}

int
str::scat(std::string app)
{
	return scat(app.c_str());
}

int
str::scat(const char *app)
{
	if (initstr()) return 1;
	size_t s = std::strlen(app);
	if (realstr(s)) return 1;
	size_t i = 0;
	for (; i < s; ++i) {
		this->s[(this->lenght)++] = app[i];
	}
	this->s[(this->lenght)] = '\0';
	return 0;
}

int
main(void)
{
#define printstr(s) do {\
		s.print(); \
		std::printf("len: %zu\n", s.getLenght()); \
} while(0);
	str s;
	s.scat("hello world ");
	printstr(s);
#ifndef nopubliccapacity
	std::printf("cap: %zu\n", s.getCapacity());
#endif
	int i = 2;
	while(i) {
		s.scat("| hello world ");
		printstr(s);
#ifndef nopubliccapacity
		std::printf("cap: %zu\n", s.getCapacity());
#endif
		--i;
	}
	std::free(s.getStr());
	return 0;
}
