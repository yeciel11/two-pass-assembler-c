assembler: parser.o utils.o tables.o symbol_table.o macro_table.o pre_assembler.o first_pass.o second_pass.o output_generator.o assembler.o
	gcc -ansi -pedantic -Wall parser.o utils.o tables.o symbol_table.o macro_table.o pre_assembler.o first_pass.o second_pass.o output_generator.o assembler.o -o assembler

assembler.o: assembler.c globals.h utils.h symbol_table.h pre_assembler.h first_pass.h second_pass.h output_generator.h
	gcc -ansi -pedantic -Wall -c assembler.c -o assembler.o
	
parser.o: parser.c parser.h globals.h utils.h tables.h
	gcc -ansi -pedantic -Wall -c parser.c -o parser.o

utils.o: utils.c utils.h globals.h tables.h
	gcc -ansi -pedantic -Wall -c utils.c -o utils.o	
	
tables.o: tables.c tables.h globals.h
	gcc -ansi -pedantic -Wall -c tables.c -o tables.o
	
symbol_table.o: symbol_table.c symbol_table.h globals.h
	gcc -ansi -pedantic -Wall -c symbol_table.c -o symbol_table.o
	
macro_table.o: macro_table.c macro_table.h globals.h
	gcc -ansi -pedantic -Wall -c macro_table.c -o macro_table.o
	
pre_assembler.o: pre_assembler.c pre_assembler.h globals.h utils.h parser.h macro_table.h tables.h
	gcc -ansi -pedantic -Wall -c pre_assembler.c -o pre_assembler.o
	
first_pass.o: first_pass.c first_pass.h globals.h utils.h parser.h symbol_table.h tables.h
	gcc -ansi -pedantic -Wall -c first_pass.c -o first_pass.o
	
second_pass.o: second_pass.c second_pass.h globals.h utils.h parser.h symbol_table.h tables.h
	gcc -ansi -pedantic -Wall -c second_pass.c -o second_pass.o
	
output_generator.o: output_generator.c output_generator.h globals.h utils.h symbol_table.h
	gcc -ansi -pedantic -Wall -c output_generator.c -o output_generator.o
	
clean:
	rm -f *.o assembler	
