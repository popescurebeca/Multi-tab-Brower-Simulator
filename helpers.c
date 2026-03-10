#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "data_structures.h"
#include "double_linkedlist.h"
#include "helpers.h"
#include "commands.h"

// Print all pages with their details
void print_pages(page_t *pages, int num) {
	printf("Number of pages: %d\n", num);
    for (int i = 0; i < num; i++) {
        printf("Id: %d\n", pages[i].id);
        printf("URL: %s\n", pages[i].url);
        printf("Description: %s\n", pages[i].description);
    }
}

void free_pages(page_t **pages, int num) {
	for (int i = 0; i < num; i++) {
		free((*pages)[i].description); // Free the description string
	}
	free(*pages); // Free the array of pages	
	*pages = NULL; // Set the pointer to NULL to avoid dangling pointer
}


void trim(char *str) {
	// Trim leading spaces
	while (isspace((unsigned char)*str)) str++;

	// Trim trailing spaces
	char *end = str + strlen(str) - 1;
	while (end > str && isspace((unsigned char)*end)) end--;

	// Null-terminate the string after trimming
	*(end + 1) = '\0';
}



void handle_files(FILE *in_file, FILE *out_file) {

	int number_of_pages;
	// // Allocate memory for a maximum number of pages
	page_t *pages = (page_t *)malloc(MAX_PAGES * sizeof(page_t));
    page_t *tmp = implicit_page();
	pages[0] = *tmp;
	free(tmp);
	if (!pages) {
        fprintf(stderr, "Memory allocation error.\n");
        fclose(out_file);
        fclose(in_file);
        return;
    }

	// Read the number of pages from the input file
	fscanf(in_file, "%d\n", &number_of_pages);

	// Read each page's details from the file
	for (int i = 0; i < number_of_pages; i++) {
		fscanf(in_file, "%d\n", &pages[i+1].id);
		fscanf(in_file, "%s\n", pages[i+1].url);
		pages[i+1].description = (char *)malloc(MAX_LEN_DESCRIPTION * sizeof(char));
		if (pages[i+1].description == NULL) {
			printf("Memory allocation failed for description.\n");
			fclose(in_file);
			fclose(out_file);
			return;
		}
		fgets(pages[i+1].description, MAX_LEN_DESCRIPTION, in_file);
		pages[i+1].description[strcspn(pages[i+1].description, "\n")] = '\0'; // Remove newline
	}

	// Browser initialization
	browser_t *browser = init_browser();
	if (browser == NULL) {
		printf("Memory allocation failed for browser.\n");
		fclose(in_file);
		fclose(out_file);
		return;
	}

	// Read the number of commands from the input file
	int number_of_commands = 0;
	fscanf(in_file, "%d\n", &number_of_commands);

	// Read each command from the file
	for (int i = 0; i < number_of_commands; i++) {
		char command[50];
		fgets(command, sizeof(command), in_file);
		command[strcspn(command, "\n")] = '\0'; // Remove newline
		trim(command); // Trim leading and trailing spaces

		handle_command(command, browser, pages, number_of_pages);
	}
	free_browser(&browser);
	free_pages(&pages, number_of_pages + 1);
	pages = NULL;

}