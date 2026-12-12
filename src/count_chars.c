#pragma once

#include "../include/char.h"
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

        if (chars == NULL)
        {
                free(chars);
                return NULL;
        }

        unsigned long char_count = 0, input_id = 0;

        do {
                if (input[input_id] == '\0') break;

                unsigned long char_id = 0;

                do {
                        if (char_id == char_count) break;

                        if (chars[char_id].ch == input[input_id])
                        {
                                chars[char_id].repeats++;
                                goto end;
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

                        if (temp_chars == NULL)
                        {
                                free(temp_chars);
                                return NULL;
                        }

                        chars = temp_chars;
                }

        end:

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
