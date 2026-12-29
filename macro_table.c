/** 
This file handles the linked list of our macros, there are 3 functions in this file
A function that inserts a macro into our macro list,
A function that finds a macro in our macro list,
A function that releases our macro list.
**/

#include "macro_table.h"

/* This function adds a macro to our macro list. */
/* The function receives a two-dimensional pointer to the list of macros, a pointer to the name of the macro you want to insert, and a pointer to the content of the macro. */
/* The function does not return anything, it just inserts a macro into the macro list. */
void add_macro(MacroNode **head, const char *name, const char *content)
{
  MacroNode *new_node = (MacroNode *)malloc(sizeof(MacroNode));
  if (new_node == NULL)
  {
    fprintf(stdout, "Error: Memory allocation failed for macro_node");
    exit(ERROR);
  }
  
  strcpy(new_node->name, name);
  
  if (content == NULL || strlen(content) == NO_LENGTH)
  {
      new_node->content = (char *)malloc(MORE_SPACE);
      if (new_node->content != NULL) {
          new_node->content[FIRST_INDEX] = '\0';
      }
  }
  else
  {
  
    new_node->content = (char *)malloc(strlen(content) + MORE_SPACE);
    if (new_node->content == NULL) 
    {
      fprintf(stdout, "Error: Memory allocation failed for macro_node");
      exit(ERROR);
    }
  }
  /* Insert the macro content into the list */
  strcpy(new_node->content,content);
  
  new_node->next = *head;
  *head = new_node;
}

/* A function that finds the name of a macro from the list of macros given the entered name. */
/* The function receives as input a pointer to the top of the macro list and a pointer to the name you want to insert. */
/* The function returns the node by the entered name if it is found. */
MacroNode *find_macro(MacroNode *head, const char *name)
{
  MacroNode *current = head;
  while (current != NULL)
  {
    if (strcmp(current->name,name) == EQUAL)
    {
      return current;
    }
    current = current->next;
  }
  return NULL;
}

/* A function that releases our macro list */
/* The function accepts as input a pointer to the top of the list. */
/* The function does not return anything, it just releases the linked list of our macros. */
void free_macro_table(MacroNode *head)
{
  MacroNode *temp;
  while (head != NULL)
  {
    temp = head;
    head = head->next;
    free(temp->content);
    free(temp);
  }
}
