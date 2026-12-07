#include <assert.h>
#include <stdio.h>
#include <string.h>

enum statement_type {
	IS_AT,
	IS_BETWEEN,
	IS_FROM,
};
struct pos {
	int x;
	int y;
};

struct statement {
	enum statement_type t;
	char a[10];
	struct pos pos;
	char b[10];
	char c[10];
};

struct pos find(const char *target, struct statement statements[800], const int count)
{
	struct statement s = {0};
	for (int i = 0; i < count; i++) {
		if (strncmp(target, statements[i].a, 10) == 0) {
			memcpy(&s, &statements[i], sizeof(s));
			break;
		}
	}
	if (s.t == IS_AT) {
		return s.pos;
	} else if (s.t == IS_BETWEEN) {
		struct pos b = find(s.b, statements, count);
		struct pos c = find(s.c, statements, count);
		return (struct pos){(b.x + c.x) / 2, (b.y + c.y) / 2};
	} else if (s.t == IS_FROM) {
		struct pos b = find(s.b, statements, count);
		return (struct pos){(b.x + s.pos.x), (b.y + s.pos.y)};
	}
	assert(0);
}

int main()
{
	// this is a template for simple line by line read, adjust as needed
	FILE *in = fopen("in", "r");
	char buffer[100];
	struct statement statements[800] = {0};
	int count = 0;
	while (fgets(buffer, 100, in)) {
		printf("%s", buffer);
		assert(strnlen(buffer, 100) < 100);

		/*
	    A is at 10606,13707
	    B is +17,-161 from A
	    SHOVEL is between F and C
		*/
		struct statement s = {0};
		if (sscanf(buffer, "%s is at %i,%i", s.a, &s.pos.x, &s.pos.y) == 3) {
			s.t = IS_AT;
			memcpy(&statements[count++], &s, sizeof(s));
		} else if (sscanf(buffer, "%s is %i,%i from %s", s.a, &s.pos.x, &s.pos.y, s.b) ==
			   4) {
			s.t = IS_FROM;
			memcpy(&statements[count++], &s, sizeof(s));
		} else if (sscanf(buffer, "%s is between %s and %s", s.a, s.b, s.c) == 3) {
			s.t = IS_BETWEEN;
			memcpy(&statements[count++], &s, sizeof(s));
		}
	}

	struct pos res = find("SHOVEL", statements, count);
	printf("pt1: %i,%i\n", res.x, res.y);
	return 0;
}
