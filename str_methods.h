#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct String{
    char* ptr_start;
    char* ptr_end;
} String;


int str_compar(const void* first_, const void* second_);
int str_compar_rev(const void* first_, const void* second_);

void* partition(void* base, size_t nmemb, size_t size, __compar_fn_t compar);
void m_qsort(void* base, size_t nmemb, size_t size, __compar_fn_t compar);

void repl_symb(char* str, size_t length, char old, char new_);
size_t count_symb(char* str, char symb);