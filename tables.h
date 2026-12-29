/**
This is the header file of the tables file, the file contains declarations of functions, macros and constants.
**/

#ifndef TABLES_H
#define TABLES_H

#include "globals.h"

/* Constants and Macros */

#define OPCODE_0 0
#define OPCODE_1 1
#define OPCODE_2 2
#define OPCODE_4 4
#define OPCODE_5 5
#define OPCODE_9 9
#define OPCODE_12 12
#define OPCODE_13 13
#define OPCODE_14 14
#define OPCODE_15 15

#define FUNCT_0 0
#define FUNCT_10 10
#define FUNCT_11 11
#define FUNCT_12 12
#define FUNCT_13 13

#define SOURCE_VAL_0 0
#define SOURCE_VAL_2 2
#define SOURCE_VAL_11 11

#define DEST_VAL_0 0
#define DEST_VAL_6 6
#define DEST_VAL_10 10
#define DEST_VAL_11 11

#define MAX_REG_VAL 7

/* Function declaration */

/* A function that checks that the entered name is the name of a command in the command table. */
/* The function accepts as input a pointer to a name. */
/* The function returns an Instruction pointer to the command line in the table. */
const Instruction *get_instruction(const char *);

/* The function checks if the entered name is the name of a register. */
/* The function accepts as input a pointer to a name. */
/* The function returns true if the name is the name of a register. */
boolean is_register(const char *);

/* A function that checks if the entered name is the name of a directive. */
/* The function accepts as input a pointer to a name. */
/* The function returns true if the name is the name of a directives. */
boolean is_directive(const char *);

#endif
