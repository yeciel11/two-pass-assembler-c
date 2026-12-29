/** 
This file is a header file for the second_pass file. It only contains a declaration of the function.
**/

#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include "globals.h"
#include "utils.h"
#include "parser.h"
#include "symbol_table.h"
#include "tables.h"

/* Function declaration */

/* The function Executes the second pass to resolve symbol addresses, complete instruction encoding, and mark entry flags. */
/* The function input File pointer to the .am file, symbol table, code image array, external list pointer, and final IC/DC values. */
/* The function return TRUE if all symbols were successfully resolved and output generation can begin, or FALSE if errors occurred. */
boolean second_pass_runner(FILE *, SymbolNode *, unsigned short [], ExternNode **, int , int);

#endif
