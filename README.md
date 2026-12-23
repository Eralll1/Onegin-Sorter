# Onegin sorter
This project is aimed to bring more order to the good old Pushkin's poem "Eugeon Onegin"
Do not take this seriously, made purely for educational purposes

## Compilation

You can compile it with 
> gcc main.c str_sort.c -o main

## Usage

Program takes relative / absolute path of a text file and prints the resualt into the stdout.
> main -i input_file.txt

Output consists of 2 shuffled copies of the poem and an unshuffled one.
The fisrt is marked with "$SORTED"
The second is marked with "$REVERSED"
The last one is marked with "$BORING"

The first one is sorted from left ot right in alphabetical order ignoring punctiation using quicksort algorith.
The second one is sorted from rigth to left

### Exit codes:

0 - program worked without errors
1 - file was not provided
2 - program could not parse the file

## How works

To save memory and time after reading the whole file it makes an array of pointers to start and end of lines sorting them instead of text itself.
Code utilizes both buildin qsort and my implementation with the same input and output format.
It also uses my naive implementation of swap (though it is practically useless).
Command line argumnets are parsed via getopt


## Code organization

file str_sort.c contains method for sorting array of strings
file main.c does the main logic of program: handling input and output

Main logic is wraped in parsedFile struct (it is a container for pointers to dynamic allocated memory)
Code in main.c is nicely organized using prototypes
Functions in main.c work with a pointer to a parsedFile witch has "state" field that denotes how successful function was
All string related functions are separated into its own functions
