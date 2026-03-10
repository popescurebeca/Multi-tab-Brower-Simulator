#ifndef STACK_HELPERS_H
#define STACK_HELPERS_H
#include <stdio.h>
#include <stdlib.h>

/************STACK IMPLEMENTATATION USING SINGLE LINKED LISTS*************/
typedef struct node_t node_t;
typedef struct node_t {
	void *data;
	node_t *next;
} node_t;

typedef struct linked_list_t {
	node_t *head;
	unsigned int data_size;
	unsigned int size;
} linked_list_t;

typedef struct stack_t
{
	linked_list_t *list;
} stack_t;

/********LIST IMPLEMENTATION*********/

linked_list_t *create_list (unsigned int data_size);

void add_first_node (linked_list_t *list, void *new_data);

node_t *remove_first_node (linked_list_t *list);

unsigned int get_size (linked_list_t *list);

void free_list (linked_list_t **list);

/********STACK IMPLEMENTATION*********/

stack_t *create_stack (unsigned int data_size);

void push(stack_t *stack, void *new_data);

void *pop(stack_t *stack);

void free_stack (stack_t *stack);

void free_stack_pages(stack_t *stack);

void clear_stack(stack_t *stack);


#endif
