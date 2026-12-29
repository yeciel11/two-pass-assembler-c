/** 
This file is the header file of the macro_table file, it only contains a typedef declaration for a pre_assembler function.
**/
#include "globals.h"
#include "utils.h"
#include "parser.h"
#include "macro_table.h"
#include "tables.h"

#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H


/* This function runs our pre_assembler and passes all the integrity checks 
   First, it adds an am extension to the file name, 
   then it goes line by line, and if there is a macro,
   it enters it into the macro table, and if its name appears, it replaces it with the macro's command line. */
/* The function accepts as input a pointer of type FILE and a pointer to the name of the file two dimensional pointer to the macro list */
/* If all tests are successful, the function creates a file with the extension am that includes the macros and returns true. */
boolean pre_assembler_runner(FILE *, const char *,MacroNode **);

#endif
