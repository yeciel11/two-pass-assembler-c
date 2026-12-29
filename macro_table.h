/**
This file is a header file for the macro_table file, and it contains function declarations.
**/
#ifndef MACRO_TABLE_H
#define MACRO_TABLE_H

#include "globals.h"

typedef struct macro_node {
    char name[MAX_LINE_LENGTH]; 
    char *content;              
    struct macro_node *next;    
} MacroNode;

/* This function adds a macro to our macro list. */
/* The function receives a two-dimensional pointer to the list of macros, a pointer to the name of the macro you want to insert, and a pointer to the content of the macro. */
/* The function does not return anything, it just inserts a macro into the macro list. */
void add_macro(MacroNode **, const char *, const char *);

/* A function that finds the name of a macro from the list of macros given the entered name. */
/* The function receives as input a pointer to the top of the macro list and a pointer to the name you want to insert. */
/* The function returns the node by the entered name if it is found. */
MacroNode *find_macro(MacroNode *, const char *);

/* A function that releases our macro list */
/* The function accepts as input a pointer to the top of the list. */
/* The function does not return anything, it just releases the linked list of our macros. */
void free_macro_table(MacroNode *);

#endif
