/** 
This file is a main header file that all files use. It contains only constants, macros, and typedefs.
**/
#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define FIRST_INDEX 0 /* the first index in array */
#define LAST_CHAR 1 /* the last char in array */
#define SECOND_INDEX 1 /* the second index in array */
#define NO_LENGTH 0 /* if no length at all */

#define MAX_LINE_LENGTH 82 /* the max chars per line */
#define MAX_LABEL_LENGTH 32 /* the max chars for label */
#define MIN_FILE_NAME_LEN 2 /* min 3 arguments need to entered */

#define DATA_CAPACITY 4096 /* our memory */
#define MAX_INT_VALUE 2047 /* max int value in our memory */
#define MIN_INT_VALUE -2048 /* min int value in our memory */
#define MORE_SPACE 1 /* for get more space in malloc */
#define NEXT_INDEX 1 /* for get the next index in array */

#define MASK_0 0 /* zero mask for bit wise  */
#define MASK_FFF 0xFFF /* FFF mask for bit wise  */
#define MASK_1 1 /* ONE mask for bit wise  */

#define EQUAL 0 /* for cmpstr */
#define ERROR 1 /* if we find error in malloc */

#define ARE_SHIFT 12 /* for A,R,E bit wise */
#define ARE_A 0 /* for the A */
#define ARE_R 1 /* for the R */
#define ARE_E 2 /* for the E */
#define ARE_CHECK 3 /* for check if its A,R,E  */

#define START_IC 100 /* the start counter for the code table  */
#define START_DC 0 /* the start counter for the data table  */

#define INITIALIZE 0 /* to initialize arrays */
#define EXTERNAL_ENCODING 0 /* for externs encoding */

#define MIN_NUM_LINE_COMMEND 1 /* min line to save in the code table */

#define SHIFT_OPCODE 8 /* To encode the opcode */
#define SHIFT_FUNCT 4 /* To encode the funct */
#define SHIFT_SOURCE 2 /* To encode the source */
#define ZERO_CODING 0 /* To encode the dest */


/* false and true */
typedef enum {FALSE, TRUE} boolean;

/* Command/line structure */
typedef struct {
  char *name; /* name of the commend */
  int opcode; /* the opcode */
  int funct; /* the funct */
  int source; /* the source */
  int destination; /* the dest */
} Instruction;


#endif




