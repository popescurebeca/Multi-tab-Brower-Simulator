#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_structures.h"
#include "helpers.h"
#include "commands.h"

/*
 * Converts a command string to its corresponding enum value.
 * Returns -1 if the command is not recognized.
 */
command_t convert_command_to_enum(char *command) {
	if (strcmp(command, "NEW_TAB") == 0)
		return NEW_TAB;
	else if (strcmp(command, "CLOSE") == 0)
		return CLOSE;
	else if (strcmp(command, "OPEN") == 0)
		return OPEN;
	else if (strcmp(command, "NEXT") == 0)
		return NEXT;
	else if (strcmp(command, "PREV") == 0)
		return PREV;
	else if (strcmp(command, "PAGE") == 0)
		return PAGE;
	else if (strcmp(command, "BACKWARD") == 0)
		return BACKWARD;
	else if (strcmp(command, "FORWARD") == 0)
		return FORWARD;
	else if (strcmp(command, "PRINT") == 0)
		return PRINT;
	else if (strcmp(command, "PRINT_HISTORY") == 0)
		return PRINT_HISTORY;
	else
		return -1; // Invalid command
}

/*
 * Parses a command string, extracts an optional numeric parameter,
 * converts the command to an enum, and then dispatches to the corresponding handler.
 */
void handle_command(char *command, browser_t *browser, page_t *pages, int num_pages) {
	// Get the first token which is the command name
	char *token = strtok(command, " ");
	if (!token) {
		printf("Invalid command format.\n");
		return;
	}
	// Get the optional id parameter if exists
	char *id_str = strtok(NULL, " ");
	int id = 0;
	if (id_str)
		id = atoi(id_str);
	command_t cmd = convert_command_to_enum(command);
	switch (cmd)
	{
	case NEW_TAB:
		new_tab_cmd(browser);
		break;
	case CLOSE:
		close_tab_cmd(browser);
		break;
	case OPEN:
		open_id_cmd(browser, id);
		break;
	case NEXT:
		next_cmd(browser);
		break;
	case PREV:
		prev_cmd(browser);
		break;
	case PAGE:
		page_id_cmd(browser, pages, num_pages, id);
		break;
	case BACKWARD:
		backward_cmd(browser);
		break;
	case FORWARD:
		forward_cmd(browser);
		break;
	case PRINT:
		print_cmd(browser);
		break;
	case PRINT_HISTORY:
		print_history_id(browser, id);
	break;
	default:
		printf("Invalid command: %d\n", cmd);
		break;
	}
	
}

/*
 * Creates a new tab, sets its unique id (using a static counter) and adds it to the browser.
 * The newly created tab becomes the current tab.
 */
void new_tab_cmd(browser_t *browser) {
	static int next_tab_id = 1; // Static variable holding the next available id
	tab_t *new_tab = init_tab(browser);
	if (!new_tab) {
		perror("Initialization of main tab failed.\n");
		return;
	}
	// Assign the current next_tab_id to the new tab
	new_tab->id = next_tab_id;
	next_tab_id++; 
	add_tab_to_browser(browser, new_tab);
}

/*
 * Closes the current tab.
 * Cannot close the default (id==0) tab or when there is only one tab.
 * Removes the tab (using a search by the unique id) from the circular doubly linked list,
 * frees its resources, and sets the current tab to an adjacent one.
 */

void close_tab_cmd(browser_t *browser) {
    if (!browser || !browser->tabs_list || browser->tabs_list->size <= 1) {
        printf("403 Forbidden\n");
        return;
    }

	if (browser->current_tab->id == 0) {
		printf("403 Forbidden\n");
        return;
	}

    // Find the node corresponding to the current tab using the unique id
	dll_node_t *node = find_node_by_tab_id(browser->tabs_list, browser->current_tab->id);
    if (!node) {
        return;
    }
    int index = 0;
    dll_node_t *current = browser->tabs_list->head;
    while (current != node) {
        current = current->next;
        index++;
    }
    // Remove the node from the list while maintaining circularity
    dll_node_t *removed_node = remove_last_node_dll(browser->tabs_list, index);
    if (!removed_node)
        return;

    // Retrieve the tab pointer stored in the removed node
    tab_t *tab_to_close = *(tab_t **)(removed_node->data);
    free_tab(tab_to_close);
    free(removed_node->data);
    free(removed_node);

    // Reassign the current tab: if the closed tab was not the first, choose the previous tab
    if (browser->tabs_list->size > 0) {
		int new_index = (index == 0) ? (browser->tabs_list->size - 1) : (index - 1);
		dll_node_t *new_node = get_nth_node_dll(browser->tabs_list, new_index);
		browser->current_tab = *(tab_t **)(new_node->data);
	} else {
		printf("403 Forbidden\n");
		browser->current_tab = NULL;
	}
}

/*
 * Opens the tab with the given id.
 * Instead of using the tab's position in the list, it uses the tab's unique id.
 * If no such tab exists, outputs "403 Forbidden".
 */
void open_id_cmd(browser_t *browser, int id) {
    if (!browser || !browser->tabs_list) {
        return;
    }

    // Search for the node with tab->id equal to the provided id
    dll_node_t *node = find_node_by_tab_id(browser->tabs_list, id);
    if (!node) {
        printf("403 Forbidden\n");
        return;
    }
    
    tab_t *tab = *(tab_t **)node->data;
    browser->current_tab = tab;
}

/*
 * Switches to the next tab in the circular doubly linked list.
 * Note: If the current tab is not found (unexpected), prints an error message.
 */
void next_cmd(browser_t *browser) {
	if (!browser || !browser->tabs_list)
		return;

	dll_node_t *node = find_node_by_tab(browser->tabs_list, browser->current_tab);
	if (!node) {
		printf("404 Not Found\n");
		return;
	}

	// Go to the next node in the circular list
	dll_node_t *next_node = node->next;
	browser->current_tab = *(tab_t**)next_node->data;
}

/*
 * Switches to the previous tab in the circular doubly linked list.
 */
void prev_cmd(browser_t *browser) {
	if (!browser || !browser->tabs_list)
		return;

	dll_node_t *node = find_node_by_tab(browser->tabs_list, browser->current_tab);
	if (!node) {
		printf("404 Not Found\n");
		return;
	}

	// Move to the previous node in the circular list
	dll_node_t *prev_node = node->prev;
	browser->current_tab = *(tab_t**)prev_node->data;
}

/*
 * Opens a new page in the current tab.
 * It finds the page with the given id (from the pages array).
 * The current page is pushed to the BACKWARD stack and the FORWARD stack is cleared.
 * Then, the current page is replaced by a copy of the found page.
 */
void page_id_cmd(browser_t *browser, page_t *pages, int num_pages, int requested_id) {
    if (!browser || !browser->current_tab) {
        printf("Browser or current tab not initialized.\n");
        return;
    }

    /// Search for the page with the given id in the pages array
    page_t *found_page = find_page_by_id(pages, num_pages, requested_id);
    if (!found_page) {
        // dacă nu există pagina cu ID-ul cerut
        printf("403 Forbidden\n");
        return;
    }

    // If there is an existing current page, push its copy to the BACKWARD stack
    if (browser->current_tab->current_page) {
        page_t **page_ptr = malloc(sizeof(page_t *));
        if (!page_ptr) {
            perror("malloc for page_ptr failed");
            return;
        }
        *page_ptr = copy_page(browser->current_tab->current_page);
        push(browser->current_tab->backward_stack, page_ptr);
        free(page_ptr);
    }

    // Create a copy of the found page
    page_t *new_page = copy_page(found_page);
    if (!new_page) {
        perror("copy_page failed");
        return;
    }

    free_page(browser->current_tab->current_page);
    browser->current_tab->current_page = new_page;
	// Clear the FORWARD stack
	clear_stack(browser->current_tab->forward_stack);

}

/*
 * Executes the BACKWARD command:
 * Pops the top page from the BACKWARD stack, pushes a copy of the current page to the FORWARD stack,
 * and sets the popped page as the new current page.
 * If the BACKWARD stack is empty, prints "403 Forbidden".
 */
void backward_cmd(browser_t *browser) {
    if (!browser || !browser->tabs_list)
        return;

    if (get_size(browser->current_tab->backward_stack->list) == 0) {
        printf("403 Forbidden\n");
        return;
    }

    // Pop page from backward stack
    void *popped_data = pop(browser->current_tab->backward_stack);
    if (!popped_data) {
        printf("Stack returned NULL.\n");
        return;
    }

    page_t *popped_page = *(page_t **)popped_data;
    free(popped_data); // Free the container

    // Push current page to forward stack if it exists
    if (browser->current_tab->current_page) {
        page_t **forward_ptr = malloc(sizeof(page_t*));
        if (forward_ptr) {
            *forward_ptr = copy_page(browser->current_tab->current_page);
            if (*forward_ptr) {
                push(browser->current_tab->forward_stack, forward_ptr);
            }
            free(forward_ptr); // Stack made its own copy
        }
    }

    // Free old current page and set new one
    free_page(browser->current_tab->current_page);
    browser->current_tab->current_page = popped_page;
}

/*
 * Executes the FORWARD command:
 * Pops the top page from the FORWARD stack, pushes a copy of the current page to the BACKWARD stack,
 * and sets the popped page as the new current page.
 * If the FORWARD stack is empty, prints "403 Forbidden".
 */
void forward_cmd(browser_t *browser) {
    if (!browser || !browser->tabs_list)
        return;
        
    if (get_size(browser->current_tab->forward_stack->list) == 0) {
        printf("403 Forbidden\n");
        return;
    }
    
    // Extract the container from the FORWARD stack
    void *popped_data = pop(browser->current_tab->forward_stack);
    if (!popped_data) {
        printf("Stack returned NULL.\n");
        return;
    }
    // Get the page pointer from the container
    page_t *popped_page = *(page_t **)popped_data;
    free(popped_data);

    // Push a copy of the current page to the BACKWARD stack
    if (browser->current_tab->current_page) {
        page_t **backward_ptr = malloc(sizeof(page_t *));
        if (backward_ptr) {
            *backward_ptr = copy_page(browser->current_tab->current_page);
            if (*backward_ptr) {
                push(browser->current_tab->backward_stack, backward_ptr);
            }
            free(backward_ptr);
        }
    }

    // Free the current page and set the new current page
    free_page(browser->current_tab->current_page);
    browser->current_tab->current_page = popped_page;
}

/*
 * Prints the history of a tab identified by its unique id.
 * The order is: pages in the FORWARD stack (reverse order), then the current page, and then pages in the BACKWARD stack.
 * If the tab is not found, prints "403 Forbidden".
 */
void print_history_id(browser_t *browser, int id) {
    if (!browser || !browser->tabs_list) {
        return;
    }
    // Find the tab node based on its unique id
    dll_node_t *node = find_node_by_tab_id(browser->tabs_list, id);
    if (!node) {
        printf("403 Forbidden\n");
        return;
    }
    
    tab_t *tab = *(tab_t **)node->data;
    if (!tab) {
        return;
    }
    // Print FORWARD stack in reverse order.
    print_stack_reverse(tab->forward_stack, print_page);
	// Print the current page.
    print_page_direct(tab->current_page);
	// Print BACKWARD stack in normal order
    print_stack(tab->backward_stack, print_page);
}

/*
 * Prints the current state of the tab list.
 * First, it prints all tab ids in circular order (starting from current tab).
 * Then it prints the description of the current page.
 */
void print_cmd(browser_t *browser) {
	if (!browser || !browser->tabs_list)
		return;
    
    // Find the node corresponding to current_tab
    dll_node_t *node = find_node_by_tab(browser->tabs_list, browser->current_tab);
    if (!node) {
        printf("Current tab not found in list.\n");
        return;
    }
    int index = 0;
    dll_node_t *current = browser->tabs_list->head;
    while (current != node) {
        current = current->next;
        index++;
    }

    // Print the ids of all tabs in circular order, starting from the current tab
    display_ddl(browser->tabs_list, index);
    printf("%s\n", browser->current_tab->current_page->description);
}
