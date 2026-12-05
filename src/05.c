#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum operator {
	NONE = 0,
	APPEND,
	MULTIPLY,
	DIVIDE,
	REPLACE,
	TO_OCTAL,
	DELETE,
};

struct command {
	enum operator op;
	unsigned int a;
	unsigned int b;
};

void solve(struct command commands[10], int visited[10000], int x, int depth, int max_depth)
{
	assert(x <= 10000 && "The x must not have have more than 4 digits!");
	if (visited[x] > 0) {
		return;
	}
	visited[x]++;

	if (depth >= max_depth && max_depth != 0) {
		return;
	}

	struct command c = commands[0];
	int i = 1;
	char buffer[100] = {0};

	while (c.op != NONE) {
		int tmp_x = x;
		switch (c.op) {
		case APPEND:
			tmp_x *= 10;
			tmp_x += c.a;
			break;
		case MULTIPLY:
			tmp_x *= c.a;
			break;
		case DIVIDE:
			tmp_x /= c.a;
			break;
		case REPLACE:
			snprintf(buffer, 100, "%i", tmp_x);
			for (int i = 0; i < strnlen(buffer, 5); i++) {
				if (buffer[i] == c.a + '0') {
					buffer[i] = c.b + '0';
				}
			}
			tmp_x = atoi(buffer);
			break;
		case TO_OCTAL:
			snprintf(buffer, 100, "%o", tmp_x);
			tmp_x = atoi(buffer);
			break;
		case DELETE:
			tmp_x /= 10;
			break;
		case NONE:
			exit(-1);
		}
		c = commands[i++];
		if (tmp_x >= 10000 || tmp_x == x) {
			continue;
		}

		solve(commands, visited, tmp_x, depth + 1, max_depth);
	}
}

int main()
{
	// this is a template for simple line by line read, adjust as needed
	FILE *in = fopen("in", "r");
	char buffer[60];
	if (fgets(buffer, 60, in) == NULL) {
		perror("IO error!");
		return -1;
	}

	struct command commands[10] = {0};
	int cmd_count = 0;

	buffer[strcspn(buffer, "\n")] = 0;
	char *cmd_str = strtok(buffer, " ");
	do {
		int n = strnlen(cmd_str, 10);
		if (cmd_str[0] == '[' && cmd_str[n - 1] == ']') {
			for (int i = 1; i < n - 1; i++) {
				cmd_str[i - 1] = cmd_str[i];
			}
			cmd_str[n - 2] = 0;
			n = strnlen(cmd_str, 10);
		} else {
			perror("Invalid format!");
			return -1;
		}

		if (strncmp(&cmd_str[1], "->", 2) == 0 && isdigit(cmd_str[0]) &&
		    isdigit(cmd_str[3])) {
			commands[cmd_count++] =
				(struct command){REPLACE, cmd_str[0] - '0', cmd_str[3] - '0'};
		} else if (strncmp(cmd_str, "bksp", 4) == 0) {
			commands[cmd_count++] = (struct command){DELETE, 0};
		} else if (strncmp(cmd_str, "oct", 3) == 0) {
			commands[cmd_count++] = (struct command){TO_OCTAL, 0};
		} else if (cmd_str[0] == '*' && isdigit(cmd_str[1])) {
			commands[cmd_count++] = (struct command){MULTIPLY, cmd_str[1] - '0'};
		} else if (cmd_str[0] == '/' && isdigit(cmd_str[1])) {
			commands[cmd_count++] = (struct command){DIVIDE, cmd_str[1] - '0'};
		} else if (isdigit(cmd_str[0]) && n == 1) {
			commands[cmd_count++] = (struct command){APPEND, atoi(cmd_str)};
		} else {
			perror("Parsing error!\n");
			return -1;
		}
	} while ((cmd_str = strtok(NULL, " ")) != NULL);

	int visited[10000] = {0};

	solve(commands, visited, 0, 0, 3);

	int res1 = 0;
	for (int i = 0; i < 2000; i++) {
		if (visited[i] > 0) {
			res1 += i;
		}
	}

	printf("pt1: %i\n", res1);

	memset(visited, 0, sizeof(visited));

	solve(commands, visited, 0, 0, 0);

	int res2 = 0;
	for (int i = 0; i < 10000; i++) {
		if (visited[i] > 0) {
			res2 += i;
		}
	}

	printf("pt2: %i\n", res2);

	return 0;
}
