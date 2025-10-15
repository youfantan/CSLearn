#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define REPEAT_TIMES 30
#define STRINGS_INITIAL_SIZE 8
#define TRUE 1
#define FALSE 0
typedef uint8_t BOOL;

BOOL execute_once(const char* word);
uint32_t random_gen(uint32_t min, uint32_t max);

typedef struct strings {
    char** ptr;
    uint32_t* lengths;
    uint32_t size;
    uint32_t current;
    BOOL (*add)(struct strings* str, const char* string, uint32_t size);
    BOOL (*get)(struct strings* str, uint32_t index, char** string, uint32_t* size);
    void (*close)(struct strings* str);
} strings_t;

BOOL strings_add(struct strings* str, const char* string, uint32_t length) {
    if (str->current >= str->size) {
        uint32_t new_size = str->size * 2;
        char** nptr = realloc(str->ptr, sizeof(char*) * new_size);
        if (nptr == NULL) return FALSE;
        str->ptr = nptr;
        uint32_t* nlengths = realloc(str->lengths, sizeof(uint32_t) * new_size);
        if (nlengths == NULL) return FALSE;
        str->lengths = nlengths;
        str->size = new_size;
    }
    char* nstr = malloc(length + 1);
    memcpy(nstr, string, length);
    nstr[length] = '\0';
    str->ptr[str->current] = nstr;
    str->lengths[str->current] = length;
    ++str->current;
    return TRUE;
}

BOOL strings_get(struct strings* str, uint32_t index, char** string, uint32_t* size) {
    if (index >= str->current) return FALSE;
    *string = str->ptr[index];
    *size = str->lengths[index];
    return TRUE;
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

void strings_close(struct strings* str) {
    for (int i = 0; i < str->size; ++i) {
        free(str->ptr[i]);
    }
    free(str->ptr);
    free(str->lengths);
}

int main(int argc, char** argv) {
    printf("Demo - Puzzles - Comprehensive Investigation to C/C++\n");
    FILE* input_file = fopen("puzzles.txt", "r");
    strings_t puzzles = make_strings();
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), input_file)) {
        size_t len = strlen(buffer);
        if (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
            buffer[len - 1] = '\0';
            --len;
        }
        if (len > 0)
            puzzles.add(&puzzles, buffer, len);
    }
    fclose(input_file);
    srand((unsigned int)time(NULL));
    uint32_t score = 0;
    if (argc == 2 && strcmp(argv[1], "advanced") == 0) {
        for (int i = 0; i < REPEAT_TIMES; ++i) {
            printf("Advanced Mode\n");
            uint32_t r = random_gen(0, puzzles.current - 1);
            char* word;
            uint32_t size;
            puzzles.get(&puzzles, r, &word, &size);

            if (execute_once(word)) {
                printf("\033[32mright\033[37m\n");
                ++score;
            } else {
                printf("\033[31mwrong\033[37m\n");
                printf("\033[31m%s\033[37m\n", word);
            }

            if (score == 10) {
                printf("You win!\n");
                printf("Times: %d\n", i + 1);
                return 0;
            }
        }

        printf("You loss.\n");
        printf("Score: %u\n", score);
        return 0;
    }

    uint32_t r = random_gen(0, puzzles.current - 1);
    char* word;
    uint32_t size;
    puzzles.get(&puzzles, r, &word, &size);
    if (execute_once(word)) {
        printf("\033[32mright\033[37m\n");
        ++score;
    } else {
        printf("\033[31mwrong\033[37m\n");
        printf("\033[31m%s\033[37m\n", word);
    }

    return 0;
}

uint32_t random_gen(uint32_t min, uint32_t max) {
    return min + (rand() % (max - min + 1));
}

BOOL execute_once(const char* word) {
    uint32_t len = (uint32_t)strlen(word);
    uint32_t first_underline = random_gen(0, len - 1);
    uint32_t second_underline = random_gen(0, len - 1);
    char* generated = malloc(len + 1);
    strcpy(generated, word);
    generated[first_underline] = '_';
    generated[second_underline] = '_';
    printf("%s\n", generated);
    free(generated);
    char input[1024];
    if (!fgets(input, sizeof(input), stdin)) {
        return FALSE;
    }
    size_t inlen = strlen(input);
    if (inlen > 0 && (input[inlen - 1] == '\n' || input[inlen - 1] == '\r'))
        input[inlen - 1] = '\0';
    return strcmp(input, word) == 0 ? TRUE : FALSE;
}