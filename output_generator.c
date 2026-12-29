/** 
This file contains two functions, one get_ARE_char which checks the command type and returns the character according to the command found, and a second function which creates the output files and prints the lines of code parameters and the data image there according to the required format and creates the entry files and extern files if required.
**/

#include "output_generator.h"

/* The function extracts from a word what type of command it is based on the high bits. */
/* The function receives as input a word from the code image */
/* The function returns the command type A,R,E */
char get_ARE_char(unsigned short word)
{
  int ARE_val;
   /* check with 3 in binary is 11 */
  ARE_val = (word >> ARE_SHIFT) & ARE_CHECK;
  
  /* if its 00 then its A */
  if (ARE_val == ARE_A)
  {
    return 'A';
  }
  
  /* if its 01 then its R */
  else if (ARE_val == ARE_R)
  {
    return 'R';
  }
  
  else
  {
  /* if its 11 then its E */
  return 'E';
  }
}

/* The function Generates the object (.ob), entry (.ent), and external (.ext) output files using the finalized memory images. */
/* The function input Base file name, symbol table, external list, code/data memory arrays, and final IC/DC counters. */
/* The function is Void; writes the formatted machine code and symbol addresses directly to the file system. */ 
void generate_output_files(const char *base_name, SymbolNode *symbol_head, ExternNode *extern_head, unsigned short code_image[], unsigned short data_image[], int final_IC, int final_DC)
{
  FILE *file_ob, *file_ent, *file_ext; /* for create the output files */
  SymbolNode *curr_sym; /* to run on the symbol table */
  ExternNode *curr_ext; /* to run on the extern table */
  int i;
  boolean has_entry = FALSE; /* to check if we have entry symbol */
  
  /* Create the .ob file */
  file_ob = open_file_extension(base_name, ".ob", "w");
  if (file_ob == NULL)
  {
    return;
  }
  
  /* Print IC,DC at the top of the file */
  fprintf(file_ob, " %d %d \n", final_IC - START_IC, final_DC);
  
  /* Running on the code image table */
  for (i = START_IC ; i < final_IC; i++)
  {
    /* Print the lines of the code image to the file according to the required format. */
    fprintf(file_ob, "%04d %03X %c\n", i, code_image[i] & MASK_FFF, get_ARE_char(code_image[i]));
  }
  
  /* Running on the data table */
  for (i = START_DC; i < final_DC; i++)
  {
    /* Print the rows of the data table to a file according to the required format. */
    fprintf(file_ob, "%04d %03X %c\n", final_IC + i, data_image[i] & MASK_FFF, get_ARE_char(data_image[i]));
  }
  
  /* Close the file. */
  fclose(file_ob);
  
  /* Check if an entry type symbol exists */
  curr_sym = symbol_head;
  while (curr_sym != NULL)
  {
    if (curr_sym->is_entry)
    {
      has_entry = TRUE;
    }
    curr_sym = curr_sym->next;
  }
  
  /* Create an .ent file if such a symbol exists in the symbol table */
  if (has_entry)
  {
    file_ent = open_file_extension(base_name, ".ent", "w");
    curr_sym = symbol_head;
    while (curr_sym != NULL)
    {
      if (curr_sym->is_entry)
      {
        fprintf(file_ent, "%s %04d\n", curr_sym->name, curr_sym->address);
      }
      curr_sym = curr_sym->next;
    }
    fclose(file_ent);
  }
  
  /* Check if an extern symbol exists */
  if (extern_head != NULL)
  {
    file_ext = open_file_extension(base_name, ".ext", "w");
    curr_ext = extern_head;
    
    /* Create an .ext file and run the list of externs */
    while (curr_ext != NULL)
    {
      fprintf(file_ext, "%s %04d\n", curr_ext->name, curr_ext->address);
      curr_ext = curr_ext->next;
    }
    fclose(file_ext);
  }
}
