#pragma once

#include "../include/char.h"
#include "../include/char_pos.h"
#include <stdlib.h>

/*
 * a function to count the characters in string
 *
 * checks if character exists in array and gets the new one if not or increments a count of repeats if does
 */

struct Char* count_chars(const char* input)
{
        unsigned long chars_size = 2;

        struct Char* chars = malloc(sizeof(struct Char) * chars_size);

        if (chars == NULL) return chars;

        unsigned long char_count = 0, input_id = 0;

        do {
                if (input[input_id] == '\0') break;

                unsigned long char_id = 0;

                do {
                        if (char_id == char_count) break;

                        if (chars[char_id].ch == input[input_id])
                        {
                                chars[char_id].repeats++;
                                goto inc_char;
                        }

                        char_id++;
                }
                while (1);

                chars[char_count].ch = input[input_id];
                chars[char_count].repeats = 1;

                char_count++;

                if (char_count == chars_size)
                {
                        chars_size *= 2;

                        struct Char* temp_chars = realloc(chars, sizeof(struct Char) * chars_size);

                        if (temp_chars == NULL) break;

                        chars = temp_chars;
                }

        inc_char:

                input_id++;
        }
        while (1);

        chars[char_count].ch = '\0';

        return chars;
}

/*
 * a function to count the characters in string but with CharPos structure
 *
 * checks if character exists in array and gets the new one if not or increments a count of repeats if does
 */

struct CharPos* chars_pos(const char* input)
{
        unsigned long chars_size = 2;

        struct CharPos* chars = malloc(sizeof(struct CharPos) * chars_size);

        if (chars == NULL) return chars;

        unsigned long char_count = 0, input_id = 0;

        do {
                if (input[input_id] == '\0') break;

                unsigned long char_id = 0;

                do {
                        if (char_id == char_count) break;

                        if (chars[char_id].ch == input[input_id])
                        {
                                chars[char_id].repeats++;

                                if (chars[char_id].pos_count % 2 == 0)
                                {
                                        unsigned long* temp_pos = realloc(chars[char_id].position, sizeof(unsigned long) * chars[char_id].pos_count * 2);

                                        if (temp_pos == NULL) goto inc_char_pos;

                                        chars[char_id].position = temp_pos;
                                }

                                chars[char_id].position[chars[char_id].pos_count] = input_id;

                                chars[char_id].pos_count++;

                                goto inc_char_pos;
                        }

                        char_id++;
                }
                while (1);

                chars[char_count].ch = input[input_id];
                chars[char_count].repeats = 1;
                chars[char_count].pos_count = 0;

                chars[char_count].position = malloc(sizeof(unsigned long) * 2);
                chars[char_count].position[0] = input_id;

                chars[char_count].pos_count++;

                char_count++;

                if (char_count == chars_size)
                {
                        chars_size *= 2;

                        struct CharPos* temp_chars = realloc(chars, sizeof(struct CharPos) * chars_size);

                        if (temp_chars == NULL) break;

                        chars = temp_chars;
                }

        inc_char_pos:

                input_id++;
        }
        while (1);

        chars[char_count].ch = '\0';

        return chars;
}


void free_chars(struct Char* chars[])
{
        free(*chars);
        *chars = NULL;
}

void free_chars_pos(struct CharPos* chars[])
{
        unsigned long char_id = 0;

        do {
                if ((*chars)[char_id].ch == '\0') break;

                free((*chars)[char_id].position);
                (*chars)[char_id].position = NULL;

                char_id++;
        }
        while (1);

        free(*chars);
        *chars = NULL;
}
