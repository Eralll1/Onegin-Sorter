#include <assert.h>

#include <getopt.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include "str_sort.h"


enum ExitCodes {
    EXIT_OK = 0,
    EXIT_NO_FILE = 1,
    EXIT_BAD_FILE = 2,
};

enum RetCodes {
    RET_OK = 0,
    RET_FAIL,
};

enum FileState {
    FILE_OK = 0,
    FILE_BAD_NAME,
    // FILE_BAD_CONTENT,
};

struct parsedFile {
    size_t text_length;
    size_t line_amount;
    char* text_shifted;
    char* text_real;
    int state;
    struct string* pointers;
};

// TODO 

// + README
// ++ enum exit codes (docs)

// ++ prototypes
// ++ move main to start (+ reordering)


// ++ merge read file and parse lines with return in struct
// ++ return codes instead of exceptions

// ++ getopt

// EXTRA

// ++ OOP
// ++ file separation



struct parsedFile parseFile(const char* filename);

void read_file(struct parsedFile* file, const char *filename);
void set_file_size(struct parsedFile* file, const char* filename);
void prepare_lines(struct parsedFile* file);

void set_both_pointers(struct parsedFile* file);
void set_st_pointers(struct parsedFile* file);
void set_end_pointers(struct parsedFile* file); 

void print_sorted(struct parsedFile* file);
void print_un_sorted(struct parsedFile* file);

void destroy_parsed_file(struct parsedFile* file);


int main(int argc, char** argv){

    // arguments 
    const char* input_file = NULL;
    int index = 0;
    int c = 0;

    while ((c = getopt(argc, argv, "i:")) != -1) {
        switch (c) {
            case 'i':
                input_file = optarg;
                break;
            default:
                printf("No input file provided\n");
                return EXIT_NO_FILE;
        }
    }

    struct parsedFile file = parseFile(input_file);

    // error handling
    switch (file.state) {
        case FILE_BAD_NAME:
        printf("file '%s' not found\n", input_file);
        return EXIT_BAD_FILE;
    }

    // free to switch qsort <-> m_qsort

    qsort(file.pointers, file.line_amount, sizeof(file.pointers[0]), &str_compar);
    printf("\n$SORTED\n\n");
    print_sorted(&file);

    qsort(file.pointers, file.line_amount, sizeof(file.pointers[0]), &str_compar_rev);
    printf("\n$REVERSED\n\n");
    print_sorted(&file);

    printf("\n$BORING\n\n");
    print_un_sorted(&file);

    destroy_parsed_file(&file);

}


struct parsedFile parseFile(const char* filename){
    struct parsedFile res = {};

    assert(filename != NULL);

    set_file_size(&res, filename);
    if (res.text_length == 0){
        res.state = FILE_BAD_NAME;
        return res;
    }

    read_file(&res, filename);
    prepare_lines(&res);
    set_both_pointers(&res);


    return res;
}

void destroy_parsed_file(struct parsedFile* file){
    free(file->text_real);
    free(file->pointers);
}

void set_file_size(struct parsedFile* file, const char* filename){

    struct stat st = {};

    // if filename is invalid the programm stops
    if (stat(filename, &st) != 0) {
        file->text_length = 0;
    }

    file->text_length = st.st_size;
}

void read_file(struct parsedFile* file, const char *filename){
    
    // add 2 for \0 at the start and at the beggining
    file->text_real = calloc(file->text_length + 2, sizeof(char));

    FILE* opened_file = fopen(filename, "rb"); // " as it requires char* as argument // fopen = open+buffer
    assert(opened_file != NULL); // file existence is checked
    size_t real_size = fread(
        file->text_real + 1,
        sizeof(char),
        file->text_length,
        opened_file
    );
    fclose(opened_file);

    if (real_size != file->text_length){
        printf("Fucking Windows user. Go fuck yourself\n");
        file->text_real = realloc(file->text_real, real_size + 2);  // add 2 for \0 at the start and at the beggining
    }

    file->text_real[real_size+1] = '\0'; // the final symbol is \0
    file->text_real[0] = '\0'; // the first symbol is \0

    file->text_shifted = file->text_real + 1;
    file->text_length = real_size;
}

void prepare_lines(struct parsedFile* file){

    file->line_amount = count_symb(file->text_shifted, '\n');
    file->line_amount++; // line_amount is 1 more than amount of \n

    repl_symb(
        file->text_shifted,
        file->text_length,
        '\n',
        '\0'
    );

}

void set_both_pointers(struct parsedFile* file) {

    file->pointers = calloc(file->line_amount, sizeof(struct string));
    set_st_pointers(file);
    set_end_pointers(file);
}

void set_st_pointers(struct parsedFile* file) {

    char * cur_ptr = file->text_shifted; // pointer we will put
    size_t cur_ind = 0; // index to where we will put

    for (size_t ind = 0; ind <= file->text_length; ind++){
        if (file->text_shifted[ind] == '\0'){
            file->pointers[cur_ind].ptr_start = cur_ptr;
            cur_ptr = &file->text_shifted[ind] + 1;
            cur_ind++;
        }
    }
}

void set_end_pointers(struct parsedFile* file) {
    assert(file->pointers[0].ptr_start != NULL);

    for (size_t ind = 0; ind < file->line_amount - 1; ind++) {
        // pointer to the end is 2 chars to the left from the next pointer
        file->pointers[ind].ptr_end = file->pointers[ind+1].ptr_start - 2; 
    }

    size_t length_of_the_last = (
        file->text_length 
        -(size_t)file->pointers[file->line_amount-1].ptr_start
        +(size_t)file->pointers[0].ptr_start
    );

    char* the_last_pointer = file->pointers[file->line_amount-1].ptr_start + length_of_the_last -1;
    file->pointers[file->line_amount-1].ptr_end = the_last_pointer;
}


void print_sorted(struct parsedFile* file){
    for (size_t ind = 0; ind < file->line_amount; ind++) {
        printf("%s\n", file->pointers[ind].ptr_start);
    }
}

void print_un_sorted(struct parsedFile* file){
    size_t lines_left = file->line_amount;
    char symb = '\0';
    for (size_t ind = 0; lines_left != 0; ind++) {
        symb = file->text_shifted[ind];
        if (symb == '\0') {
            putc('\n', stdout);
            lines_left--;
        } else {
            putc(symb, stdout);
        }
    }
}
