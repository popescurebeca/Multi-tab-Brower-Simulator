#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "double_linkedlist.h"
#include "data_structures.h"

double_linked_list_t *create_dll(unsigned int data_size) {
	double_linked_list_t *list = malloc(sizeof(double_linked_list_t));
	list->data_size = data_size;
	list->size = 0;
	list->head = NULL;

	return list;
}

void add_last_node_dll(double_linked_list_t *list, void *new_data) {
	if (!list)
		return;
	dll_node_t *new_node = (dll_node_t *)malloc(sizeof(dll_node_t));
	new_node->data = malloc(list->data_size);
	memcpy(new_node->data, new_data, list->data_size);

	if (list->head == NULL) {
		list->head = new_node;
		new_node->next = new_node;
		new_node->prev = new_node;
	} else {
		dll_node_t *current = list->head;
		while (current->next != list->head) {
			current = current->next;
		}
		// Insert the new node at the end of the list
		current->next = new_node;	
		new_node->prev = current;
		new_node->next = list->head;
        list->head->prev = new_node;
	}
	list->size++;
}

dll_node_t *remove_last_node_dll(double_linked_list_t *list, int index) {
    if (!list || list->size == 0)
        return NULL;

    dll_node_t *current = list->head;
    // If the index is out of bounds, return NULL
    for (int i = 0; i < index; i++) {
         current = current->next;
    }
	if (list->size == 1) {
         list->head = NULL;
         list->size = 0;
         return current;
    }

    // Renew the pointers to remove the node from the list
    current->prev->next = current->next;
    current->next->prev = current->prev;
    if (current == list->head)
         list->head = current->next;

    list->size--;

    // Detach (deallocate) the node from the circular list
    current->next = NULL;
    current->prev = NULL;
    return current;
}


unsigned int get_size_dll(double_linked_list_t *list) {
	if (!list)
		return -1;
	return list->size;
}

dll_node_t *get_nth_node_dll(double_linked_list_t *list, int n) {
	if (!list || n >= list->size)
		return NULL;
	dll_node_t *current = list->head;
	for (int i = 0; i < n; i++) {
		current = current->next;
	}
	return current;
}

void dll_free(double_linked_list_t **list)
{
    if (!list || !(*list))
        return;

    dll_node_t *head = (*list)->head;
    if (head != NULL) {
        dll_node_t *current = head;
        dll_node_t *tmp;
        do {
            tmp = current;
            current = current->next;

            free(tmp->data);
            free(tmp);
        } while (current != head);
    }
    free(*list);
    *list = NULL;
}

void display_ddl(double_linked_list_t *list, int n) {
    if (!list) {
        printf("Lista sau nodul de start sunt invalide.\n");
        return;
    }

    if (list->size == 0) {
        printf("Lista este goală.\n");
        return;
    }

    dll_node_t *start = get_nth_node_dll(list, n);
	if (!start) {
		printf("Nodul %d nu există în listă.\n", n);
		return;
	}
	dll_node_t *current = start;
	do {
		tab_t *tab = *(tab_t **)current->data;
		if (!tab) {
			printf("Tab-ul este NULL.\n");
			return;
		}
		printf("%d ", tab->id);
		current = current->next;
	} while (current != start);

	printf("\n");

}






