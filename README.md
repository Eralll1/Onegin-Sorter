# Onegin sorter
This project is aimed to bring more order to the good old Pushkin's poem "Eugeon Onegin".
Do not take this seriously.

## Compilation

You can compile it with 

```bash
gcc main.c str_sort.c -o main
```

## Usage

Program takes a path to a text file and prints the resualt into the stdout.

```bash
main -i input_file.txt
```

Output consists of 2 shuffled copies of the poem and an unshuffled one.<br>
The fisrt is marked with "$SORTED"<br>
The second is marked with "$REVERSED"<br>
The last one is marked with "$BORING"

The first one is sorted from left ot right in alphabetical order ignoring punctiation using quicksort algorith.
The second one is sorted from rigth to left

### Exit codes:
| Code | Meaning |
|---|---|
| 0 | program worked without errors |
| 1 | file was not provided |  
| 2 | program could not parse the file |

## How works

To save memory and time after reading the whole file it makes an array of pointers to start and end of lines sorting them instead of text itself.
Code utilizes both buildin qsort and my implementation with the same input and output format.
It also uses my naive implementation of swap (though it is practically useless).
Command line argumnets are parsed via getopt


## Code organization

- [str_methods.c](str_methods.c) contains methods for sorting array of strings<br>
- [main.c](main.c) does the main logic of program: handling input and output.

Main logic is wraped in `parsedFile` struct (it is a container for pointers to dynamically allocated memory)

Code in [main.c](main.c) is nicely organized using prototypes<br>
Functions in main.c work with a pointer to a parsedFile witch has "state" field that denotes how successful function was<br>
All string related functions are broken down to its core components separeted to their own functions
