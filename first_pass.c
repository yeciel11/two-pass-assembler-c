/** 
This file only contains the first_pass_runner function, whose job is to go through the received file line by line, check for errors, and if not, build an array of code images.
**/
#include "first_pass.h"

/* The function Executes the first pass to build the symbol table, encode data, and partially encode instructions. */
/* The function input is File pointer to the .am file, symbol table pointer, code/data image arrays, and pointers for final IC/DC and from the macro list. */
/* The function return TRUE if the pass succeeded and structures are ready for the second pass, or FALSE if errors were found. */
boolean first_pass_runner(FILE *file_am, SymbolNode **symbol_head, unsigned short code_image[], unsigned short data_image[], int *final_IC, int *final_DC, MacroNode *macro_head)
{
  int IC = START_IC; /* the start counter for the code table  */
  int DC = START_DC; /* the start counter for the data table  */
  
  char line [MAX_LINE_LENGTH]; /* MAX length of line */
  char *clean_line; /* pointer for the first char after white_space */
  char word[MAX_LINE_LENGTH]; /* take a word in the line */
  char label_name[MAX_LABEL_LENGTH] = {INITIALIZE}; /* for get the label name */
  int line_num = INITIALIZE; /* this is for the number of the line for errors */
  int cleaner; /* this for clean buffer if has more then 80 char in the line  */
  
  /* All these variables are for checking a line that is a regular command line.  */
  
  const Instruction *inst; /* for get the instruction for our instructions table  */
  char oper1[MAX_LINE_LENGTH]; /* to get the first operand */
  char oper2[MAX_LINE_LENGTH]; /* to get the second operand */
  int src_mode; /* Check the addressing method of the source operand. */
  int dest_mode; /* Check the addressing method of the target operand */
  int num_operands; /* for now how much operands we have in the commend  */
  unsigned short first_word; /* to encode the command word */
  int L = MIN_NUM_LINE_COMMEND; /* to now how much line we need to save in out code table  */
  int reg_num1; /* For the first register */
  int reg_num2; /* For the second register */
  int dest_offset; /* to know whether the target operand is the next line or two more lines */
  
  boolean error_found = FALSE; /* check if we find error or not  */
  boolean has_label; /* check if is label  */
  
  SymbolNode *existing_symbol; /* to find symbols in our symbol table */
  
  /* Running on the lines */
  while (fgets(line, MAX_LINE_LENGTH, file_am) != NULL)
  {
    /* Reset the operands and arrays in each line */
    memset(oper1, FIRST_INDEX, sizeof(oper1));
    memset(oper2, FIRST_INDEX, sizeof(oper2));
    memset(word, FIRST_INDEX, sizeof(word));
    
    first_word = INITIALIZE;
    src_mode = INITIALIZE;
    dest_mode = INITIALIZE;
    
    reg_num1 = INITIALIZE;
    reg_num2 = INITIALIZE;
    
    line_num++;
    has_label = FALSE;
    label_name[FIRST_INDEX] = '\0';
    
    /* check if the line is more then 80 chars */
    if(check_len_line(line))
    {
      print_error(line_num,"Line exceeds maximum length of 80 characters");
      error_found = TRUE;
      
      /* clean the rest of this line if is more then 80 characters */
      while((cleaner = fgetc(file_am)) != '\n' && cleaner != EOF)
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
    
    /* now get the first word */
    clean_line = get_word(clean_line, word);
    
    /* If the end of the first line is ':' */
    if (word[strlen(word) - LAST_CHAR] == ':')
    {
      has_label = TRUE;
      
      /* Copy the name without the ':' */
      strncpy(label_name, word, strlen(word) - LAST_CHAR);
      label_name[strlen(word) - LAST_CHAR] = '\0';
      
      /* Checking if the label has already been defined */
      existing_symbol = find_symbol(*symbol_head, label_name);
      if (existing_symbol != NULL)
      {
        print_error(line_num, "Label already defined");
        error_found = TRUE;
        continue;
      }
      
      /* check if the label is good for using*/
      if (!is_valid_label_name(label_name))
      {
        print_error(line_num, "Invalid label name");
        error_found = TRUE;
        continue;
      }
      
      /* Checking that the label is not the name of a macro */
      if (find_macro(macro_head, label_name) != NULL)
      {
        print_error(line_num, "Label name cannot be identical to a macro name");
        error_found = TRUE;
        continue;
      }
      
       /* get the next word after the label */
      clean_line = get_word(clean_line, word);
    }
    
    /* If it starts with '.' it's directives */
    if (word[FIRST_INDEX] == '.')
    { 
      /* if its .data */
      if (strcmp(word, ".data") == EQUAL)
      {
        if (has_label)
        {
           add_symbol(symbol_head, label_name, DC, S_DATA);
        }
        
        if (!data_directive(clean_line, data_image, &DC, line_num))
        {
          error_found = TRUE;
          continue;
        }
        
      }
      /* if its .string */
      else if (strcmp(word, ".string") == EQUAL)
      {
        if (has_label)
        {
          add_symbol(symbol_head, label_name, DC, S_DATA);
        }
        if (!string_directive(clean_line, data_image, &DC, line_num))
        {
        error_found = TRUE;
        continue;
        }
      }
      /* if its .extern */
      else if (strcmp(word, ".extern") == EQUAL)
      {
        /* get the word after the extern */
        clean_line = get_word(clean_line, word);
        
        existing_symbol = find_symbol(*symbol_head, word);
        if (existing_symbol != NULL && existing_symbol->type != S_EXTERNAL)
        {
          print_error(line_num, "Local label cannot be declared a external");
          error_found = TRUE;
        }
        else if (existing_symbol == NULL)
        {
          add_symbol(symbol_head, word, EXTERNAL_ENCODING, S_EXTERNAL);
        }
        continue;
      }
      /* if its .entry */
      else if (strcmp(word, ".entry") == EQUAL)
      {
        continue; /* We'll take care of that in the second pass. */
      }
      
      /* If appeared and then none of the directives appeared */
      else
      {
        print_error(line_num, "Unknown directive");
        error_found = TRUE;
        continue;
      }
    }
    
    else
    {
      /* If we found a label, we will add it to the list of symbols. */
      if (has_label)
      {
         add_symbol(symbol_head, label_name, IC, S_CODE); 
      }
      
       /* We will check if the command exists, and if so, we will take its encoding from the command table. */
      inst = get_instruction(word);
      
      if (inst == NULL)
      {
        print_error(line_num, "Unknown instruction");
        error_found = TRUE;
        continue;
      }
       /* We will check how many operands should be in this command line, according to the opcode. */
      num_operands = get_operand_count(inst->opcode);
      L = MIN_NUM_LINE_COMMEND + num_operands;
      
      /* If we exceeded the limits of the array */
      if (IC + L > DATA_CAPACITY)
      {
        print_error(line_num,"Memory overflow, program is too large.");
        error_found = TRUE;
        break; /* get out because we do not have more memory */
      }
      
      /* If this is a two-operand instruction */
      if (num_operands == TWO_OPERANDS)
      {
        /* We take the first operand */
        clean_line = get_word(clean_line, oper1);
        /* We will check if there is a comma between the operands. */
        clean_line = get_word(clean_line, word);
        /* We take the second operand */
        clean_line = get_word(clean_line, oper2);
        
        /* Checking that a correct pattern of two operands was actually entered */
        if (!check_line_two_operands(oper1,word,oper2,clean_line,line_num))
        {
          continue;
        }
        
        /* We will examine the possible addressing methods for the command. */
        src_mode = get_address_mode(oper1);
        dest_mode = get_address_mode(oper2);
        
        /* Checking the addressing method of the source operand */
        if ((inst->source & (MASK_1 << src_mode)) == EQUAL )
        {
          print_error(line_num, "Invalid source addressing mode for this instruction");
          error_found = TRUE;
          
        }
        
        /* Checking the addressing method of the dset operand */
        if ((inst->destination & (MASK_1 << dest_mode)) == EQUAL)
        {
          print_error(line_num, "Invalid destination addressing mode for this instruction");
          error_found = TRUE;
        }
      }
      
      /* If the number of operands of the instruction is one */
      else if (num_operands == ONE_OPERANDS)
      {
        /* We take the operand */
        clean_line = get_word(clean_line, oper2);
        /* need to do check one operand line */
        
        if (!check_line_one_operand(oper2,clean_line,line_num))
        {
          continue;
        }

        
        dest_mode = get_address_mode(oper2);
        
        if ((inst->destination & (MASK_1 << dest_mode)) == EQUAL)
        {
          print_error(line_num, "Invalid destination addressing mode for this instruction");
          error_found = TRUE;
          continue;
        }
      }
      
      /* If this is not the end of the line */
      if (!is_end_of_line(clean_line))
      {
        print_error(line_num, "Extraneous text after instruction operands");
        error_found = TRUE;
        continue;
      }
      
      /* Encoding the command into first_word */
      first_word |= (inst->opcode << SHIFT_OPCODE);
      first_word |= (inst->funct << SHIFT_FUNCT);
      first_word |= (src_mode << SHIFT_SOURCE);
      first_word |= (dest_mode);
      
      /* Enter the first word into the code image table */
      /* Because a word is 12 bits, the 4 unnecessary bits are used to calculate A, R, E. */
      /* The command name is always of type A. */
      code_image[IC] = first_word | (ARE_A << ARE_SHIFT); 
      
      /* If we passed the tests, then if there are two operands */
      if (num_operands == TWO_OPERANDS)
      { 
        /* We will examine the addressing method of the source operand. */
        if (src_mode == IMMEDIATE_ADDRESS)
        {
          /* If it is an immediate address, the first operand is encoded into the image code table, and the 12th bit is also turned on, to indicate that it is a type A command. */
          code_image[IC + NEXT_INDEX] = (unsigned short)(atoi(oper1 + SECOND_INDEX) & MASK_FFF) | (ARE_A << ARE_SHIFT);
        }
        
        /* If it is a registered address */
        else if (src_mode == REGISTERED_ADDRESS)
        {
          if (is_register(oper1))
          {
            reg_num1 = oper1[SECOND_INDEX] - '0';
          
            /* If it is a register address, the first operand is encoded into the image code table, and the 12th bit is also turned on, to indicate that it is a type A command. */
            code_image[IC + NEXT_INDEX] = (unsigned short)(MASK_1 << reg_num1) | (ARE_A << ARE_SHIFT);
          }
        }
        
        /* If this is a direct address */
        else
        { 
          /* We can only know on the second pass, so for now we'll enter 0, and on the second pass we'll complete it. */
          code_image[IC + NEXT_INDEX] = ZERO_CODING;
        }
      }
      
      /* Now we will deal with the target operand */
      if (num_operands >= ONE_OPERANDS)
      {
        dest_offset = (num_operands == TWO_OPERANDS) ? TWO_OPERANDS : ONE_OPERANDS;
        
        /* If the destination operand is an immediate address */
        if (dest_mode == IMMEDIATE_ADDRESS)
        {
          /* If it is an immediate address, the operand is encoded into the image code table, and the 12th bit is also turned on, to indicate that it is a type A command. */
          code_image[IC + dest_offset] = (unsigned short)(atoi(oper2 + SECOND_INDEX) & MASK_FFF) | (ARE_A << ARE_SHIFT);
        }
        
        /* If it is a registered address */
        else if (dest_mode == REGISTERED_ADDRESS)
        { 
          if (is_register(oper2)) 
          {
            reg_num2 = oper2[SECOND_INDEX] - '0';
          
            /* If it is a register address, the operand is encoded into the image code table, and the 12th bit is also turned on, to indicate that it is a type A command. */
            code_image[IC + dest_offset] = (unsigned short)(MASK_1 << reg_num2) | (ARE_A << ARE_SHIFT);
          }
        }
        
         /* If this is a direct address */
        else
        {
          code_image[IC + dest_offset] = ZERO_CODING;
        }
      }
      /* Advance the code image counter */
      IC += L;
    }
  }
  
  /* If no errors were detected */
  if (!error_found)
  {
    SymbolNode *curr = *symbol_head;
    
    /* Adding the IC to all data because the initial IC starts at 100 */
    while (curr != NULL)
    {
      if (curr->type == S_DATA)
      {
        curr->address += (IC);
      }
      curr = curr->next;
    }
  }
  /* Updating the final IC and the final DC */
  *final_IC = IC;
  *final_DC = DC;
  
  /* Returns true if no errors were detected. */
  return !error_found;
  
}
