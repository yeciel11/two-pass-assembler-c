/** 
This file is a header file for the output_generator file and only contains a function declaration.
**/

#ifndef OUTPUT_GENERATOR_H
#define OUTPUT_GENERATOR_H

#include "globals.h"
#include "utils.h"
#include "symbol_table.h"

/* Function declaration */

/* The function extracts from a word what type of command it is based on the high bits. */
/* The function receives as input a word from the code image */
/* The function returns the command type A,R,E */
char get_ARE_char(unsigned short );

/* The function Generates the object (.ob), entry (.ent), and external (.ext) output files using the finalized memory images. */
/* The function input Base file name, symbol table, external list, code/data memory arrays, and final IC/DC counters. */
/* The function is Void; writes the formatted machine code and symbol addresses directly to the file system. */ 
void generate_output_files(const char *, SymbolNode *,ExternNode *, unsigned short [], unsigned short [], int, int);

#endif
