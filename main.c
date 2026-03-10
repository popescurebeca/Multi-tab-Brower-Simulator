#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_structures.h"
#include "helpers.h"


int main() {
    char input[10] = "tema1.in";
	char output[10] = "tema1.out";

	FILE *in_file = fopen(input, "r");
	if (!in_file) {
		perror("Error opening file");
		return 1;
	}

	FILE *out_file = fopen(output, "w");
	if (!out_file) {
		perror("Error opening output file");
		fclose(in_file);
		fclose(out_file);
		return 2;
	}

	// Process the input file and write to the output file
    handle_files(in_file, out_file);

    fclose(out_file);
    fclose(in_file);
    return 0;
}
