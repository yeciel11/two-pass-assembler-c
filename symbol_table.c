/**
This file handles our linked lists, the smiley list and the externs list,
A function that inserts a symbol into the symbol table,
A function that finds the name of a symbol in the symbol table,
A function that releases the symbol table,
A function that inserts extern into the externs table,
A function that releases the externs table
**/
#include "symbol_table.h"

/* This function inserts a symbol into the symbol table. */
/* The function accepts as input a binary pointer to the list of symbols, a pointer to the symbol name, the line address where it is located, and the symbol type. */
/* The function does not return anything, it just inserts the symbol into the symbol table. */
void add_symbol(SymbolNode **head, const char *name, int address, SymbolType type)
{ 
  /* Allocate space for the new symbol */
  SymbolNode *new_node = (SymbolNode *)malloc(sizeof(SymbolNode));
  if (new_node == NULL)
  {
    fprintf(stdout, "Fatal Error: Memory allocation failed for symbol table\n");
    exit(ERROR);
  }
  
  /* Insert the new symbol into the linked list */
  strcpy(new_node->name, name);
  new_node->address = address;
  new_node->type = type;
  new_node->is_entry = FALSE;
  
  new_node->next = *head;
  *head = new_node;
}

/* A function that finds the name of a symbol based on the entered name */
/* The function receives a pointer to the top of the list and the name of a symbol, and checks whether the name is in the list. */
/* If the name is found, the function returns the node with the same name. */
SymbolNode *find_symbol(SymbolNode *head, const char *name)
{
  SymbolNode *current = head;
  
  /* Running over the list of symbols */
  while (current != NULL)
  {
    if (strcmp(current->name, name) == EQUAL)
    {
      return current;
    }
    current = current->next;
  }
  return NULL;
}

/* A function that releases the linked list of our symbol table */
/* The function receives a pointer to the top of the list of the symbol table. */
/* The function does not return anything, it just releases the list. */
void free_symbol_table(SymbolNode *head)
{
  SymbolNode *temp;
  
  while(head != NULL)
  {
    temp = head;
    head = head->next;
    free(temp);
  }
}

/* A function that inserts the name of the inserted extern into the list of externs. */
/* The function receives as input a two-dimensional pointer to the list, the name of the extern and its row address. */
/* The function does not return anything, it inserts the extern name into the externs list. */
void add_extern (ExternNode **head, const char *name, int address)
{
  ExternNode *new_node = (ExternNode*)malloc(sizeof(ExternNode));
  ExternNode *current = *head;
  
  if (new_node == NULL)
  {
    fprintf(stdout, "Fatal Error: Memory allocation failed for external node\n");
    exit(ERROR);
  }
  
  /* Enter the data of the new extern */
  strcpy(new_node->name, name);
  new_node->address = address;
  new_node->next = NULL;
  
  if (*head == NULL)
  {
    *head = new_node;
    return;
  }
  
  while (current->next != NULL)
  {
    current = current->next;
  }
  current->next = new_node;
}

/* A function that releases our extern list */
/* The function accepts as input a pointer to the top of the list. */
/* The function does not return anything, it releases our list. */
void free_extern_list(ExternNode *head)
{
  ExternNode *temp;
  while (head != NULL)
  {
    temp = head;
    head = head->next;
    free(temp);
  }
}
