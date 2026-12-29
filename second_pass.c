/** 
This file only contains the second_pass_runner function whose purpose is to go through the rows again 
and complete our image code table with all the labels we discovered in the first pass.
**/

#include "second_pass.h"

/* The function Executes the second pass to resolve symbol addresses, complete instruction encoding, and mark entry flags. */
/* The function input File pointer to the .am file, symbol table, code image array, external list pointer, and final IC/DC values. */
/* The function return TRUE if all symbols were successfully resolved and output generation can begin, or FALSE if errors occurred. */
boolean second_pass_runner(FILE *file_am, SymbolNode *symbol_head, unsigned short code_image[], ExternNode **extern_head, int final_IC, int final_DC)
{
   char line[MAX_LINE_LENGTH]; /* to get the line  */
   char *clean_line; /* for the clean line after white space */
   char word[MAX_LINE_LENGTH]; /* for get one word in the line  */
   int line_num = INITIALIZE; /* for error if we find  */
   
   int IC = START_IC; /* the start counter for the code table  */
   
   boolean error_found = FALSE; /* check if we find error or not  */
   SymbolNode *existing_symbol; /* to find symbols in our symbol table */
   
   const Instruction *inst; /* for get the instruction for our instructions table  */
   int num_operands; /* for now how much operands we have in the commend  */
   int L = MIN_NUM_LINE_COMMEND; /* to now how much line we need to save in out code table  */
   char oper1[MAX_LINE_LENGTH] = ""; /* to get the first operand */
   char oper2[MAX_LINE_LENGTH] = ""; /* to get the second operand */
   int src_mode; /* Check the addressing method of the source operand. */
   int dest_mode; /* Check the addressing method of the target operand */
   int dest_offset; /* to know whether the target operand is the next line or two more lines */
   char *search_name; /* To remove the first character if it is an immediate or relative address */
   int distance; /* To calculate the jump distance */
   
   /* Running on the lines */
   while (fgets(line, MAX_LINE_LENGTH, file_am) != NULL)
   {
   
    /* Reset the operands and arrays in each line */
    memset(oper1, FIRST_INDEX, sizeof(oper1));
    memset(oper2, FIRST_INDEX, sizeof(oper2));
    memset(word, FIRST_INDEX, sizeof(word));
    
    src_mode = INITIALIZE;
    dest_mode = INITIALIZE;
    
    line_num++;
    
    
    
    clean_line = skip_white(line);
    
    /* if the line is empty or starts with ; we can skip to the next line */
    if (*clean_line == '\0' || *clean_line == '\n' || *clean_line == ';')
    {
      continue; /* continue to the next line */
    }
    
    /* now get the first word */
    clean_line = get_word(clean_line, word);
    
    /* If it's a label */
    if (word[strlen(word) - LAST_CHAR] == ':')
    {
      /* get the second word */
      clean_line = get_word(clean_line, word);
    }
    
    /* if its directives  */
    if (word[FIRST_INDEX] == '.')
    { 
    
      /* If it's data, string or extern, we already handled it in the first pass. */
      if (strcmp(word, ".data") == EQUAL || strcmp(word, ".string") == EQUAL || strcmp(word, ".extern") == EQUAL)
      {
        continue;
      }
      
      /* If it is .entry */
      else if (strcmp(word, ".entry") == EQUAL)
      {
        /* get the next word */
        clean_line = get_word(clean_line, word);
        
        /* We will check if it exists in the symbol table. */
        existing_symbol = find_symbol(symbol_head, word);
        if (existing_symbol == NULL)
        {
          print_error(line_num, "label declared as .entry not defined in file");
          error_found = TRUE;
        }
        
        /* If it exists we will change the flag to true */
        else 
        {
          existing_symbol->is_entry = TRUE;
        }
        continue;
      }
    }
    
    /* If this is a regular command line */
    else
    {
      /* We will check if the command exists, and if so, we will take its encoding from the command table. */
      inst = get_instruction(word);
      
      /* Let's check how many operands this command should have. */
      num_operands = get_operand_count(inst->opcode);
      
      L = MIN_NUM_LINE_COMMEND + num_operands;
      
      if (num_operands == TWO_OPERANDS)
      {
        /* We will take the first operand word, the comma, and the second operand, no need for checking because we have passed the first pass */
        clean_line = get_word(clean_line, oper1);
        clean_line = get_word(clean_line, word);
        clean_line = get_word(clean_line, oper2);
        
        /* Let's take the addressing methods of the operands */
        src_mode = get_address_mode(oper1);
        dest_mode = get_address_mode(oper2);
        
        if (src_mode == DIRECT_ADDRESS || src_mode == RELATIVE_ADDRESS)
        {
          /* Find its label in the symbol table. */
          existing_symbol = find_symbol(symbol_head, oper1);
          if (existing_symbol == NULL)
          {
            print_error(line_num, "Undefined symbol used as source operands");
            error_found = TRUE;
            continue;
          }
          
          /* If it is an external label, we will add it in addition to the externs list. */
          else
          {
            if (existing_symbol->type == S_EXTERNAL)
            {
              /* We will enter the encoding in the table in addition to the letter E in the high bits. */
              code_image[IC + NEXT_INDEX] = (MASK_0 & MASK_FFF) | (ARE_E << ARE_SHIFT);
              add_extern(extern_head,existing_symbol->name, IC + NEXT_INDEX);
            }
            
            /* If this is a label that is not extern */
            else 
            {
              /* We will encode the command into the table along with the letter R in the high bits. */
              code_image[IC + NEXT_INDEX] = (existing_symbol->address & MASK_FFF) |(ARE_R << ARE_SHIFT);
            }
          }
        }
      }
      
      /* If there is only one operand */
      else if (num_operands == ONE_OPERANDS)
      {
        /* We will take the operand and its addressing method */
        clean_line = get_word(clean_line, oper2);
        dest_mode = get_address_mode(oper2);
      }
      
      /* Handling the target operand if it is a label */
      if (num_operands >= ONE_OPERANDS)
      {
        /* Calculating whether one or two more rows should be saved in the image code table */
        dest_offset = (num_operands == TWO_OPERANDS) ? TWO_OPERANDS : ONE_OPERANDS;
        
        if (dest_mode == DIRECT_ADDRESS || dest_mode == RELATIVE_ADDRESS)
        {
          search_name = (dest_mode == RELATIVE_ADDRESS) ? oper2 + NEXT_INDEX : oper2;
          
          /* We will check if the label is in the symbol table, and take it */
          existing_symbol = find_symbol(symbol_head, search_name);
          if (existing_symbol == NULL)
          {
            print_error(line_num, "Undefined symbol used as destination operands");
            error_found = TRUE;
            continue;
          }
          
          /* If we found the label */
          else
          {
            
            if (dest_mode == RELATIVE_ADDRESS)
            {
              /* Calculating the jump */
              distance = existing_symbol->address - (IC+NEXT_INDEX);
              
              /* Encoding into the code table and adding A in the high bits */
              code_image[IC + dest_offset] = (distance & MASK_FFF) | (ARE_A << ARE_SHIFT);
            }
            
            /* If this is an external label */
            else if (existing_symbol->type == S_EXTERNAL)
            {
              /* Add the encoding to the code image table, plus the letter E in the high bits, and insert the extern into the externs list. */
              code_image[IC + dest_offset] = (MASK_0 & MASK_FFF) | (ARE_E << ARE_SHIFT);
              add_extern(extern_head,existing_symbol->name, IC + dest_offset);
            }
            
            /* If this is a non-extern label */
            else
            {
              code_image[IC + dest_offset] = (existing_symbol->address & MASK_FFF) |(ARE_R << ARE_SHIFT);
            }
          }
        }
      }
      /* Image code table counter promotion */
      IC += L;
    }
    
   }
 /* We will return true if no problems were found. */
 return !error_found;
}
