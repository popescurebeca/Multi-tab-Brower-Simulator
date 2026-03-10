# Project Documentation

In this project, we built a simple browser simulator in C.

We used a circular doubly‑linked list to manage tabs (NEXT/PREV) and two stacks (singly‑linked lists) for each tab’s back/forward history.
Pages and commands are loaded from an input file, and operations like OPEN, CLOSE, PAGE, BACKWARD, FORWARD and PRINT_HISTORY update the data structures accordingly.

## Project Structure
.
├── main.c                 # Program entry point: opens files, calls handle_files()
├── helpers.c/.h           # File parsing, trimming, page‐list management
├── commands.c/.h          # Command parsing & dispatch to handlers
├── data_structures.c/.h   # Browser, tab, page types & core operations
├── double_linkedlist.c/.h # Circular doubly‐linked list for tab management
└── stack_helpers.c/.h     # Singly‐linked list stack for page history

# Implementation Overview

`Initialization`
-> init_browser() creates the browser_t with a main tab (ID 0) pointing to an “implicit” page
-> init_tab() creates a tab_t which will be stored in the DLL data structure
-> Pages are read into a fixed array; pages[0] is the implicit page

`Command Handling`
-> handle_command() tokenizes each line, maps the command string to an enum and calls the corresponding handler in commands.c
-> Supported commands:  
		-> NEW_TAB -> Open a new tab and assign it a unique incremental ID and switch to it.
		-> CLOSE -> Close the current tab (cannot close the main tab with ID 0 or if only one tab remains).
		-> OPEN <id> -> Switch to the tab with the given unique ID.
		-> NEXT -> Switch to the next tab in the circular list.
		-> PREV -> Switch to the previous tab in the circular list.
		-> PAGE <id> -> Navigate the current tab to the page with the given ID, clearing forward history and pushing current to backward stack.
		-> BACKWARD -> Go back one page in the current tab’s history. Pushes the current page onto forward stack.
		-> FORWARD -> Go forward one page in the current tab’s history. Pushes the current page onto backward stack.
		-> PRINT -> Print all open tab IDs (circularly, starting from current) followed by the current page’s URL.
		-> PRINT_HISTORY <id> -> Print the full navigation history of the tab with the given ID: forward stack (most recent first), current page, then backward stack.

`Tab Management`
-> Tabs are stored in a circular doubly–linked list (double_linkedlist.c), allowing NEXT/PREV operations
-> Each tab has its own backward/forward history stacks (stack_helpers.c)

`Navigation`
-> PAGE <id> pushes the old current_page onto the backward stack, clears forward stack, and sets the new page
-> BACKWARD/FORWARD swap pages between backward and forward stacks

`Output`
-> Results of PRINT and PRINT_HISTORY commands are sent to the output file in the specified format

`Memory management`
-> Every malloc is paired with a matching free to ensure no memory is leaked and also preventing double-frees
-> We check each allocation for success and we traverse and deallocate all pages, tabs, stacks, and list nodes using the following functions: free_page(), free_tab(), free_stack_pages(), and dll_free()
-> When navigating or closing tabs, we carefully remove and free any temporary copies of pages pushed onto the history stacks

`Code modularity`
-> The code is organized into focused modules—commands, data structures, stack helpers, linked‐list, and I/O helpers—each with its own header and source files
-> File separation means you can work on parsing commands without touching list logic, or update the history stacks independently of the tab‐management code
-> Each module is small, easy to read, and simple to test or replace, which makes the whole project easy to extend



