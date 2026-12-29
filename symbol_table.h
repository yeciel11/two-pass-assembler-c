/**
This file is the header file of symbol_table, it contains function declarations, and typedefs declarations.
**/
#include "globals.h"

#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

/* Typedef definitions */

typedef enum {
  S_CODE,
  S_DATA,
  S_EXTERNAL
} SymbolType;

/* Node type in the symbol table */ 
typedef struct symbol_node {
  char name[MAX_LABEL_LENGTH];
  int address;
  SymbolType type;
  boolean is_entry;
  struct symbol_node *next;
} SymbolNode;

/* The node type in the externs table */
typedef struct extern_node {
  char name[MAX_LABEL_LENGTH];
  int address;
  struct extern_node *next;
} ExternNode;

/* Function declaration */

/* This function inserts a symbol into the symbol table. */
/* The function accepts as input a binary pointer to the list of symbols, a pointer to the symbol name, the line address where it is located, and the symbol type. */
/* The function does not return anything, it just inserts the symbol into the symbol table. */
void add_symbol(SymbolNode **, const char *, int, SymbolType);

/* A function that finds the name of a symbol based on the entered name */
/* The function receives a pointer to the top of the list and the name of a symbol, and checks whether the name is in the list. */
/* If the name is found, the function returns the node with the same name. */
SymbolNode *find_symbol(SymbolNode *, const char *);

/* A function that releases the linked list of our symbol table */
/* The function receives a pointer to the top of the list of the symbol table. */
/* The function does not return anything, it just releases the list. */
void free_symbol_table(SymbolNode *);

/* A function that inserts the name of the inserted extern into the list of externs. */
/* The function receives as input a two-dimensional pointer to the list, the name of the extern and its row address. */
/* The function does not return anything, it inserts the extern name into the externs list. */
void add_extern (ExternNode **, const char *, int) ;

/* A function that releases our extern list */
/* The function accepts as input a pointer to the top of the list. */
/* The function does not return anything, it releases our list. */
void free_extern_list(ExternNode *);

#endif
