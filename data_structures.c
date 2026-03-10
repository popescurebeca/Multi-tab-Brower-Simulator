#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_structures.h"
#include "stack_helpers.h"
#include "double_linkedlist.h"

/*
 * Initializes the browser.
 * Allocates memory for the browser structure and initializes its circular doubly linked list of tabs.
 * Also creates and sets up the main tab (with id 0) as the current tab.
 */
browser_t *init_browser() {
	browser_t *browser = (browser_t *)malloc(sizeof(browser_t));
	if (!browser) {
		perror("Memory allocation for browser failed.\n");
		return NULL;
	}
	browser->tabs_list = create_dll(sizeof(tab_t *));
	tab_t *main_tab = init_tab(browser);
	if (!main_tab) {
		perror("Main tab initialization failed.\n");
        free(browser);
        return NULL;
    }

	main_tab->id = 0;
    browser->current_tab = main_tab;

	add_last_node_dll(browser->tabs_list, &main_tab);
	return browser;
	
}

/*
 * Initializes a new tab.
 * Allocates memory for the tab structure,
 * initializes the backward and forward navigation stacks,
 * and sets the current page to the default implicit page.
 */
tab_t *init_tab(browser_t *browser) {

	tab_t *tab = (tab_t *)malloc(sizeof(tab_t));
	if (!tab) {
		perror("Memory allocation for tab failed.\n");
		return NULL;
	}
	if (browser->tabs_list->size == 0)
		tab->id = 0; // Set the ID of the tab to 0
	// Initialize the stacks for backward and forward navigation
	tab->forward_stack = create_stack(sizeof(page_t *));
	tab->backward_stack = create_stack(sizeof(page_t *));

	// Set the current page to the implicit page
	tab->current_page = implicit_page();

	return tab;
}

/*
 * Creates and returns a new implicit (default) page.
 * The implicit page has id 0, a default URL ("https://acs.pub.ro/"),
 * and a description "Computer Science".
 */
page_t *implicit_page() {
	page_t *page = (page_t *)malloc(sizeof(page_t));
	if (!page) {
		perror("Memory allocation for implicit page failed.\n");
		return NULL;
	}
	// Initialize the page with default values
	page->id = 0;
	strcpy(page->url, "https://acs.pub.ro/");
	page->description = strdup("Computer Science");

	return page;
	
}

/*
 * Adds a new tab to the browser.
 * The new tab is added to the end of the circular doubly linked list,
 * and is set as the current tab.
 */
void add_tab_to_browser(browser_t *browser, tab_t *new_tab) {

	add_last_node_dll(browser->tabs_list, &new_tab);
	browser->current_tab = new_tab;
}

/*
 * Searches for a tab in the list by comparing the pointer addresses.
 * Returns the node if the pointer matches, or NULL if not found.
 */
dll_node_t *find_node_by_tab(double_linked_list_t *list, tab_t *tab) {
    if (!list || list->size == 0)
        return NULL;
    
    dll_node_t *current = list->head;
    for (int i = 0; i < list->size; i++) {
         tab_t *currentTab = *(tab_t **)(current->data);
         if (currentTab == tab)
              return current;
         current = current->next;
    }
    return NULL;
}

/*
 * Searches for a tab in the list by comparing the tab's unique id.
 * Returns the node whose tab->id equals the target id, or NULL if not found.
 */
dll_node_t *find_node_by_tab_id(double_linked_list_t *list, int id) {
    if (!list || list->size == 0)
        return NULL;
    
    dll_node_t *current = list->head;
    for (int i = 0; i < list->size; i++) {
         tab_t *currentTab = *(tab_t **)(current->data);
         if (currentTab->id == id)
              return current;
         current = current->next;
    }
    return NULL;
}

/*
 * Searches for a page in an array of pages by its id.
 * The pages array is assumed to have (num_pages + 1) elements (index 0 is the implicit page).
 * Returns a pointer to the page structure matching the target id, or NULL if not found.
 */
page_t* find_page_by_id(page_t *pages, int num_pages, int target_id) {
    for (int i = 0; i <= num_pages; i++) {
        if (pages[i].id == target_id) {
            return &pages[i];
        }
    }
    return NULL;
}


void free_page(page_t *page) {
    if (!page) return;
    free(page->description);
    free(page);    
}

void free_tab(tab_t *tab) {
    if (!tab)
        return;
    
    // Free current page (tab owns it)
    free_page(tab->current_page);
    
    // Free stacks and their contents
    if (tab->backward_stack) {
        free_stack_pages(tab->backward_stack);
    }
    
    if (tab->forward_stack) {
        free_stack_pages(tab->forward_stack);
    }
    
    free(tab);
}



void free_browser(browser_t **browser) {
    if (!browser || !(*browser))
        return;
    
    double_linked_list_t *list = (*browser)->tabs_list;
    if (list) {
        dll_node_t *current = list->head;
        if (current) {
            // Traverse all nodes in the circular list
            for (int i = 0; i < list->size; i++) {
                tab_t *tab = *(tab_t **)(current->data);
                free_tab(tab);
                current = current->next;
            }
        }
        dll_free(&(*browser)->tabs_list);
    }
    
    free(*browser);
    *browser = NULL;
}



/*
 * Recursive helper function to print the stack in reverse order (from tail to head).
 * It traverses from the given node to the end of the list, then prints the data on the way back.
 */
void print_stack_reverse_helper(node_t *node, void (*print_func)(void *)) {
    if (node == NULL)
        return;
    print_stack_reverse_helper(node->next, print_func);
    print_func(node->data);
}

/*
 * Example function to print a page.
 * Assumes that the stack stores pointers to page_t.
 * Prints the URL of the page.
 */
void print_page(void *data) {
    if (!data) {
        printf("Data is NULL\n");
        return;
    }
    page_t *page = *(page_t **)data;
    if (!page) {
        printf("Page is NULL\n");
        return;
    }
    printf("%s\n", page->url);
}

void print_page_direct(page_t *page)
{
    if (!page) {
        printf("Page is NULL\n");
        return;
    }
	printf("%s\n", page->url);
}

/*
 * Prints the stack in reverse order by calling the recursive helper.
 * The 'print_func' argument is a pointer to a function that prints the data stored in each node.
 */
void print_stack_reverse(stack_t *stack, void (*print_func)(void *)) {
    if (!stack || !stack->list)
        return;
    print_stack_reverse_helper(stack->list->head, print_func);
}

/*
 * Prints the stack in normal order.
 * Iterates through the linked list and calls print_func for each node's data.
 */
void print_stack(stack_t *stack, void (*print_func)(void *)) {
	if (!stack || !stack->list)
		return;
	node_t *current = stack->list->head;
	while (current) {
		print_func(current->data);
		current = current->next;
	}
}

page_t *copy_page(const page_t *src) {
    if (!src) return NULL;
    page_t *dest = malloc(sizeof(page_t));
    if (!dest) return NULL;
    dest->id = src->id;
    strcpy(dest->url, src->url);
    dest->description = strdup(src->description);
    return dest;
}
