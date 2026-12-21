#include <iostream>
#include <string>
#include <cstdio>
#include <ctime>
#include <cstdlib>
#include <cstdint>
#include <errno.h>

class Graph
{
	private:
		int **list = NULL;
		size_t points = 0;
	public:
		int addpoint(void);
		int link(size_t a, size_t b, int size);
		int unlink(size_t a, size_t b);
		int **getList(void);
		size_t getPoints(void);
};

int
Graph::addpoint(void)
{
	this->points += 1;
	int **t = (int **)std::realloc(this->list, sizeof(int *) * (this->points));
	if (!t) {
		perror("realloc");
		return -1;
	}
	this->list = t;	t = NULL;
	this->list[(this->points)-1] = NULL;

	for (size_t i = 0; i < (this->points); ++i) {
		int *tm = (int *)std::realloc(this->list[i], sizeof(int) * (this->points));
		if (!tm) {
			perror("realloc");
			return -1;
		}
		this->list[i] = tm;
		tm = NULL;
		this->list[i][(this->points)-1] = 0;
	}
	for (size_t i = 0; i < (this->points); ++i) {
		this->list[(this->points)-1][i] = 0;
	}
	return this->points; /* not index */
}

int
Graph::link(size_t a, size_t b, int size)
{
	if (a == b || a > this->points || b > this->points) return -1;
	this->list[a-1][b-1] = size;
	this->list[b-1][a-1] = size;
	return 0;
}

int
Graph::unlink(size_t a, size_t b)
{
	if (a == b || a > this->points || b > this->points) return -1;
	this->list[a-1][b-1] = 0;
	this->list[b-1][a-1] = 0;
	return 0;
}

int **
Graph::getList(void)
{
	return this->list;
}

size_t
Graph::getPoints(void)
{
	return this->points;
}

void
printarr(int **m, size_t s);

int
main(void)
{
	Graph g;
	int point0, point1;
	point0 = g.addpoint();
	point1 = g.addpoint();
	g.link(point0, point1, 100);
	(void)g.addpoint();

	point0 = g.addpoint();
	point1 = g.addpoint();
	g.link(point0, point1, 9999);

	g.link(1, 4, 123);
	g.link(3, 1, 39);
	g.link(4, 2, 92);

	printarr(g.getList(), g.getPoints());

	int **l = g.getList();
	for (size_t i = 0; i < g.getPoints(); ++i) {
		std::free(l[i]);
	}
	std::free(l);
	return 0; 
}

void
printarr(int **m, size_t s)
{
	std::printf(" %5s ", "");
	for (size_t f = 0; f < s; ++f)
		std::printf(" %5zu ", f+1);
	putchar('\n');
	for (size_t i = 0; i < s; ++i) {
		std::printf(" %5zu|", i+1);
		for (size_t j = 0; j < s; ++j)
			std::printf(" %5d ", m[i][j]);
		putchar('\n');
	}
	return;
}
