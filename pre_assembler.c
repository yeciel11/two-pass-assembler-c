/** 
This file contains only one function, which is the pre_assembler.
**/

#include "pre_assembler.h"

/* This function runs our pre_assembler and passes all the integrity checks 
   First, it adds an am extension to the file name, 
   then it goes line by line, and if there is a macro,
   it enters it into the macro table, and if its name appears, it replaces it with the macro's command line. */
/* The function accepts as input a pointer of type FILE and a pointer to the name of the file two dimensional pointer to the macro list */
/* If all tests are successful, the function creates a file with the extension am that includes the macros and returns true. */
boolean pre_assembler_runner(FILE *source_file, const char *base_name_file, MacroNode **macro_head_ptr)
{
  FILE *file_am; /* the new file */
  
  char file_am_name [MAX_LINE_LENGTH];
  char line [MAX_LINE_LENGTH]; /* MAX length of line */
  char *clean_line; /* pointer for the first char after white_space */
  char first_word[MAX_LINE_LENGTH]; /* going to the first word in the line */
  
  int line_len = INITIALIZE;
  int line_num = INITIALIZE; /* this is for the number of the line for errors */
  int cleaner; /*for clean rest of the if is more then 80 chars */
  
  boolean error_found = FALSE; /* if we find error so do not make a new file */
  boolean in_macro_def = FALSE; /* check if we are inside the macro */
  boolean ignore_macro = FALSE; /* If we found an error and it should be ignored */
  boolean mcroend_error; /* If we found an error in the closing line */
  
  boolean has_macro = FALSE; /* If the word mcro is in the line but not the first word */
  boolean has_macro_end = FALSE; /* If the word mcroend is in the line but not the first word */
  
  /* make a linked list for the macros */
  MacroNode *macro_head = NULL;
  
  char cur_macro_name[MAX_LINE_LENGTH]; /* for the name of the macro */
  char *pointer_macro_content = NULL; /* pointer for realloc */
  char *temp_content; /* to check if the realloc was good */
  
  int content_len = 0; /* the length for the content inside macro */
  
  MacroNode *found_macro; /* Check if we found a macro and replace the line with the content */
  
  /* Add the .am extension to the name of the file */
  strcpy(file_am_name, base_name_file);
  strcat(file_am_name,".am");
  
  /* make new file with ending .am */
  file_am = open_file_extension(base_name_file, ".am", "w");
  if(file_am == NULL)
  {
    return FALSE;
  }
  
  /* Starting to run on the lines */
  while (fgets(line, MAX_LINE_LENGTH, source_file) != NULL)
  {
    line_num++;
    
    
    /* check if the line is more then 80 chars */
    if(check_len_line(line))
    {
      print_error(line_num,"Line exceeds maximum length of 80 characters");
      error_found = TRUE;
      
      /* clean the rest of this line if is more then 80 characters */
      while((cleaner = fgetc(source_file)) != '\n' && cleaner != EOF)
      {
        /* no commend need */
      }
      continue; /* continue to the next line */
    }
    
    /* now if is line less then 80 characters, then skip_white_space if we have them */
    clean_line = skip_white(line);
    
    /* if the line is empty or starts with ; we can skip to the next line */
    if (*clean_line == '\0' || *clean_line == '\n' || *clean_line == ';')
    {
      continue; /* continue to the next line */
    }
    
    /* Checking if a line contains the word mcro */
    has_macro = is_mcro_in_line(clean_line);
    
    /* Checking if a line contains the word mcroend */
    has_macro_end = is_mcroend_in_line(clean_line);
    
    /* function that take the first word in the line */
    clean_line = get_word(clean_line,first_word);
    
    
    if (in_macro_def == FALSE && has_macro == TRUE)
    {
      /* If the word mcro is not the first word on the line */
      if (strcmp(first_word, "mcro") != EQUAL)
      {
        print_error(line_num, "Extraneous text before 'mcro' cannot get the mcro name and its contents");
        error_found = TRUE;
        in_macro_def = TRUE; /* Swallow the macro lines */
        ignore_macro = TRUE; /* But ignore them */
        continue;
      }  
    }
    
    /* now if we get to end of macro ("mcroend") */
    if (in_macro_def == TRUE)
    {
      if (has_macro_end == TRUE)
      {
        mcroend_error = FALSE; /* There are currently no errors in the macro definition completion line. */
        
        /* If the first word in the line is not mcroend */
        if (strcmp(first_word,"mcroend") != EQUAL)
        {
          print_error(line_num, "Extraneous text before 'mcroend'");
          error_found = TRUE;
          mcroend_error = TRUE;;
        }
          
        /* check that we do not have more chars after mcroend */
        else if (!is_end_of_line(clean_line))
        {
          print_error(line_num, "Extraneous text after 'mcroend'");
          error_found = TRUE;
          mcroend_error = TRUE;;
        }
         
        /* If no errors are found in the macro start line and the macro end line */
        if (ignore_macro == FALSE && mcroend_error == FALSE)
        {
          /* all is good so we can add the macro to the table */
          add_macro (&macro_head ,cur_macro_name, pointer_macro_content);
        }
          
        /* now we get out from macro_def */
        in_macro_def = FALSE;
        ignore_macro = FALSE;
         
        /* clean the space for the next macro*/
        free(pointer_macro_content);
        pointer_macro_content = NULL;
        content_len = 0;
        continue;
     }
      
     /* now if we are inside macro */
     else
     {
        /* If the macro is invalid, just swallow the lines and ignore them */
        if (ignore_macro == TRUE)
        {
          continue;
        }
        
        /* Allocate space for macro content */
        line_len = strlen(line);
        temp_content = realloc(pointer_macro_content, content_len + line_len + MORE_SPACE);
        
        /* check if the realloc was success */
        if (temp_content == NULL)
        {
          print_error(line_num, "Memory allocation failed while reading macro");
          error_found = TRUE;
          exit(ERROR);
        }
        
        pointer_macro_content = temp_content;
        /* if its the first line */
        if (content_len == NO_LENGTH)
        {
          pointer_macro_content[FIRST_INDEX] = '\0'; /* for the realloc */
        }
        
        strcat(pointer_macro_content, line);
        content_len += line_len;
      }
      continue; /* move to the next line */
    }
  
    
    /* if we fine the word "mcro" */
    if (strcmp(first_word, "mcro") == EQUAL)
    { 
    
      in_macro_def = TRUE;
      
      /* now get the second word that is the name of the macro */
      clean_line = get_word(clean_line,cur_macro_name);
      
      /* if we do not have macro name after 'mrco' */
      if (strlen(cur_macro_name) == EQUAL)
      {
        print_error(line_num,"Missing macro name after 'mcro'");
        error_found = TRUE;
        ignore_macro = TRUE;
        continue;
      }
      
      /* if the name is reserved word */
      if (is_reserved_name(cur_macro_name))
      {
        print_error(line_num, "Invalid macro name (cannot be a reserved word)");
        error_found = TRUE;
        ignore_macro = TRUE;
        continue;
      }
      
      /* if we all ready used this name for another macro */
      if (find_macro(macro_head, cur_macro_name) != NULL)
      {
        print_error(line_num, "Macro name already exists");
        error_found = TRUE;
        ignore_macro = TRUE;
        continue;
      }
      
      /* if we have more characters after the macro name */
      if(!is_end_of_line(clean_line))
      {
        print_error(line_num,"Extraneous text after macro name");
        error_found = TRUE;
        ignore_macro = TRUE;
        continue;
      }
      
      /* now if we passed all the checks that means the macro name is legal */
      continue;
    }
    
    /* now we are not inside macro or at begin or end */
    /* if we find line that call to a macro put in the file .am */
    found_macro = find_macro(macro_head, first_word);
     
    /* If we find a line that uses a macro, we will insert the content of the macro in place of the line. */
    if (found_macro != NULL)
    {
      fputs(found_macro-> content, file_am);
    }
      
    /* we are in regular line */
    else
    {
      fputs(line, file_am);
    }
  
  }
  /* now we finish */
  fclose(file_am);
  
  /* now we need to check if we find errors */
  if (error_found == TRUE)
  {
    remove(file_am_name);
    return FALSE;
  }
  
  /* Updating the original pointer */
  *macro_head_ptr = macro_head;
  return TRUE;
}
