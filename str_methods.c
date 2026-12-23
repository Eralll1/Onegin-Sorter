#include "str_methods.h"

static void swap(void* first, void* second, size_t size);
static int is_good(char letter);

// it was size_t but it is implementation based, so char* is better
#define SHIFTED(type, offset, pointer) ((type *)((char *)pointer + offset))

#define SWAP(type, ind, var1, var2, buf_p) \
    *SHIFTED(type, 0, buf_p)  = *SHIFTED(type, ind, var1); \
    *SHIFTED(type, ind, var1) = *SHIFTED(type, ind, var2); \
    *SHIFTED(type, ind, var2) = *SHIFTED(type, 0, buf_p) \




// expects a "good" align
static void swap(void* first, void* second, size_t size){

    int64_t buffer = 0;
    size_t buf_p = (size_t)&buffer;

    size_t ind = 0;

    while (size - ind >= sizeof(int64_t)){
        SWAP(int64_t, ind, first, second, buf_p);
        ind += sizeof(int64_t);
    }

    if (size - ind >= sizeof(int32_t)){
        SWAP(int32_t, ind, first, second, buf_p);
        ind += sizeof(int32_t);
    }

    if (size - ind >= sizeof(int16_t)){
        SWAP(int16_t, ind, first, second, buf_p);
        ind += sizeof(int16_t);
    }

    if (size - ind >= sizeof(int8_t)){
        SWAP(int8_t, ind, first, second, buf_p);
        ind += sizeof(int8_t);
    }
    
}

static int is_good(char letter){
    return (letter == '\0') || ('z' >= letter && letter >= 'a') || ('Z' >= letter && letter >= 'A');
}

size_t count_symb(char* str, char symb) {
    size_t amount = 0;
    for (size_t ind = 0; str[ind] != '\0'; ind++)
        if (str[ind] == symb)
            amount++;
    return amount;
}

void repl_symb(char* str, size_t length, char old, char new_) {
    for (size_t ind = 0; ind < length; ind++)
        if(str[ind] == old)
            str[ind] = new_;
}


int str_compar(const void* first_, const void* second_){

    char* first  = ((struct String*)first_) ->ptr_start;
    char* second = ((struct String*)second_)->ptr_start;

    size_t first_ind = 0;
    size_t second_ind = 0;

    while (1) {
        if (is_good(first[first_ind])) {
            while (!is_good(second[second_ind])){
                second_ind++;
            }
            if (first[first_ind] < second[second_ind])
                return -1;
            if (first[first_ind] > second[second_ind])
                return 1;
            if (first[first_ind] == second[second_ind] && first[first_ind] == '\0')
                return 0;

            second_ind++;
        }
        first_ind++;
    }
}

int str_compar_rev(const void* first_, const void* second_){

    char* first  = ((struct String*)first_) ->ptr_end;
    char* second = ((struct String*)second_)->ptr_end;

    size_t first_ind, second_ind;
    first_ind = second_ind = 0;

    while (1) {
        if (is_good(first[first_ind])) {
            while (!is_good(second[second_ind])){
                second_ind--;
            }
            if (first[first_ind] < second[second_ind])
                return -1;
            if (first[first_ind] > second[second_ind])
                return 1;
            if (first[first_ind] == second[second_ind] && first[first_ind] == '\0')
                return 0;

            second_ind--;
        }
        first_ind--;
    }
}


void* partition(void* base, size_t nmemb, size_t size, __compar_fn_t comp){
    void *left = NULL;
    void *right = NULL;
    void *chosen = NULL;

    left = base;
    right = SHIFTED(void, size*(nmemb-1), base);
    chosen = right;
    right = SHIFTED(void, -size, right);

    for (; left < right; left = SHIFTED(void, size, left)) {

        // char* DEB_left = *(char**)left;              //debug thing
        // char* DEB_chosen = *(char**)chosen;
        // char* DEB_right = *(char**)right;

        if (comp(left, chosen) > 0) {
            while (left != right){
                if (comp(right, chosen) < 0) {
                    swap(left, right, size);
                    break;
                }
                right = SHIFTED(void, -size, right); // continue the search
            }
        }
    }
    if (comp(chosen, right) < 0) {
        swap(chosen, right, size);
        return right;
    }
    return chosen;

}

void m_qsort(void* base, size_t nmemb, size_t size, __compar_fn_t compar){

    void *second = NULL;
    void *middle = NULL;

    switch (nmemb) {
        case 2:
            second = SHIFTED(void, size, base);
            if (compar(base, second) > 0){
                swap(base, second, size);
            }
            // no break here as we can leave
        case 1:
            return;
    }

    middle = partition(base, nmemb, size, compar);

    size_t length_left = ((size_t)middle-(size_t)base)/size;
    size_t lenght_right = nmemb - length_left;

    if (length_left > 1){
        m_qsort(base, length_left, size, compar);
    }

    if (lenght_right > 1){
        m_qsort(middle, lenght_right, size, compar); // the middle is included here
    }
}
