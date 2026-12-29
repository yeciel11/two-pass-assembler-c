# Two-Pass Assembler (ANSI C)

A modular, multi-file **two-pass assembler** implemented in **ANSI C (C90)** as part of the *Systems Programming Lab* course (20465) at The Open University of Israel.

The program processes custom assembly source files (`.as`), expands macros, translates instructions and directives into machine code across two passes, validates input for errors, and generates the corresponding output files.

## Features

- **Pre-assembler (Macro Expansion):** Reads `.as` source files, expands macro definitions, and outputs a preprocessed `.am` file.
- **First Pass:** Parses labels, instructions, and directives, builds the symbol table, validates syntax, tracks instruction and data counters, and prepares initial encoding.
- **Second Pass:** Resolves symbol addresses, handles entry (`.entry`) and external (`.extern`) references, and produces the final output files.
- **Error Handling:** Detects and reports syntax, semantic, and file-handling errors with clear context, continuing safely when processing multiple input files.
- **Memory Management:** Uses dynamic memory allocation with structured cleanup between files and at exit.
- **Modular Structure:** Organized into separate source (`.c`) and header (`.h`) files compiled via a `Makefile`.

## Output Files

For each valid input file (`<name>.as`), the assembler generates:

| Extension | Description |
| :--- | :--- |
| `.am` | Preprocessed source file after macro expansion |
| `.ob` | Encoded object file containing machine instructions and data |
| `.ent` | List of `.entry` symbols and their resolved addresses (created if entries exist) |
| `.ext` | List of `.extern` symbol references and their addresses (created if externals exist) |

## Requirements

- Linux environment (developed and tested on Ubuntu)
- `gcc` compiler (ANSI C90 compliant)
- `make`

## Build & Usage

1. Compile the project:
   ```bash
   make
   ```

2. Run the assembler on one or more source files (omit the `.as` extension):
   ```bash
   ./assembler file1 file2
   ```

3. Remove build artifacts:
   ```bash
   make clean
   ```

## Notes

Developed strictly in ANSI C90 for educational purposes as part of academic coursework.

## Author

Yechiel Eisenbach
