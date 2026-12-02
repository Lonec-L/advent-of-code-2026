#include <stdio.h>

int how_far(char c, int pos, int count[6])
{
	int res = 0;
	switch (c) {
	case 'r':
		res = (0 - (pos % 6) + 6) % 6;
		count[0]++;
		break;
	case 'o':
		res += (1 - (pos % 6) + 6) % 6;
		count[1]++;
		break;
	case 'y':
		res += (2 - (pos % 6) + 6) % 6;
		count[2]++;
		break;
	case 'g':
		res += (3 - (pos % 6) + 6) % 6;
		count[3]++;
		break;
	case 'b':
		res += (4 - (pos % 6) + 6) % 6;
		count[4]++;
		break;
	case 'v':
		res += (5 - (pos % 6) + 6) % 6;
		count[5]++;
		break;
	default:
		perror("invalid value!");
		return -1;
	}
	return res == 0 ? 6 : res;
}

int main()
{
	FILE *in = fopen("in", "r");
	char program[1200];
	if (fgets(program, 1200, in) == NULL) {
		perror("IO error!");
		return -1;
	}
	// repeating pattern: roygbv
	int res = 0;
	int count[6] = {0};
	for (int i = 0; i < 1200; i++) {
		if (program[i] == '\n') {
			break;
		}
		res += how_far(program[i], res, count);
	}

	printf("pt1: %i\n", res);

	int res2 = count[0] * 6;

	int last_move = 6;
	for (int i = 5; i > 0; i--) {
		if (count[i] > 0) {
			res2 += count[i] * 6 - (last_move - i);
			last_move = i;
		}
	}

	printf("pt2: %i\n", res2);
}
