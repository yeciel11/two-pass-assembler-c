/**
The file performs validation checks on the input lines
A function that checks the length of the line
A function that skips white space
A function that extracts a word from the line
A function that checks if a reserved word is used incorrectly
A function that checks if we have reached the end of the line
A function that checks that a label name is valid
A function that checks the parameters in the ".data" line
A function that checks the data in the ".string" line 
A function that checks the lines of two operands
A function that checks the lines of one operand
A function that checks if a line contains the word mcro
A function that checks if a line contains the word mcroend
**/

#include "parser.h"

/* The function returns the length of the line. */
/* The function accepts as input a pointer to the beginning of the line. */
/* The function returns true if the character \n is not present and the number of characters is equal to the maximum number of characters. */
boolean check_len_line(const char *line)
{
  if (strchr(line, '\n') == NULL && strlen(line) == MAX_LINE_LENGTH - LAST_CHAR)
  {
    return TRUE;
  }
  return FALSE;
}

/* The function skips white space characters. */
/* The function receives a pointer to a point in the line. */
/* The function returns a pointer to the first character that is not a white space character. */
char *skip_white(const char *line)
{
  while(*line == ' ' || *line == '\t')
  {
    line++;
  }
  return (char *) line;
}

/* This function inserts the first word pointed to by the variable line into the character array word. */
/* The function receives as input a pointer to the line array and a pointer to the beginning of the word array. */
/* The function inserts one word into the word array from the line array and returns a pointer to the next word in the line. */
char *get_word(char *line, char *word)
{
  int i = 0;
  
  line = skip_white(line);
  
  if (*line == '\0' || *line == '\n' || *line == '\r')
  {
    word[i] = '\0';
    return line;
  }
  
  if (*line == ',')
  {
    word[FIRST_INDEX] = ',';
    word[SECOND_INDEX] = '\0';
    line++;
    return line;
  }
  
  /* get pointer for the next word in the line */
  while (*line != '\n' && *line != '\r' && *line != ' ' && *line != '\t' && *line != '\0' && *line != ',')
  {
    word[i] = *line;
    i++;
    line++;
  }
  word[i] = '\0';
  
  return line; /* return pointer for the rest of the line when we stop */
  
}

/* This function checks whether the name is a reserved name. */
/* The function accepts as input a pointer to a name. */
/* The function returns true if the name is a reserved name. */
boolean is_reserved_name(const char *name)
{
  /* Checking whether it is a register name, command, directives */
  if (get_instruction(name) != NULL || is_register(name) || is_directive(name) ||
      strcmp(name, "mcro") == EQUAL || strcmp(name, "mcroend") == EQUAL) 
  {
    return TRUE;
  }
  return FALSE;
}


/* The function checks that we have reached the end of the line and that there are no more non-white space characters. */
/* The function accepts as input a pointer to a row */
/* The function returns true. There are no more characters that are not white. */
boolean is_end_of_line(char *line)
{
  line = skip_white(line);
  
  if (*line == '\n' || *line == '\0' || *line == '\r')
  {
    return TRUE;
  }
  return FALSE;
}

/* The function checks that the label name is valid. */
/* The function receives as input a pointer to the name of the label. */
/* The function returns true if the name is valid. */
boolean is_valid_label_name(const char *name)
{
  int i;
  
  /* If there are no characters or the name is longer than 31 characters */
  if (name == NULL || strlen(name) == EQUAL || strlen(name) >= MAX_LABEL_LENGTH)
  {
    return FALSE;
  }
  
  /* If the name does not begin with an alphabetic letter */
  if (!isalpha(name[FIRST_INDEX]))
  {
    return FALSE;
  }
  
  /* If the remaining characters starting from the second index are not letters or numbers */
  for (i = SECOND_INDEX; name[i] != '\0'; i++)
  {
    if (!isalnum(name[i]))
    {
      return FALSE;
    }
  }
  
  /* If it is a reserved name */
  if (is_reserved_name(name))
  {
    return FALSE;
  }
  
  /* If we passed all the tests, it's a valid name. */
  return TRUE;
}

/* The function checks that only integers and commas appear after .data and inserts the numbers into the data array. */
/* The function receives as input a pointer to a row of .data, the data set, a pointer to the counter of the data set, and the row number. */
/* The function returns true if the row is valid, and inserts the numbers into the data array. */
boolean data_directive(char *line, unsigned short data_image[], int *DC, int line_num)
{
  char word[MAX_LINE_LENGTH];
  boolean is_comma = FALSE;
  boolean found_num = FALSE;
  int value;
  
  line = skip_white(line);
  
  if (is_end_of_line(line))
  {
    print_error(line_num, "Missing parameters for .data directive");
    return FALSE;
  }
  
  /* Until we reach the end of the line */
  while (!is_end_of_line(line))
  {
    line = get_word(line, word);
    
    if (is_comma)
    {
      if (strcmp(word, ",") != EQUAL)
      {
        print_error(line_num, "Missing comma between numbers");
        return FALSE;
      }
      is_comma = FALSE;
    }
    else 
    {
      if (strcmp(word, ",") == EQUAL)
      {
        print_error(line_num, "Illegal comma(multiple consecutive commas or leading comma)");
        return FALSE;
      }
       /* If a non-integer character is entered */
      if (!is_valid_int(word))
      {
        print_error(line_num, "Invalid integer parameter");
        return FALSE;
      }
      
      value = atoi(word);
      
      /* If the number entered is too large for our memory array or too small */
      if (value > MAX_INT_VALUE || value < MIN_INT_VALUE)
      {
        print_error(line_num, "Integer value is out of 12-bit range");
        return FALSE;
      }
      
      data_image[*DC] = (unsigned short)(value & MASK_FFF);
      (*DC)++;
      
      found_num = TRUE;
      is_comma = TRUE;
    }
  }
  
  if (is_comma == FALSE && found_num == TRUE)
  {
    print_error(line_num, "Extraneous comma at the end of .data directive");
    return FALSE;
  }
  
  return TRUE;
  
}

/* The function checks that the string entered in the line .string is valid. */
/* The function receives as input a pointer to a row of .data, the data set, a pointer to the counter of the data set, and the row number. */
/* The function returns true if the string is valid. */
boolean string_directive(char *line,unsigned short data_image[], int *DC, int line_num)
{
  char *p = skip_white(line);
  
  /* must start with " */ 
  if (*p != '"')
  {
    print_error(line_num, "String must start with double quotes");
    return FALSE;
  }
  
  p++;
  
  while (*p != '"' && *p != '\0' && *p != '\n')
  {
    data_image[*DC] = (unsigned short)(*p);
    (*DC)++;
    p++;
  }
  
  /* must end with " */
  if (*p != '"')
  {
    print_error(line_num, "Missing closing double quotes in string");
    return FALSE;
  }
  
  data_image[*DC] = '\0';
  (*DC)++;
  p++;
  
  if(!is_end_of_line(p))
  {
    print_error(line_num, "Extraneous text after string");
    return FALSE;
  }
  
  return TRUE;
  
}

/* This function checks the operands for correctness and that there is a comma between them and no additional characters after them. */
/* The function accepts as input a pointer to the first operand, a pointer to a comma, a pointer to the second operand, a pointer to the next operand, and the line number. */
/* The function returns true if the pattern of the operands is true. */
boolean check_line_two_operands(char * oper1, char * word, char * oper2, char *clean_line, int line_num)
{
  
  if (oper1[FIRST_INDEX] == '\0') 
  {
    print_error(line_num, "Missing operands");
    return FALSE;
  }
  
  if (strcmp(oper1, ",") == EQUAL) 
  {
    print_error(line_num, "Illegal comma before first operand");
    return FALSE;
  }
  
  /* check the name of the operand 1 */
  if (!isalpha(oper1[FIRST_INDEX]) 
      && !(oper1[FIRST_INDEX] == '#' && is_valid_int(oper1 + NEXT_INDEX)) 
      && !(oper1[FIRST_INDEX] == '%' && isalpha(oper1[SECOND_INDEX]))
      && !is_register(oper1))
  {
    print_error(line_num, "The operand source name is invalid");
    return FALSE;
  }
  
  if (word[FIRST_INDEX] == '\0')
  {
    print_error(line_num, "Missing operands");
    return FALSE;
  }
  
  if (strcmp(word , ",") == EQUAL && oper2[FIRST_INDEX] == '\0')
  {
    print_error(line_num, "Missing operands");
    return FALSE;
  }
  
  if (strcmp(word , ",") == EQUAL  && strcmp(oper2 , ",") == EQUAL )
  {
      print_error(line_num, "Illegal comma(multiple consecutive commas or leading comma)");
      return FALSE;
  }
  
  if (strcmp(word , ",") == EQUAL
      && !isalpha(oper2[FIRST_INDEX]) 
      && !(oper2[FIRST_INDEX] == '#' && is_valid_int(oper2 + NEXT_INDEX)) 
      && !(oper1[FIRST_INDEX] == '%' && isalpha(oper1[SECOND_INDEX]))
      && !is_register(oper2))
  {
    print_error(line_num, "The operand destination name is invalid");
    return FALSE;
  }
  
  /* check that we have comma  */
  if (isalpha(word[FIRST_INDEX]) 
      || (word[FIRST_INDEX] == '#' && is_valid_int(word + NEXT_INDEX))   
      || is_register(word))
  {
    print_error(line_num, "Missing comma");
    return FALSE;
  }
  
  if (strcmp(word , ",") != EQUAL 
      && (isalpha(oper2[FIRST_INDEX]) || (oper2[FIRST_INDEX] == '#' && is_valid_int(oper2 + NEXT_INDEX)) 
      || is_register(oper2)))
  {
    print_error(line_num, "Missing comma");
    return FALSE;
  }
  
  if (strcmp(word , ",") != EQUAL 
      && !isalpha(oper2[FIRST_INDEX]) 
      && !(oper2[FIRST_INDEX] == '#' && is_valid_int(oper2 + NEXT_INDEX)) 
      && !is_register(oper2))
  {
    print_error(line_num, "Missing operands");
    return FALSE;
  }

  if (strcmp(word , ",") == EQUAL 
     && (isalpha(oper2[FIRST_INDEX]) || (oper2[FIRST_INDEX] == '#' && is_valid_int(oper2 + NEXT_INDEX)) 
     ||  is_register(oper2)) 
     && !is_end_of_line(clean_line))
  {
    print_error(line_num, "Extraneous text after operands");
    return FALSE;
  }
  /* if the line is good */
  return TRUE;
}

/* This function checks the lines that should have only one operand and that the line is correct in terms of its format. */
/* The function receives as input a single operand pointer to the next operand and the line number. */
/* The function returns true if the line format is standard. */
boolean check_line_one_operand(char * oper2, char *clean_line, int line_num)
{
  if (oper2[FIRST_INDEX] == '\0') 
  {
    print_error(line_num, "Missing operands");
    return FALSE;
  }
  
  if (strcmp(oper2, ",") == EQUAL) 
  {
    print_error(line_num, "Illegal comma before first operand");
    return FALSE;
  }
  
  /* check the name of the operand destination  */
  if (!isalpha(oper2[FIRST_INDEX]) 
      && !(oper2[FIRST_INDEX] == '#' && is_valid_int(oper2 + NEXT_INDEX)) 
      && !(oper2[FIRST_INDEX] == '%' && isalpha(oper2[SECOND_INDEX]))
      && !is_register(oper2))
  {
    print_error(line_num, "The operand destination name is invalid");
    return FALSE;
  }
  
  return TRUE;
}

/* This function checks if the word mcro is present in the line. */
/* The function receives a pointer to the beginning of the line. */
/* The function returns true if the word mcro is in the line */
boolean is_mcro_in_line(char *line)
{
  char temp_line[MAX_LINE_LENGTH];
  char word[MAX_LINE_LENGTH];
  char *ptr;
  char *next_ptr;

  if (line == NULL) 
  {
    return FALSE;
  }
  
  /* Copy the line to keep the original pointer at the beginning */
  strcpy(temp_line, line); 
  ptr = skip_white(temp_line);

  
  /* Run along the line until you find the word mcro */
  while (ptr != NULL && !is_end_of_line(ptr))
  {
    next_ptr = get_word(ptr, word);
    
    if (strcmp(word, "mcro") == EQUAL)
    {
      return TRUE;
    }
    
    
    if (next_ptr == NULL || next_ptr == ptr)
    {
        break;
    }
    ptr = next_ptr;
  }
  return FALSE;
}

/* This function checks if the word mcroend is present in the line. */
/* The function receives a pointer to the beginning of the line. */
/* The function returns true if the word mcroend is in the line */
boolean is_mcroend_in_line(char *line)
{
  char temp_line[MAX_LINE_LENGTH];
  char word[MAX_LINE_LENGTH];
  char *ptr;
  char *next_ptr;

  if (line == NULL) 
  {
    return FALSE;
  }
  
  /* Copy the line to keep the original pointer at the beginning */
  strcpy(temp_line, line); 
  ptr = skip_white(temp_line);

  /* Run along the line until you find the word mcroend */
  while (ptr != NULL && !is_end_of_line(ptr))
  {
    next_ptr = get_word(ptr, word);
    
    if (strcmp(word, "mcroend") == EQUAL)
    {
      return TRUE;
    }
    
    if (next_ptr == NULL || next_ptr == ptr)
    {
        break;
    }
    ptr = next_ptr;
  }
  return FALSE;
}
