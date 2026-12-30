#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// several functions to work with strings
//
// there's like not too many functions but i think
// I'll add some more in future

//get the length of the string
//
//str_len like function

unsigned long str_len(const char* string)
{
	unsigned long len = 0;

	do
	{
		if (string[len] == '\0') break;

		len++;
	}
	while (1);

	return len;
}

//function that prints all characters seperately 
//through a new lines

void print_chars_nl(const char* string)
{
	unsigned long i = 0;

	do
	{
		if (string[i] == '\0') break;

		putchar(string[i]);

		putchar('\n');

		i++;
	}
	while (1);
}

//get the position of character in string

unsigned long char_pos(const char* string, const char ch)
{
	unsigned long i = 0;

	do
	{
		if (string[i] == '\0') break;

		if (string[i] == ch) return i;

		i++;
	}
	while (1);

	return i;
}

//same but via versa

char get_ch(const char* string, unsigned long pos)
{
	unsigned long i = 0;

	do
	{
		if (string[i] == '\0') break;

		if (i == pos) return string[i];

		i++;
	}
	while (1);

	return string[i];
}

//combines two strings or more into a single string

char* comb_strings(const char* strings[], const unsigned long count)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long main_id = 0, strings_id = 0, char_id = 0;

        do {
                if (strings[strings_id][char_id] == '\0')
                {
                        strings_id++;

                        if (strings_id == count) break;

                        char_id = 0;
                }

                main_string[main_id] = strings[strings_id][char_id];

                main_id++;

                if (main_id == main_size)
                {
                        main_size *= 2;

                        char* tmp_string = realloc(main_string, main_size);

                        if (tmp_string == NULL) return main_string;

                        main_string = tmp_string;
                }

                char_id++;
        }
        while (1);

        main_string[main_id] = '\0';

        return main_string;
}

// this combines only two strings instead of array and count

char* comb_strings_two(const char* string1, const char* string2)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long main_id = 0;

        char* cur_string = (char*)string1;

        do {

                if (*cur_string == '\0')
                {
                        // we're comparing if the cur_string has same address as string1

                        if (cur_string == string1 + main_id)
                                cur_string = (char*)string2;
                        else
                                break;
                }

                main_string[main_id] = *cur_string;

                cur_string++;

                main_id++;

                if (main_id == main_size)
                {
                        main_size *= 2;

                        char* tmp_string = realloc(main_string, main_size);

                        if (tmp_string == NULL) return main_string;

                        main_string = tmp_string;
                }
        }
        while (1);

        main_string[main_id] = '\0';

        return main_string;
}

// cuts string from start to end. uses id for every character.

char* trim_string(const char* input, const unsigned long start, const unsigned long end)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long input_id = start;

        do {
                if (input_id == end) break;

                main_string[input_id - start] = input[input_id];

                input_id++;

                if (input_id - start == main_size)
                {
                        main_size *= 2;

                        char* temp_string = realloc(main_string, main_size);

                        if (temp_string == NULL) return main_string;

                        main_string = temp_string;
                }
        }
        while (1);

        main_string[input_id - start] = '\0';

        return main_string;
}

// same thing but with lines
//
// you should use start as start character, not start line

char* string_lines(const char* input, const unsigned long start_char, const unsigned long end_line)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long input_id = start_char, lines = 0;

        do {
                if (input[input_id] == '\0')
                        break;
                else if (input[input_id] == '\n')
                {
                        lines++;
                        if (lines == end_line) break;
                }

                main_string[input_id - start_char] = input[input_id];

                input_id++;

                if (input_id - start_char == main_size)
                {
                        main_size *= 2;

                        char* tmp_string = realloc(main_string, main_size);

                        if (tmp_string == NULL) return main_string;

                        main_string = tmp_string;
                }
        }
        while (1);

        main_string[input_id - start_char] = '\0';

        return main_string;
}

/*
 * this will do the same thing but it uses start as start line and not a start character
 *
 * the last two parameters basically tells which line to which line need to trim
 *
 * i didn't come up with better name so it justs string_lines2
 */

char* string_lines2(const char* input, const unsigned long start_line, const unsigned long end_line)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long input_id = 0, main_id = 0, lines = 0, line_len = 0;

        do {
                if (input[input_id] == '\0')
                        break;
                else if (input[input_id] == '\n')
                {
                        lines++;
                        if (lines == end_line) break;

                        do {
                                if (line_len == 0) break;

                                main_string[main_id] = input[input_id - line_len];

                                main_id++;

                                if (main_id == main_size)
                                {
                                        main_size *= 2;

                                        char* temp_string = realloc(main_string, main_size);

                                        if (temp_string == NULL) return main_string;

                                        main_string = temp_string;
                                }

                                line_len--;
                        }
                        while (1);
                }
                else
                        line_len++;

                input_id++;
        }
        while (1);

        main_string[main_id] = '\0';

        return main_string;
}

/*
 * cuts string by keyword
 *
 * it basically checks the words in the input string if all the characters in it match the keyword
 *
 * if they're same we just skip a part when the keyword starts and ends
 *
 * if not then we assign all the previous characters to the main_string
 *
 * if size of the word is less than keyword or the string is over than we have to quit the loop
 *
 * the result will be like cur_string("abc bc", "bc") -> "abc "
 *
 * but it doesn't work like cur_string("xbc", "bc") -> "xbc"
 */

char* cut_string(const char* content, const char* keyword)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long main_id = 0, content_id = 0;

        do {
                if (content[content_id] == '\0') break;

                unsigned long keyword_id = 0;

                do {
                        if (keyword[keyword_id] == '\0')
                        {
                                if (content[content_id + keyword_id] == '\0') goto cut_end;

                                main_string[main_id] = content[content_id + keyword_id];

                                main_id++;

                                if (main_id == main_size)
                                {
                                        main_size *= 2;

                                        char* tmp_string = realloc(main_string, main_size);

                                        if (tmp_string == NULL) return main_string;

                                        main_string = tmp_string;
                                }

                                break;
                        }

                        if (keyword[keyword_id] == content[content_id + keyword_id])
                                keyword_id++;
                        else
                        {
                                unsigned long end = content_id + keyword_id;

                                do {
                                        if (content_id == end) break;

                                        main_string[main_id] = content[content_id];

                                        content_id++;
                                        main_id++;

                                        if (main_id == main_size)
                                        {
                                                main_size *= 2;

                                                char* tmp_string = realloc(main_string, main_size);

                                                if (tmp_string == NULL) return main_string;

                                                main_string = tmp_string;
                                        }
                                }
                                while (1);

                                main_string[main_id] = content[content_id];

                                main_id++;

                                if (main_id == main_size)
                                {
                                        main_size *= 2;

                                        char* tmp_string = realloc(main_string, main_size);

                                        if (tmp_string == NULL) return main_string;

                                        main_string = tmp_string;
                                }

                                keyword_id = 0;

                                break;
                        }
                }
                while (1);

                content_id += keyword_id + 1;
        }
        while (1);

cut_end:

        main_string[main_id] = '\0';

        return main_string;
}

// this does just the same as the next function
// but instead it checks if content char != keyword char
// so the effect is different
//
// will work like remove_string("name is ivan", "name") -> "is iva"
// or something like this because the strings have with same character

char* remove_string(const char* content, char* keyword)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long main_id = 0, content_id = 0, keyword_id = 0;

        do {
                if (keyword[keyword_id] == '\0') keyword_id = 0;

                if (content[content_id] == '\0') break;

                if (content[content_id] != keyword[keyword_id])
                {
                        keyword_id = 0;

                        main_string[main_id] = content[content_id];

                        main_id++;

                        if (main_id == main_size)
                        {
                                main_size *= 2;

                                char* tmp_string = realloc(main_string, main_size);

                                if (tmp_string == NULL) return main_string;

                                main_string = tmp_string;
                        }
                }
                else
                        keyword_id++;

                content_id++;
        }
        while (1);

        main_string[main_id] = '\0';

        return main_string;
}

/*
 * keyword_only finds all characters in a string that match characters in keyword and combines it to a single string
 *
 * we're only checking if the characters match and reset keyword_id if we have read the whole keyword
 */

char* keyword_only(const char* content, const char* keyword)
{
        unsigned long main_size = 2;

        char* main_string = malloc(main_size);

        if (main_string == NULL) return NULL;

        unsigned long main_id = 0, content_id = 0, keyword_id = 0;

        do {
                if (keyword[keyword_id] == '\0') keyword_id = 0;

                if (content[content_id] == '\0') break;

                if (content[content_id] == keyword[keyword_id])
                {
                        main_string[main_id] = keyword[keyword_id];

                        main_id++;

                        if (main_id == main_size)
                        {
                                main_size *= 2;

                                char* tmp_string = realloc(main_string, main_size);

                                if (tmp_string == NULL) return main_string;

                                main_string = tmp_string;
                        }

                        keyword_id++;
                }

                content_id++;
        }
        while (1);

        main_string[main_id] = '\0';

        return main_string;
}

/*
 * reverse the string
 *
 * it uses additional pointers as start and end of array and XOR instead of additional variable (this is just works by it's logic)
 *
 * so we swap each start and end with XOR until there's no space between them two or the start is bigger
 *
 * you can see the full explanation here -> https://stackoverflow.com/a/784538
 *
 * this works only with dynamic pointers and changes the original string
 */

char* reverse_string(char* string, const unsigned long len)
{
        char* start = string;

        char* end = (string + len) - 1;

        do {
                if (start >= end) break;

                *start ^= *end;
                *end ^= *start;
                *start ^= *end;

                start++;

                end--;
        }
        while (1);

        return string;
}

// this is the same function as previous but it copies string instead of changing it directly
// and because of that it can be used for a static strings

char* reverse_string_copy(char* string, const unsigned long len)
{
        char* copy = malloc(len + 1);

        memcpy(copy, string, len);

        char* start = copy;

        char* end = (copy + len) - 1;

        do {
                if (start >= end) break;

                *start ^= *end;
                *end ^= *start;
                *start ^= *end;

                start++;

                end--;
        }
        while (1);

        copy[len] = '\0';

        return copy;
}

// replace substring in string by id
//
// this will work only if both have same length

void repl_string(char* string[], unsigned long repl_id, const char* replace)
{
        unsigned long string_id = 0;

        do {
                if ((*string)[string_id] == '\0') break;

                if (string_id == repl_id)
                {
                        unsigned long repl_cur_id = 0;

                        do {
                                if ((*string)[string_id + repl_cur_id] == '\0' || replace[repl_cur_id] == '\0') break;

                                (*string)[string_id + repl_cur_id] = replace[repl_cur_id];

                                repl_cur_id++;
                        }
                        while (1);

                        return;
                }

                string_id++;
        }
        while (1);
}

/*
 * functions to recognize if string contains integer or ascii
 *
 * they simply use loop and return the position of seeking
 */

unsigned long contains_integer(const char* string, unsigned long len)
{
        unsigned long string_id = 0;

        do {
                if (string_id == len) return string_id;

                if (string[string_id] >= '0' && string[string_id] <= '9') return string_id;

                string_id++;
        }
        while (1);
}

unsigned long contains_ascii(const char* string, unsigned long len)
{
        unsigned long string_id = 0;

        do {
                if (string_id == len) return string_id;

                if ((string[string_id] >= 'A' && string[string_id] <= 'Z') || (string[string_id] >= 'a' && string[string_id] <= 'z')) return string_id;

                string_id++;
        }
        while (1);
}

// same for '\0'

unsigned long contains_integer_null(const char* string)
{
        unsigned long string_id = 0;

        do {
                if (string[string_id] == '\0') return string_id;

                if (string[string_id] >= '0' && string[string_id] <= '9') return string_id;

                string_id++;
        }
        while (1);
}

unsigned long contains_ascii_null(const char* string)
{
        unsigned long string_id = 0;

        do {
                if (string[string_id] == '\0') return string_id;

                if ((string[string_id] >= 'A' && string[string_id] <= 'Z') || (string[string_id] >= 'a' && string[string_id] <= 'z')) return string_id;

                string_id++;
        }
        while (1);
}

/*
 * functions to recognize if string is an integer or ascii
 *
 * returns the position of seeking, not boolean value
 */

unsigned long string_integer(const char* string, unsigned long len)
{
        unsigned long string_id = 0;

        do {
                if (string_id == len) return string_id;

                if (string[string_id] < '0' || string[string_id] > '9') return string_id;

                string_id++;
        }
        while (1);
}

unsigned long string_ascii(const char* string, unsigned long len)
{
        unsigned long string_id = 0;

        do {
                if (string_id == len) return string_id;

                if (string[string_id] < 'A' || (string[string_id] > 'Z' && string[string_id] < 'a') || string[string_id] > 'z') return string_id;

                string_id++;
        }
        while (1);
}

// same for '\0'

unsigned long string_integer_null(const char* string)
{
        unsigned long string_id = 0;

        do {
                if (string[string_id] == '\0') return string_id;

                if (string[string_id] < '0' || string[string_id] > '9') return string_id;

                string_id++;
        }
        while (1);
}

unsigned long string_ascii_null(const char* string)
{
        unsigned long string_id = 0;

        do {
                if (string[string_id] == '\0') return string_id;

                if (string[string_id] < 'A' || (string[string_id] > 'Z' && string[string_id] < 'a') || string[string_id] > 'z') return string_id;

                string_id++;
        }
        while (1);
}
