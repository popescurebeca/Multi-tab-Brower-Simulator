#ifndef DOUBLE_LINKEDLIST_H
#define DOUBLE_LINKEDLIST_H
typedef struct dll_node_t dll_node_t;
typedef struct dll_node_t
{
	void *data;
	dll_node_t *next;
	dll_node_t *prev;
} dll_node_t;

typedef struct double_linked_list_t
{
	dll_node_t *head;
	int size;
	unsigned int data_size;
} double_linked_list_t;

/***********DOUBLE LINKED LIST IMPLEMENTATION************/

double_linked_list_t *create_dll(unsigned int data_size);

void add_last_node_dll(double_linked_list_t *list, void *new_data);

dll_node_t *remove_last_node_dll(double_linked_list_t *list, int n);

unsigned int get_size_dll(double_linked_list_t *list);

dll_node_t *get_nth_node_dll(double_linked_list_t *list, int n);

void dll_free(double_linked_list_t **list);

void display_ddl(double_linked_list_t *list, int n);

#endif