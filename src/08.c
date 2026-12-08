#include <assert.h>
#include <stdio.h>
#include <string.h>

// initial pt1 solution
void extend_seed(char seed[3000], int desired_size)
{
	assert(desired_size < 3000);
	int n = 0;
	while (strnlen(seed, 3000) < desired_size) {
		n++;
		int len = strnlen(seed, 3000);
		for (int i = 2 * n - 2; i >= n - 1; i--) {
			seed[len++] = seed[i];
		}
	}
}

char find(long long x, const long long seed_len, const char seed[3000])
{
	if (x < seed_len) {
		return seed[x];
	}
	// find N bracket
	long long n = 0;
	long long tmp;

	while (1) {
		n++;
		tmp = seed_len + (n * (n + 1)) / 2;
		if (tmp - 1 >= x) {
			break;
		}
	}

	long long x_next = (2 * n - 2) - x % (((n - 1) * n) / 2 + seed_len);

	return find(x_next, seed_len, seed);
}

int main()
{
	// this is a template for simple line by line read, adjust as needed
	FILE *in = fopen("in", "r");
	char seed[3000] = {0};
	long long start = -1;
	int len = -1;
	assert(fscanf(in, "Seed: %s\n", seed) == 1);
	assert(fscanf(in, "Password start: %lli\n", &start) == 1);
	assert(fscanf(in, "Password length: %i\n", &len) == 1);
	const int seed_len = strnlen(seed, 3000);

	// initial pt1 solution
	// extend_seed(seed, start + len);
	// printf("pt1: %.*s\n", len, &seed[start - 1]);

	printf("pt1: ");
	for (long long x = start - 1; x < start + len - 1; x++) {
		printf("%c", find(x, seed_len, seed));
	}
	printf("\n");

	start += 100000000000000;
	printf("pt2: ");
	for (long long x = start - 1; x < start + len - 1; x++) {
		printf("%c", find(x, seed_len, seed));
	}
	printf("\n");
	return 0;
}
