#include <stdio.h>

int main()
{
	// this is a template for simple line by line read, adjust as needed
	FILE *in = fopen("in", "r");
	char buffer[1000];
	while (fgets(buffer, 1000, in)) {
		printf("%s", buffer);
	}
	return 0;
}
