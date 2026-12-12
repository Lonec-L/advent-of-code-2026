#include <assert.h>
#include <stdio.h>
#include <string.h>

/*
    # is an obstruction; no traces can pass through this tile.
    . is a damaged trace. A trace clearly was supposed to be here, but you can't tell what shape it
    needs to be. | is a vertical trace. It connects to the tiles above and below it.
    - is a horizontal trace. It connects to its left and right.
    The last four types of tiles are all corner-shaped traces:

    F connects to the tile below it and the tile to the right.
    7 connects to the tile below it and the tile to the left.
    L connects to the tile above it and the tile to the right.
    J connects to the tile above it and the tile to the left.
 */
enum connection_status {
	FORBIDDEN = 0,
	MUST_HAVE,
	CAN_HAVE,
};

/*
| takes 2 microseconds to print.
- takes 3 microseconds to print.
F takes 5 microseconds to print.
7 takes 7 microseconds to print.
L takes 11 microseconds to print.
J takes 13 microseconds to print.
*/
int cost[] = {
	['|'] = 2, ['-'] = 3, ['F'] = 5, ['7'] = 7, ['L'] = 11, ['J'] = 13,
};

void solve_pt1(const int h, const int w, char map[150][150])
{
	int improvement = 0;
	do {
		improvement = 0;
		for (int i = 0; i < h; i++) {
			for (int j = 0; j < w; j++) {
				if (map[i][j] != '.') {
					continue;
				}
				// in order: up, right, down, left
				enum connection_status connection[4] = {0};
				int allowed_connections = 0;
				if (i > 0) {
					char c = map[i - 1][j];
					if (c == '7' || c == '|' || c == 'F') {
						connection[0] = MUST_HAVE;
					} else if (c == '.') {
						connection[0] = CAN_HAVE;
					} else {
						connection[0] = FORBIDDEN;
					}
				}
				if (j < w - 1) {
					char c = map[i][j + 1];
					if (c == '7' || c == '-' || c == 'J') {
						connection[1] = MUST_HAVE;
					} else if (c == '.') {
						connection[1] = CAN_HAVE;
					} else {
						connection[1] = FORBIDDEN;
					}
				}
				if (i < h - 1) {
					char c = map[i + 1][j];
					if (c == '|' || c == 'L' || c == 'J') {
						connection[2] = MUST_HAVE;
					} else if (c == '.') {
						connection[2] = CAN_HAVE;
					} else {
						connection[2] = FORBIDDEN;
					}
				}
				if (j > 0) {
					char c = map[i][j - 1];
					if (c == '-' || c == 'L' || c == 'F') {
						connection[3] = MUST_HAVE;
					} else if (c == '.') {
						connection[3] = CAN_HAVE;
					} else {
						connection[3] = FORBIDDEN;
					}
				}

				int must_have = 0;

				for (int i = 0; i < 4; i++) {
					if (connection[i] != FORBIDDEN) {
						allowed_connections++;
					}
				}
				for (int i = 0; i < 4; i++) {
					if (allowed_connections == 2 && connection[i] == CAN_HAVE) {
						connection[i] = MUST_HAVE;
					}
					must_have += connection[i] == MUST_HAVE ? 1 : 0;
				}
				if (must_have == 2) {
					if (connection[0] == MUST_HAVE &&
					    connection[1] == MUST_HAVE) {
						map[i][j] = 'L';
						improvement++;
					} else if (connection[1] == MUST_HAVE &&
						   connection[2] == MUST_HAVE) {
						map[i][j] = 'F';
						improvement++;
					} else if (connection[2] == MUST_HAVE &&
						   connection[3] == MUST_HAVE) {
						map[i][j] = '7';
						improvement++;
					} else if (connection[3] == MUST_HAVE &&
						   connection[0] == MUST_HAVE) {
						map[i][j] = 'J';
						improvement++;
					} else if (connection[0] == MUST_HAVE &&
						   connection[2] == MUST_HAVE) {
						map[i][j] = '|';
						improvement++;
					} else if (connection[1] == MUST_HAVE &&
						   connection[3] == MUST_HAVE) {
						map[i][j] = '-';
						improvement++;
					}
				}
			}
		}
	} while (improvement > 0);
}

int main()
{
	// this is a template for simple line by line read, adjust as needed
	FILE *in = fopen("in", "r");
	int h = 0;
	int w = 0;
	char map[150][150];
	while (fgets(map[h], 150, in)) {
		map[h][strnlen(map[h], 150) - 1] = 0;
		if (w == 0) {
			w = strnlen(map[h], 150);
		}
		assert(w == strnlen(map[h], 150));
		printf("%s\n", map[h]);
		h++;
	}

	solve_pt1(h, w, map);

	printf("\n");

	for (int i = 0; i < h; i++) {
		printf("%s\n", map[i]);
	}

	long long res1 = 0;
	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			res1 += cost[map[i][j]] * (1 + i + j * 1000);
		}
	}
	printf("pt1: %lli\n", res1);

	// pt2 - need some kind of full search algorithm. We can probably solve each region of empty
	// cells on its own and then try each permutation. Each entrance to the region can only be
	// connected by hugging the wall left or right of it until the next exit. We try all
	// combinations of that for all regions and we surely find a solution that is a Hamiltoninan
	// path though the map

	return 0;
}
