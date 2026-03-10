#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H
#include "stack_helpers.h"
#include "double_linkedlist.h"

/*************************PAGE*************************/

typedef struct page_t {
	int id;
	char url[50];
	char *description;
} page_t;

/**************************TAB************************/

typedef struct tab_t {
	int id;
	page_t *current_page;
	stack_t *backward_stack;
	stack_t *forward_stack;
} tab_t;

/**********************BROWSER********************/

typedef struct browser
{
	tab_t *current_tab;
	double_linked_list_t *tabs_list; // List of tabs with santinel node = tabs_list->head
} browser_t;

browser_t *init_browser();
tab_t *init_tab(browser_t *browser);
page_t *implicit_page();

void add_tab_to_browser(browser_t *browser, tab_t *new_tab);
dll_node_t *find_node_by_tab(double_linked_list_t *list, tab_t *tab);
dll_node_t *find_node_by_tab_id(double_linked_list_t *list, int id);
page_t* find_page_by_id(page_t *pages, int num_pages, int target_id);
page_t *copy_page(const page_t *src);


void free_page(page_t *page);
void free_tab(tab_t *tab);
void free_browser(browser_t **browser);

void print_stack_reverse_helper(node_t *node, void (*print_func)(void *));
void print_stack_reverse(stack_t *stack, void (*print_func)(void *));
void print_stack(stack_t *stack, void (*print_func)(void *));
void print_page(void *data);
void print_page_direct(page_t *page);

#endif
