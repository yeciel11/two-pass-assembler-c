/**
This is the header file of the parser file, the file contains declarations of functions, macros and constants.
**/

#ifndef PARSER_H
#define PARSER_H

#include "globals.h"
#include "utils.h"
#include "tables.h"

/* Function declaration */

/* The function returns the length of the line. */
/* The function accepts as input a pointer to the beginning of the line. */
/* The function returns true if the character \n is not present and the number of characters is equal to the maximum number of characters. */
boolean check_len_line(const char *);

/* The function skips white space characters. */
/* The function receives a pointer to a point in the line. */
/* The function returns a pointer to the first character that is not a white space character. */
char *skip_white(const char *);

/* This function inserts the first word pointed to by the variable line into the character array word. */
/* The function receives as input a pointer to the line array and a pointer to the beginning of the word array. */
/* The function inserts one word into the word array from the line array and returns a pointer to the next word in the line. */
char *get_word(char*,char*);

/* This function checks whether the name is a reserved name. */
/* The function accepts as input a pointer to a name. */
/* The function returns true if the name is a reserved name. */
boolean is_reserved_name(const char *name);

/* The function checks that we have reached the end of the line and that there are no more non-white space characters. */
/* The function accepts as input a pointer to a row */
/* The function returns true. There are no more characters that are not white. */
boolean is_end_of_line(char *);

/* The function checks that the label name is valid. */
/* The function receives as input a pointer to the name of the label. */
/* The function returns true if the name is valid. */
boolean is_valid_label_name(const char *);

/* The function checks that only integers and commas appear after .data and inserts the numbers into the data array. */
/* The function receives as input a pointer to a row of .data, the data set, a pointer to the counter of the data set, and the row number. */
/* The function returns true if the row is valid, and inserts the numbers into the data array. */
boolean data_directive(char *,unsigned short [], int *, int);

/* The function checks that the string entered in the line .string is valid. */
/* The function receives as input a pointer to a row of .data, the data set, a pointer to the counter of the data set, and the row number. */
/* The function returns true if the string is valid. */
boolean string_directive(char *,unsigned short [], int *, int);

/* This function checks the operands for correctness and that there is a comma between them and no additional characters after them. */
/* The function accepts as input a pointer to the first operand, a pointer to a comma, a pointer to the second operand, a pointer to the next operand, and the line number. */
/* The function returns true if the pattern of the operands is true. */
boolean check_line_two_operands(char * , char * , char * , char *, int );

/* This function checks the lines that should have only one operand and that the line is correct in terms of its format. */
/* The function receives as input a single operand pointer to the next operand and the line number. */
/* The function returns true if the line format is standard. */
boolean check_line_one_operand(char * , char *, int );

/* This function checks if the word mcro is present in the line. */
/* The function receives a pointer to the beginning of the line. */
/* The function returns true if the word mcro is in the line */
boolean is_mcro_in_line(char *);

/* This function checks if the word mcroend is present in the line. */
/* The function receives a pointer to the beginning of the line. */
/* The function returns true if the word mcroend is in the line */
boolean is_mcroend_in_line(char *);

#endif
