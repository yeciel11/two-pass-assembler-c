/**
This file contains utility functions for opening a file and adding an extension,
a printing function,
a function for identifying an integer number,
and functions for identifying the number of operands in a command
and the addressing method.
**/
#include "utils.h"

/* This function adds the file extension type to the end of the file name. */
/* The function receives as input the file name, the extension to add, and the state to which the file should be placed. */
/* The function returns as output the file with the extension */
FILE *open_file_extension(const char *source_name,const char *extension,const char *mode)
{
  FILE *file;
  char full_name [FILENAME_MAX];
  
  /* copy the name of the file to array full_name and put at the end extension (like ".as") */
  strcpy(full_name, source_name);
  strcat(full_name, extension);
  
  /* open the file with mode (like "r" or "w") */
  file = fopen(full_name, mode);
  
  if (file == NULL)
  {
    fprintf(stdout,"Error: could not found/open file %s\n", full_name);
  }
  return file;
}

/* This function prints errors and says on which line the error occurred. */
/* The function receives as input the line number and the string to be printed and prints the string and the line number */
void print_error(int line_num, const char *str_error)
{
  fprintf(stdout,"Error in line %d: %s\n", line_num, str_error);
}

/* This function checks that the entered numbers are integers. */
/* The function accepts a string as input. */
/* The function returns whether the input is an integer or not. */
boolean is_valid_int(const char *str)
{
  int i = 0;
  
  /* If the string is empty */
  if (str == NULL || strlen(str) == EQUAL)
  {
    return FALSE;
  }
  
  /* If the number starts with a plus or minus */
  if (str[0] == '-' || str[0] == '+')
  {
    i++;
  }
  
  /* If there is nothing after the plus or minus */
  if (str[i] == '\0')
  {
    return FALSE;
  }
  
  /* Checking that all characters are numbers */
  for(; str[i] != '\0'; i++)
  {
    if (!isdigit(str[i]))
    {
      return FALSE;
    }
  }
  
  /* If we passed all the tests, return true. */
  return TRUE;
}

/* This function tells how many operands should be in the command according to the opcode. */
/* The function receives as input the number which is the opcode. */
/* The function returns an int according to the number of operands in the command. */
int get_operand_count(int opcode)
{
  /* The set of two operand instructions */
  if (opcode >= MIN_FIRST_GROUP_OPCODE && opcode <= MAX_FIRST_GROUP_OPCODE)
  {
    return TWO_OPERANDS;
  }
  /* The set of one operand instructions */
  if (opcode >= MIN_SECOND_GROUP_OPCODE && opcode <= MAX_SECOND_GROUP_OPCODE)
  {
    return ONE_OPERANDS;
  }
  
  /* The set of zero operand instructions */
  return ZERO_OPERANDS;
}

/* This function tells which addressing method the operand belongs to. */
/* The function accepts as input a pointer to an operand. */
/* The function returns an integer according to the addressing method. */
int get_address_mode(const char *operand)
{
  /* If this is an immediate address */
  if (operand[FIRST_INDEX] == '#')
  {
    return IMMEDIATE_ADDRESS;
  }
  
  /* If it is a relative address */
  if (operand[FIRST_INDEX] == '%')
  {
    return RELATIVE_ADDRESS;
  }
  
  /* If it is a registered address */
  if (is_register(operand))
  {
    return REGISTERED_ADDRESS;
  }
  /* If this is a direct address */
  return DIRECT_ADDRESS;
}
