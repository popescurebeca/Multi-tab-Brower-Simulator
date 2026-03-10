#ifndef COMMANDS_H
#define COMMANDS_H
#include "data_structures.h"

typedef enum {
	NEW_TAB,
	CLOSE,
	OPEN,
	NEXT,
	PREV,
	PAGE,
	BACKWARD,
	FORWARD,
	PRINT,
	PRINT_HISTORY
} command_t;

command_t convert_command_to_enum(char *command);
void handle_command(char *command, browser_t *browser, page_t *pages, int num_pages);

void new_tab_cmd(browser_t *browser);

void close_tab_cmd(browser_t *browser);

void open_id_cmd(browser_t *browser,int id);

void next_cmd(browser_t *browser);

void prev_cmd(browser_t *browser);

void page_id_cmd(browser_t *browser, page_t *pages, int num_pages, int id);

void backward_cmd(browser_t *browser);

void forward_cmd(browser_t *browser);

void print_history_id(browser_t *browser, int id);

void print_cmd(browser_t *browser);

#endif
