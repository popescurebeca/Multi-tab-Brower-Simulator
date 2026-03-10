#ifndef HELPERS_H
#define HELPERS_H
#include "data_structures.h"

#define MAX_PAGES 50
#define MAX_LEN_DESCRIPTION 100

void print_pages(page_t *pages, int num);
void free_pages(page_t **pages, int num);
void trim(char *str);

void handle_files(FILE *in_file, FILE *out_file);

#endif // HELPERS_H