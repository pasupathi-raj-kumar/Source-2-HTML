# Source-2-HTML

A C program that converts a C source file into a **syntax-highlighted HTML** file using a Finite State Machine (FSM) based parser.

## Features

- Parses C source code character-by-character using a state machine
- Detects and colour-highlights:
  - **Data-type keywords** (`int`, `char`, `float`, `struct`, etc.)
  - **Control-flow keywords** (`if`, `else`, `for`, `while`, `return`, etc.)
  - **Identifiers / user-defined names**
  - **Preprocessor directives** (`#include`, `#define`, etc.)
  - **Standard & user header files** (`<stdio.h>`, `"myfile.h"`)
  - **String literals** (`"hello"`)
  - **Numeric constants** (`0`, `42`, `255`)
  - **Character literals** (`'a'`, `'\n'`)
  - **Single-line comments** (`// ...`)
  - **Multi-line comments** (`/* ... */`)
- Generates a valid **HTML5** output file linked to an external `styles.css`
- Validates command-line arguments including `.html` extension enforcement
- Safely handles EOF and malformed input (unterminated strings, comments, directives)
- Properly escapes HTML special characters (`<`, `>`, `&`) in output

## Project Structure

```
source-to-html/
├── s2html_main.c     — Entry point, argument validation, file I/O
├── s2html_event.c    — FSM parser: tokenises C source, fires events
├── s2html_event.h    — Event enum (pevent_e) and struct (pevent_t)
├── s2html_conv.c     — Converts events to HTML span-tagged output
├── s2html_conv.h     — Function prototypes
├── styles.css        — CSS colour classes for syntax highlighting
└── prompt.txt        — AI evaluation prompt for automated grading
```

## Build

```bash
gcc s2html_main.c s2html_event.c s2html_conv.c -o a.out
```

## Usage

```bash
# With a custom output file name (must end in .html)
./a.out <source_file.c> <output_file.html>

# Without output name → creates default.html
./a.out <source_file.c>
```

### Examples

```bash
./a.out main.c output.html       # Converts main.c → output.html
./a.out main.c                    # Converts main.c → default.html
./a.out main.c out.txt            # Error: output must have .html extension
```

### Error Codes

| Code | Meaning |
|------|---------|
| 0 | Success |
| 1 | No arguments provided |
| 2 | Input file could not be opened |
| 3 | Output file could not be created |
| 4 | Output file name does not end with `.html` |

## Output

Open the generated `.html` file in any browser. The syntax-highlighted output uses colours defined in `styles.css`:

| Element | Colour |
|---------|--------|
| Data-type keywords | Blue |
| Control-flow keywords | Burlywood |
| Identifiers | Pink |
| Comments | Green |
| Preprocessor directives | Grey |
| Header files & strings | Brown |
| Numeric constants | Dark green |
| Character literals | Firebrick |

## License

MIT
