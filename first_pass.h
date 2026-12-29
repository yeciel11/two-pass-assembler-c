/** 
This file is a header file for the first_pass file. It only contains a declaration of the function.
**/
#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include "globals.h"
#include "utils.h"
#include "parser.h"
#include "macro_table.h"
#include "symbol_table.h"
#include "tables.h"

/* Function declaration */

/* The function Executes the first pass to build the symbol table, encode data, and partially encode instructions. */
/* The function input is File pointer to the .am file, symbol table pointer, code/data image arrays, and pointers for final IC/DC and from the macro list. */
/* The function return TRUE if the pass succeeded and structures are ready for the second pass, or FALSE if errors were found. */
boolean first_pass_runner(FILE *, SymbolNode **, unsigned short [], unsigned short [], int *, int *,MacroNode *);

#endif 
