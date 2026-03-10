#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack_helpers.h"
#include "data_structures.h"

/****************************LINKED LIST IMPLEMENTATION***********************/

linked_list_t *create_list(unsigned int data_size) {
	linked_list_t *list = malloc(sizeof(linked_list_t));
	list->data_size = data_size;
	list->size = 0;
	list->head = NULL;
	return list;
}

void add_first_node(linked_list_t *list, void *new_data) {
    if (!list)
        return;
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->data = malloc(list->data_size);
    memcpy(new_node->data, new_data, list->data_size);
    
    new_node->next = list->head;
    list->head = new_node;
    list->size++;
}


node_t *remove_first_node(linked_list_t *list) {
	if (!list || !list->head)
		return NULL;
	
	node_t *current;
	current = list->head;
	list->head = list->head->next;
	list->size--;
	return current;
}

unsigned int get_size(linked_list_t *list) {
	if (!list)
		return -1;
	return list->size;
}

void free_list (linked_list_t **list) {
	if(!list || !*list)
		return;
	node_t *current;
	while(get_size(*list) > 0) {
		current = remove_first_node(*list);
		free(current->data);
		current->data = NULL;
		current = current->next;
	}
	free(*list);
	*list = NULL;
}

/*****************************STACK IMPLEMENTATION****************************/

stack_t *create_stack (unsigned int data_size) {
	stack_t *stack = malloc(sizeof(stack_t));
	stack->list = create_list(data_size);
	return stack;
}

void *pop(stack_t *stack) {
    if (!stack || stack->list->size == 0)
        return NULL;
        
    node_t *node = remove_first_node(stack->list);
    if (!node)
        return NULL;
        
    void *data = node->data; // Transfer ownership
    free(node);
    return data;
}

void push(stack_t *stack, void *new_data) {
    if (!stack)
        return;
    add_first_node(stack->list, new_data);
}

void free_stack(stack_t *stack) {
    if (!stack) return;
    
    node_t *current = stack->list->head;
    while (current) {
        node_t *tmp = current;
        current = current->next;
        free(tmp->data);
        free(tmp);
    }
    free(stack->list);
    free(stack);
}

void free_stack_pages(stack_t *stack) {
    if (!stack || !stack->list)
        return;
        
    node_t *current = stack->list->head;
    while (current) {
        node_t *tmp = current;
        current = current->next;
        
        // Free the page if it exists
        page_t **page_ptr = (page_t **)tmp->data;
        if (page_ptr && *page_ptr) {
            free_page(*page_ptr);
        }
        
        // Free the node data (pointer container)
        free(tmp->data);
        free(tmp);
    }
    
    free(stack->list);
    free(stack);
}

void clear_stack(stack_t *stack) {
    if (!stack) return;
    while (get_size(stack->list) > 0) {
        void *pop_data = pop(stack);
        if (pop_data) {
            page_t *p = *(page_t **)pop_data;
            free_page(p);
            free(pop_data);
        }
    }
}
