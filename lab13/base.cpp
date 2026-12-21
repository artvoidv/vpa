#include <iostream>
#include <cstdio>
#include <ctime>
#include <cstdlib>
#include <cstdint>

class Time
{
	private:
		uint8_t h, m;
	public:
		void set(uint8_t h);
		void set(uint8_t h, uint8_t m);
		int print(void);
		void addMinutes(uint8_t m);
};

void
Time::set(uint8_t h)
{
	this->h = h % 24;
	this->m = 0;
}

void
Time::set(uint8_t h, uint8_t m)
{
	this->h = (h+m/60) % 24;
	this->m = m % 60;
}

void
Time::addMinutes(uint8_t m)
{
	this->h = (this->h + ((this->m + m)/60)) % 24;
	this->m = (this->m + m%60) % 60;
}

int
Time::print(void)
{
	return std::printf("%02u:%02u\n", this->h, this->m);
}

int
main(void)
{
	Time t;
	t.set(25, 100);
	(void)t.print();
	t.addMinutes(19);
	(void)t.print();
	std::puts("---");
	t.set(23, 59);
	(void)t.print();
	t.addMinutes(1);
	(void)t.print();
	return 0;
}
