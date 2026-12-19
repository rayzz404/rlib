#pragma once

#include <stdlib.h>
#include <string.h>

// several functions to work with strings
//
// there's like not too many functions but i think
// I'll add some more in future

// combines two strings or more into a single string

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

/*
 * counts the number of tens of unsigned integer
 *
 * 1e1 = 10
 * 1e2 = 100 etc
 */

unsigned char unum_tens(unsigned long num)
{
        unsigned char tens = 0;

        if (num < 10)
                tens = 1;
        else if (num < 1e2)
                tens = 2;
        else if (num < 1e3)
                tens = 3;
        else if (num < 1e4)
                tens = 4;
        else if (num < 1e5)
                tens = 5;
        else if (num < 1e6)
                tens = 6;
        else if (num < 1e7)
                tens = 7;
        else if (num < 1e8)
                tens = 8;
        else if (num < 1e9)
                tens = 9;
        else if (num < 1e10)
                tens = 10;
        else if (num < 1e11)
                tens = 11;
        else if (num < 1e12)
                tens = 12;
        else if (num < 1e13)
                tens = 13;
        else if (num < 1e14)
                tens = 14;
        else if (num < 1e15)
                tens = 15;
        else if (num < 1e16)
                tens = 16;
        else if (num < 1e17)
                tens = 17;
        else if (num < 1e18)
                tens = 18;
        else if (num < 1e19)
                tens = 19;
        else
                tens = 20;

        return tens;
}

// same for negative integer

unsigned char neg_tens(long num)
{
        num = -num;

        return unum_tens((unsigned long)num);
}

// for general signed/unsigned number

unsigned char num_tens(long num)
{
        if (num < 0) num = -num;

        return unum_tens((unsigned long)num);
}

/*
 * converts unsigned integer into a string
 *
 * it uses previous function to recognize how long string should be
 *
 * mods by 10 and adds '0' to get the 'last digit' of integer until the integer is 0
 */

char* unum_to_string(unsigned long num, unsigned char tens)
{
        char* string = malloc(tens);

        if (string == NULL) return string;

        do {
                if (tens == 0) break;

                string[tens - 1] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

// same function but with null

char* unum_to_string_null(unsigned long num, unsigned char tens)
{
        char* string = malloc(tens + 1);

        if (string == NULL) return string;

        string[tens] = '\0';

        do {
                if (tens == 0) break;

                string[tens - 1] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

// same for negative integer but we convert it to positive and add '-' at the start of the string
//
// notice that length is tens + 1, not tens so for the loop this will be like
// for (int i = 0; i < tens + 1; i++) ...

char* neg_to_string(long num, unsigned char tens)
{
        num = -num;

        char* string = malloc(tens + 1);

        if (string == NULL) return string;

        string[0] = '-';

        do {
                if (tens == 0) break;

                string[tens] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

// same but with '\0'

char* neg_to_string_null(long num, unsigned char tens)
{
        num = -num;

        char* string = malloc(tens + 2);

        if (string == NULL) return string;

        string[tens + 1] = '\0';

        string[0] = '-';

        do {
                if (tens == 0) break;

                string[tens] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

/*
 * function to convert string into a float number
 *
 * it does almost same thing as I did in string_to_unum and string_to_neg but it looks for '.'
 * and divides number by the additional integer 'dot_num' that basically shows how long the string after '.'
 */

double string_to_ufloat(const char* string, unsigned long len)
{
        double float_num = 0;

        unsigned long string_id = 0;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string_id == len)
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {

                                if (string_id == len)
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same but for '\0'

double string_to_ufloat_null(const char* string)
{
        double float_num = 0;

        unsigned long string_id = 0;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0')
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {
                                if (string[string_id] == '\0')
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same function for negative

double string_to_nfloat(const char* string, unsigned long len)
{
        double float_num = 0;

        unsigned long string_id = 1;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string_id == len)
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {

                                if (string_id == len)
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same but for '\0'

double string_to_nfloat_null(const char* string)
{
        double float_num = 0;

        unsigned long string_id = 1;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0')
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {
                                if (string[string_id] == '\0')
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// still same function for both negative and positive

double string_to_float(const char* string, unsigned long len)
{
        double float_num = 0;

        unsigned long string_id = 0;

        if (string[string_id] == '-') string_id++;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string_id == len)
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {

                                if (string_id == len)
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same but for '\0'

double string_to_float_null(const char* string)
{
        double float_num = 0;

        unsigned long string_id = 0;

        if (string[string_id] == '-') string_id++;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0')
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {
                                if (string[string_id] == '\0')
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

/*
 * this function converts string into unsigned integer
 *
 * it just substracts '0' from each character of the string and multiplies the integer by 10
 *
 * works only with size
 */

unsigned long string_to_unum(const char* string, const char digit_count)
{
        unsigned long num = 0;

        char string_id = 0;

        do {
                num += string[string_id] - '0';

                string_id++;

                if (string_id == digit_count) break;

                num *= 10;
        }
        while (1);

        return num;
}

// same thing but for signed value

long string_to_neg(const char* string, const char count)
{
        long num = 0;

        char string_id = 1;

        do {
                num -= string[string_id] - '0';

                string_id++;

                if (string_id == count) break;

                num *= 10;
        }
        while (1);

        return num;
}

// same thing but it uses '\0' instead of size

unsigned long string_to_unum_null(const char* string)
{
        unsigned long num = 0;

        char string_id = 0;

        do {
                num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0') break;

                num *= 10;
        }
        while (1);

        return num;
}

// same as previous but for signed

long string_to_neg_null(const char* string)
{
        long num = 0;

        char string_id = 1;

        do {
                num -= string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0') break;

                num *= 10;
        }
        while (1);

        return num;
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
