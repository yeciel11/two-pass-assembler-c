/** 
This file contains our assembler's constant tables,
the command table,
the register table, and
the directives table,
and 3 more functions,
a function that finds the command name and returns the line of that command in the command table,
a function that identifies the register name, and 
a function that identifies the directives name.
**/

#include "tables.h"

/* The command table with the opcode and function encoding of each command */
/* The valid source and destination course will help us with the addressing methods. */
static const Instruction instruction_table[] = {
  /*name, opcode, funct, valid_source, valid_destination  */
    {"mov", OPCODE_0, FUNCT_0, SOURCE_VAL_11, DEST_VAL_10},
    {"cmp", OPCODE_1, FUNCT_0, SOURCE_VAL_11, DEST_VAL_11},
    {"add", OPCODE_2, FUNCT_10, SOURCE_VAL_11, DEST_VAL_10},
    {"sub", OPCODE_2, FUNCT_11, SOURCE_VAL_11, DEST_VAL_10},
    {"lea", OPCODE_4, FUNCT_0, SOURCE_VAL_2, DEST_VAL_10},
    {"clr", OPCODE_5, FUNCT_10, SOURCE_VAL_0, DEST_VAL_10},
    {"not", OPCODE_5, FUNCT_11, SOURCE_VAL_0, DEST_VAL_10},
    {"inc", OPCODE_5, FUNCT_12, SOURCE_VAL_0, DEST_VAL_10},
    {"dec", OPCODE_5, FUNCT_13, SOURCE_VAL_0, DEST_VAL_10},
    {"jmp", OPCODE_9, FUNCT_10, SOURCE_VAL_0, DEST_VAL_6},
    {"bne", OPCODE_9, FUNCT_11, SOURCE_VAL_0, DEST_VAL_6},
    {"jsr", OPCODE_9, FUNCT_12, SOURCE_VAL_0, DEST_VAL_6},
    {"red", OPCODE_12, FUNCT_0, SOURCE_VAL_0, DEST_VAL_10},
    {"prn", OPCODE_13, FUNCT_0, SOURCE_VAL_0, DEST_VAL_11},
    {"rts", OPCODE_14, FUNCT_0, SOURCE_VAL_0, DEST_VAL_0},
    {"stop", OPCODE_15, FUNCT_0, SOURCE_VAL_0, DEST_VAL_0}
};

/* Register table */
static const char *registers_table[] = {
  "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"
};
/* Directives table */
static const char *directives_table[] = {
  ".data", ".string", ".entry", ".extern"
};

/* A function that checks that the entered name is the name of a command in the command table. */
/* The function accepts as input a pointer to a name. */
/* The function returns an Instruction pointer to the command line in the table. */
const Instruction *get_instruction(const char *name)
{
  int i;
  int num_instruction;
  
  num_instruction= sizeof(instruction_table) / sizeof(instruction_table[FIRST_INDEX]);
  
  /* We run through all the commands in the table and if we find one, we return a pointer to that row. */
  for(i = FIRST_INDEX; i < num_instruction; i++)
  {
    if(strcmp(name, instruction_table[i].name) == EQUAL)
    {
      return &instruction_table[i];
    }
  }
  return NULL;
}

/* The function checks if the entered name is the name of a register. */
/* The function accepts as input a pointer to a name. */
/* The function returns true if the name is the name of a register. */
boolean is_register(const char *name)
{
  int i;
  
  /* Running on the register table */
  for(i = FIRST_INDEX; i <= MAX_REG_VAL; i++)
  {
    if (strcmp(name, registers_table[i]) == EQUAL)
    {
      return TRUE;
    }
  }
  return FALSE;
}

/* A function that checks if the entered name is the name of a directive. */
/* The function accepts as input a pointer to a name. */
/* The function returns true if the name is the name of a directives. */
boolean is_directive(const char *name)
{
  int i;
  int num_directives;
  
  num_directives = sizeof(directives_table) / sizeof(directives_table[FIRST_INDEX]);
  
  /* Running on the directives table */
  for(i = FIRST_INDEX; i < num_directives; i++)
  {
    if(strcmp(name, directives_table[i]) == EQUAL)
    {
      return TRUE;
    }
  }
  return FALSE;
}

