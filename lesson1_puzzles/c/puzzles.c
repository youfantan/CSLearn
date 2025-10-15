/* NOT FINISHED YET! */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define REPEAT_TIMES 30;
#define STRINGS_INITIAL_SIZE 8;
#define TRUE 1
#define FALSE 0
typedef uint8_t BOOL;


BOOL execute_once(char* word);

typedef struct strings {
    char** ptr;
    uint32_t* lengths;
    uint32_t size;
    uint32_t current;
    BOOL(*add)(struct strings* str, const char* string, uint32_t size);
    BOOL(*get)(struct strings* str, uint32_t index, char** string, uint32_t* size);
} strings_t;

BOOL strings_add(struct strings* str, const char* string, uint32_t size) {
    ++str->current;
    if (str->current > str->size) {

    }
}

BOOL strings_get(struct strings* str, uint32_t index, char** string, uint32_t* size) {

}

strings_t make_strings() {
    strings_t strs;
    strs.size = STRINGS_INITIAL_SIZE;
    strs.current = 0;
    strs.add = strings_add;
    strs.get = strings_get;
    strs.ptr = (char**)malloc(sizeof(char*) * strs.size);
    strs.lengths = (uint32_t*)malloc(sizeof(uint32_t) * strs.size);
    return strs;
}

int main(int argc, char** argv) {
    printf("Demo - Puzzles - Comprehensive Investigation to C/C++\n");
    FILE* input_file = fopen("puzzles.txt", "rb+");
    strings_t puzzles;
}