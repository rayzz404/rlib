#pragma once

#include "unistd.h"
#include <stdlib.h>

#include <string.h>

/*
 * this function prints all variants of string by given length and alphabet
 *
 * it uses memcpy to copy last string then gets the next characters recursive way
 *
 * this needs to pass ready-made string as first input parameter like this:
 * char* string = "aaa\0";
 * string_id = 0;
 * len = 3;
 * start_char = 'a';
 * end_char 'z' + 1 because we need to print it to 'z'
 */

void print_str_variants(const char* main_string, unsigned long string_id, unsigned long len, char start_char, char end_char)
{
        if (string_id == len) return;

        char* string = malloc(len);

        if (string == NULL)
        {
                free(string);
                return;
        }

        string = memcpy(string, main_string, len);

        char ch = start_char;

        do {
                if (ch == end_char) break;

                string[string_id] = ch;

                if (string_id == 0 || ch != start_char) write(1, string, len);

		char* newline = "\n";

		write(1, newline, 1);
			
                print_str_variants(string, string_id + 1, len, start_char, end_char);

                ch++;
        }
        while (1);

        free(string);
}
