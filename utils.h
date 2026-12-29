/* This file is a utils header file. It contains constants, macros, and function declarations. */

#include "globals.h"
#include "tables.h"

#ifndef UTILS_H
#define UTILS_H

/* Constants and Macros */

#define MIN_FIRST_GROUP_OPCODE 0 /* the min opcode for the first group of commends  */
#define MAX_FIRST_GROUP_OPCODE 4 /* the max opcode for the first group of commends  */
#define MIN_SECOND_GROUP_OPCODE 5 /* the min opcode for the second group of commends  */
#define MAX_SECOND_GROUP_OPCODE 13 /* the max opcode for the second group of commends  */

#define TWO_OPERANDS 2 /* if we have two operands in the commend */
#define ONE_OPERANDS 1 /* if we have one operands in the commend */
#define ZERO_OPERANDS 0 /* if we have zero operands in the commend */

#define IMMEDIATE_ADDRESS 0
#define RELATIVE_ADDRESS 2
#define REGISTERED_ADDRESS 3
#define DIRECT_ADDRESS 1


/* Function declaration */

/* This function adds the file extension type to the end of the file name. */
/* The function receives as input the file name, the extension to add, and the state to which the file should be placed. */
/* The function returns as output the file with the extension */
FILE *open_file_extension(const char*,const char*,const char*);

/* This function prints errors and says on which line the error occurred. */
/* The function receives as input the line number and the string to be printed and prints the string and the line number */
void print_error(int,const char*);

/* This function checks that the entered numbers are integers. */
/* The function accepts a string as input. */
/* The function returns whether the input is an integer or not. */
boolean is_valid_int(const char *);

/* This function tells how many operands should be in the command according to the opcode. */
/* The function receives as input the number which is the opcode. */
/* The function returns an int according to the number of operands in the command. */
int get_operand_count(int );

/* This function tells which addressing method the operand belongs to. */
/* The function accepts as input a pointer to an operand. */
/* The function returns an integer according to the addressing method. */
int get_address_mode(const char *);

#endif
