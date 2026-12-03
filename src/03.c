#include <stdio.h>
#include <string.h>

struct pos {
	int x;
	int y;
};

int main()
{
	FILE *in = fopen("in", "r");
	char buffer[150] = {0};
	char map[150][150] = {0};
	int count = 0;
	int x = 0;
	struct pos positions[1500] = {0};
	while (fgets(buffer, 150, in)) {
		for (int i = 0; i < strlen(buffer); i++) {
			if (buffer[i] == '#') {
				map[x][i] = 1;
				positions[count++] = (struct pos){x, i};
			}
		}
		x++;
	}

	int res = 0;
	for (int i = 0; i < count; i++) {
		struct pos tmp = positions[i];
		for (int j = 1; j < 150; j++) {
			if (tmp.x + j >= 150 || tmp.y + j >= 150) {
				break;
			}
			if (map[tmp.x][tmp.y] == 1 && map[tmp.x][tmp.y + j] == 1 &&
			    map[tmp.x + j][tmp.y] == 1 && map[tmp.x + j][tmp.y + j] == 1) {
				res++;
			}
		}
	}

	int res2 = 0;
	for (int i = 0; i < count; i++) {
		struct pos tmp = positions[i];
		for (int j = 1; j < 150; j++) {
			for (int k = 0; k < 150; k++) {
				if (tmp.x + k >= 150 || tmp.y - k < 0 || tmp.x + j + k >= 150 ||
				    tmp.y + j - k < 0 || tmp.x + j >= 150 || tmp.y + j >= 150) {
					break;
				}
				if (map[tmp.x][tmp.y] == 1 && map[tmp.x + k][tmp.y + j] == 1 &&
				    map[tmp.x + j][tmp.y - k] == 1 &&
				    map[tmp.x + j + k][tmp.y + j - k] == 1) {
					res2++;
				}
			}
		}
	}

	printf("pt1: %i\n", res);
	printf("pt2: %i\n", res2);
}
