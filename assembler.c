/** 
This file contains the main function that manages the entire assembler process, 
opens the files, sends them to the pre assembler, then to the two passes, and then creates the output files.
**/

#include "globals.h"
#include "utils.h"
#include "symbol_table.h"
#include "pre_assembler.h"
#include "first_pass.h"
#include "second_pass.h"
#include "output_generator.h"

/* The main function Serves as the programs entry point, orchestrating the pre assembler, both passes, and output generation for all provided files. */
/* The main function input is Command line argument count (argc) and an array of source file names provided without extensions (argv). */
/* The main function returns 0 upon successful program termination, indicating the entire assembly process has concluded. */
int main(int argc, char *argv[])
{
  unsigned short data_image[DATA_CAPACITY] = {INITIALIZE}; /* create the data image table  */
  unsigned short code_image[DATA_CAPACITY] = {INITIALIZE}; /* create the code image table  */
  int final_IC; /* its going to be the final IC */
  int final_DC; /* its going to be the final DC */
  
  int i;
  FILE *source_file; 
  FILE *file_am;
  
  SymbolNode *symbol_head; /* create the list of the symbol table */
  ExternNode *extern_head; /* create the list of the externs table */
  MacroNode *macro_head; /* make a linked list for the macros */
  
  /* if did not entered a file name in the commend */
  if(argc < MIN_FILE_NAME_LEN)
  {
    fprintf(stdout, "Error: Missing file names. \n");
    return ERROR;
  }
  
  /* going with loop on all the files */
  for(i = SECOND_INDEX; i < argc; i++)
  {
    /* Initialize variables at the beginning of each file */
    final_IC = INITIALIZE;
    final_DC = INITIALIZE;
    
    symbol_head = NULL;
    extern_head = NULL;
    macro_head = NULL;
    
    /* Clearing the memory */
    memset(code_image, FIRST_INDEX, sizeof(code_image));
    memset(data_image, FIRST_INDEX, sizeof(data_image));
    
    /* Starting to work on the file */
    fprintf(stdout, "Working on file %s\n",argv[i]);
    
    /*  put in the end .as */
    source_file = open_file_extension(argv[i], ".as", "r");
    
    if(source_file == NULL)
    {
      continue; /* go to the next file */
    }
    
    /* send the file for the pre_assmbler */
    if (!pre_assembler_runner(source_file, argv[i], &macro_head))
    {
      fprintf(stdout, "Errors found in pre-assembler for %s \n\n", argv[i]);
      fclose(source_file);
      continue;
    }
    fclose(source_file); /* now we can close the source_file */
    
     /*  put in the end .am */
    file_am = open_file_extension(argv[i], ".am", "r");
    if (file_am == NULL)
    {
      continue;
    }
    
    /* running the first pass */
    if (first_pass_runner(file_am, &symbol_head, code_image, data_image, &final_IC, &final_DC,macro_head))
    {
      rewind(file_am);
      
      /* if the first pass was good running the second pass */
      if (second_pass_runner(file_am, symbol_head, code_image, &extern_head, final_IC, final_DC))
      {
        /* If both passes were successful, the output files are generated. */
        generate_output_files(argv[i], symbol_head, extern_head, code_image, data_image, final_IC, final_DC);
        fprintf(stdout, "Success output files generated for %s\n\n", argv[i]);
      }
      else
      {
        /* If there was an error in the second pass */
        fprintf(stdout, "Errors found in second_pass for %s, cannot generated files\n\n",argv[i]);
      }
    }
    else 
    { 
      /* If there was an error on the first pass */
      fprintf(stdout, "Error found in first_pass for %s, cannot generated files\n\n", argv[i]);
    }
    
    /* close the file and free the lists */
    fclose(file_am);
    free_symbol_table(symbol_head);
    free_extern_list(extern_head);
    free_macro_table(macro_head);
    
  }
  
  fprintf (stdout,"\nfinished processing all files. \n");
  return 0;
}
