#include <stdio.h>
#include <stdlib.h>

int main()
{
	FILE *in = fopen("in", "r");
	char buffer[10];
	int count[1000] = {0};
	while (fgets(buffer, 10, in)) {
		int x = atoi(buffer);
		count[x]++;
	}

	int res = 1;
	for (int i = 0; i < 3; i++) {
		int largest = 0;
		for (int j = 0; j < 1000; j++) {
			if (count[j] > count[largest]) {
				largest = j;
			}
		}
		res *= largest;
		count[largest] = 0;
	}

	int res2 = 1;
	for (int i = 0; i < 3; i++) {
		int smallest = -1;
		for (int j = 0; j < 1000; j++) {
			if ((smallest == -1 || count[j] < count[smallest]) && count[j] > 0) {
				smallest = j;
			}
		}
		res2 *= smallest;
		count[smallest] = 0;
	}

	printf("pt1: %i\n", res);
	printf("pt2: %i\n", res2);
	return 0;
}
