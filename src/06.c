#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int graph[2050][2050] = {0};
int grid[2050][2050] = {0};
int child_count[2050] = {0};

struct pos {
	int x;
	int y;
};

int main()
{
	FILE *in = fopen("in", "r");
	int src;
	char buffer[200];

	graph[0][0] = 0;
	while (fscanf(in, "%i-%s", &src, buffer) != EOF) {
		char *dest_str = strtok(buffer, ",");
		do {
			int dest = atoi(dest_str);
			assert(src < 2050 && dest < 2050);
			graph[src][dest] = 1;
			graph[dest][src] = 1;
			child_count[src]++;
			child_count[dest]++;
		} while ((dest_str = strtok(NULL, ",")) != NULL);
	}

	int corner = -1;
	for (int i = 0; i < 2050; i++) {
		if (child_count[i] == 2) {
			corner = i;
			break;
		}
	}

	// build the top row
	grid[0][0] = corner;
	int width = 1;
	int height = 1;
	int tmp = grid[0][0];
	while (1) {
		for (int i = 0; i < 2050; i++) {
			if (graph[tmp][i] > 0 && child_count[i] != 4) {
				graph[tmp][i] = 0;
				graph[i][tmp] = 0;
				grid[0][width++] = i;
				tmp = i;
				break;
			}
		}
		if (child_count[grid[0][width - 1]] == 2) {
			break;
		}
	}

	// build the left column
	tmp = grid[0][0];
	while (1) {
		for (int i = 0; i < 2050; i++) {
			if (graph[tmp][i] > 0 && child_count[i] != 4) {
				graph[tmp][i] = 0;
				graph[i][tmp] = 0;
				grid[height++][0] = i;
				tmp = i;
				break;
			}
		}
		if (child_count[grid[height - 1][0]] == 2) {
			break;
		}
	}

	// build the rest of the grid
	for (int i = 1; i < height; i++) {
		for (int j = 1; j < width; j++) {
			int up = grid[i - 1][j];
			int left = grid[i][j - 1];
			for (int k = 0; k < 2050; k++) {
				if (graph[k][up] > 0 && graph[k][left] > 0) {
					graph[k][up] = 0;
					graph[up][k] = 0;

					graph[k][left] = 0;
					graph[left][k] = 0;

					grid[i][j] = k;
				}
			}
		}
	}

	int res = grid[height / 2][width / 2];

	printf("pt1: %i\n", res);

	/*
	 * PART 2
	 *
	 * The light with ID 1 goes at coordinates 47,30.
	 * The light with ID 2 goes at coordinates 29,59.
	 * The light with ID 3 goes at coordinates 56,35.
	 *
	 * Since part 2 is not part of the official input, I will just do some manual math here,
	 * because its easiest.
	 *
	 * In my case, the following was true for all given points. If this werent true we would
	 * have to do some other translation aswell.
	 *
	 * base_x == grid_x + actual_x
	 * base_y == grid_y + actual_y
	 *
	 * Therefore I can calculate the 2026 position by calculating base_x and base_y and
	 * substituting grid coordinates of 2026.
	 */

	struct pos pt2_pos[5] = {
		[1] = (struct pos){47, 30},
		[2] = (struct pos){29, 59},
		[3] = (struct pos){56, 35},
	};

	int base_x = INT_MAX;
	int base_y = INT_MAX;

	struct pos pos_2026 = {0};

	for (int i = 1; i <= 3; i++) {
		for (int j = 0; j < height; j++) {
			for (int k = 0; k < width; k++) {
				if (grid[j][k] == i) {
					if (base_x == INT_MAX && base_y == INT_MAX) {
						base_x = pt2_pos[i].x + j;
						base_y = pt2_pos[i].y + k;
					} else {
						assert(base_x == pt2_pos[i].x + j);
						assert(base_y == pt2_pos[i].y + k);
					}
				}
				if (grid[j][k] == 2026) {
					pos_2026 = (struct pos){j, k};
				}
			}
		}
	}

	printf("pt2: %i,%i\n", base_x - pos_2026.x, base_y - pos_2026.y);

	return 0;
}
