#pragma once

#include "../include/word.h"
#include <stdlib.h>

//does the same thing as count_chars but for ascii strings instead of separate characters and return the pointer to struct Word

struct Word* count_words(const char* input)
{
        unsigned long words_size = 2;

        struct Word* words = malloc(sizeof(struct Word) * words_size);

        if (words == NULL)
        {
                free(words);
                return NULL;
        }

        unsigned long words_count = 0, input_id = 0;

        do {
                unsigned long string_size = 2;

                char* string = malloc(string_size);

                if (string == NULL)
                {
                        free(string);
                        return NULL;
                }

                unsigned long char_count = 0;

                do {
                        if ((input[input_id] >= 'A' && input[input_id] <= 'Z') || (input[input_id] >= 'a' && input[input_id] <= 'z'))
                        {
                                string[char_count] = input[input_id];

                                char_count++;

                                if (char_count == string_size)
                                {
                                        string_size *= 2;

                                        char* temp_string = realloc(string, string_size);

                                        if (temp_string == NULL)
                                        {
                                                free(temp_string);
                                                return NULL;
                                        }

                                        string = temp_string;
                                }

                                input_id++;
                        }
                        else
                                break;
                }
                while (1);

                if (char_count != 0)
                {
                        string[char_count] = '\0';

                        unsigned long cur_word = 0;

                        do {
                                if (cur_word == words_count)
                                {
                                        words[cur_word].string = string;
                                        words[cur_word].repeats = 1;

                                        words_count++;

                                        if (words_count == words_size)
                                        {
                                                words_size *= 2;

                                                struct Word* temp_words = realloc(words, sizeof(struct Word) * words_size);

                                                if (temp_words == NULL)
                                                {
                                                        free(temp_words);
                                                        return NULL;
                                                }

                                                words = temp_words;
                                        }

                                        break;
                                }

                                unsigned long cur_char = 0;

				//compare strings

                                do {
                                        if (words[cur_word].string[cur_char] == string[cur_char] && words[cur_word].string[cur_char] != '\0')
                                                cur_char++;
                                        else
                                                break;
                                }
                                while (1);

                                if (words[cur_word].string[cur_char] == string[cur_char])
                                {
                                        words[cur_word].repeats++;
                                        goto skip_loop;
                                }

                                cur_word++;
                        }
                        while (1);
                }
                else
                {
                skip_loop:

                        free(string);
                }

                if (input[input_id] == '\0')
                {
                        words[words_count].string = NULL;
                        break;
                }

                input_id++;
        }
        while (1);

        return words;
}

void free_words(struct Word* words[])
{
        unsigned long words_id = 0;

        do {
                if ((*words)[words_id].string == NULL) break;

                free((*words)[words_id].string);

                (*words)[words_id].string = NULL;

                words_id++;
        }
        while (1);

        free(*words);
        *words = NULL;
}
