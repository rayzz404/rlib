#pragma once

#include "../include/word.h"
#include "../include/word_pos.h"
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

                if (string == NULL) return NULL;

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

                                        if (temp_string == NULL) break;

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

                        unsigned long word_id = 0;

                        do {

                                // quit the inner loop if there's no matching string

                                if (word_id == words_count)
                                {
                                        words[word_id].string = string;
                                        words[word_id].repeats = 1;

                                        words_count++;

                                        if (words_count == words_size)
                                        {
                                                words_size *= 2;

                                                struct Word* temp_words = realloc(words, sizeof(struct Word) * words_size);

                                                if (temp_words == NULL) break;

                                                words = temp_words;
                                        }

                                        break;
                                }

                                unsigned long cur_char = 0;

                                // compare the strings

                                do {
                                        if (words[word_id].string[cur_char] == string[cur_char] && words[word_id].string[cur_char] != '\0')
                                                cur_char++;
                                        else
                                                break;
                                }
                                while (1);

                                // string has been found. quit the outer loops

                                if (words[word_id].string[cur_char] == string[cur_char])
                                {
                                        words[word_id].repeats++;
                                        goto skip_loop;
                                }

                                // or continue if it's not

                                word_id++;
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

//does the same thing as chars_pos but for ascii strings instead of separate characters and return the pointer to struct WordPos

struct WordPos* words_pos(const char* input)
{
        unsigned long words_size = 2;

        struct WordPos* words = malloc(sizeof(struct WordPos) * words_size);

        if (words == NULL)
        {
                free(words);
                return NULL;
        }

        unsigned long words_count = 0, input_id = 0;

        do {
                unsigned long string_size = 2;

                char* string = malloc(string_size);

                if (string == NULL) return NULL;

                unsigned long char_count = 0, start_id = input_id;

                do {
                        if ((input[input_id] >= 'A' && input[input_id] <= 'Z') || (input[input_id] >= 'a' && input[input_id] <= 'z'))
                        {
                                string[char_count] = input[input_id];

                                char_count++;

                                if (char_count == string_size)
                                {
                                        string_size *= 2;

                                        char* temp_string = realloc(string, string_size);

                                        if (temp_string == NULL) break;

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

                        unsigned long word_id = 0;

                        do {

                                // quit the inner loop if there's no matching string

                                if (word_id == words_count)
                                {
                                        words[word_id].string = string;
                                        words[word_id].repeats = 1;

                                        words[word_id].position = malloc(sizeof(unsigned long) * 2);

                                        words[word_id].pos_count = 0;

                                        words[word_id].position[0] = start_id;

                                        words[word_id].pos_count++;

                                        words_count++;

                                        if (words_count == words_size)
                                        {
                                                words_size *= 2;

                                                struct WordPos* temp_words = realloc(words, sizeof(struct WordPos) * words_size);

                                                if (temp_words == NULL) break;

                                                words = temp_words;
                                        }

                                        break;
                                }

                                unsigned long cur_char = 0;

                                // compare the strings

                                do {
                                        if (words[word_id].string[cur_char] == string[cur_char] && words[word_id].string[cur_char] != '\0')
                                                cur_char++;
                                        else
                                                break;
                                }
                                while (1);

                                // string has been found. quit the outer loops

                                if (words[word_id].string[cur_char] == string[cur_char])
                                {
                                        words[word_id].repeats++;

                                        if (words[word_id].pos_count % 2 == 0)
                                        {
                                                unsigned long* tmp_pos = realloc(words[word_id].position, sizeof(unsigned long) * words[word_id].pos_count * 2);

                                                if (tmp_pos == NULL) goto skip_loop;

                                                words[word_id].position = tmp_pos;
                                        }

                                        words[word_id].position[words[word_id].pos_count] = input_id;

                                        words[word_id].pos_count++;

                                        goto skip_loop;
                                }

                                // or continue if it's not

                                word_id++;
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
        unsigned long word_id = 0;

        do {
                if ((*words)[word_id].string == NULL) break;

                free((*words)[word_id].string);
                (*words)[word_id].string = NULL;

                word_id++;
        }
        while (1);

        free(*words);
        *words = NULL;
}

void free_words_pos(struct WordPos* words[])
{
        unsigned long word_id = 0;

        do {
                if ((*words)[word_id].string == NULL) break;

                free((*words)[word_id].string);
                (*words)[word_id].string = NULL;

                free((*words)[word_id].position);
                (*words)[word_id].position = NULL;

                word_id++;
        }
        while (1);

        free(*words);
        *words = NULL;
}
