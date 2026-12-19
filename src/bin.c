#pragma once

#include "strings.c"
#include <stdlib.h>

// couple of functions to work with binary
//
// notice the bits are reversed by default and you should use reverse_string for such purpose

/*
 * this is the function to count the bits of unsigned integer without additional zeros
 *
 * we right-shifting the integer by 1 until it's 0 that is also equal to dividing by 2^1
 *
 * for example number 2 can be presented as 10 so we right-shift it by 1 two times and get 00
 *
 * if you need for signed one just cast it to unsigned because it works the same way
 */

unsigned long count_bits(unsigned long num)
{
        unsigned long bits = 0;

        do {
                if (num == 0) break;

                num >>= 1;

                bits++;
        }
        while (1);

        return bits;
}

/*
 * a function to convert unsigned decimal integer to binary as string
 *
 * you pass the result of previous function as first argument to allocate the string for our bits
 * and unsigned integer as second argument
 *
 * we use another pointer char* ch as 'current bit' of char* bits and assign it a value
 *
 * we check whether the current bit is 1 or 0 with an AND operator (this is just works so. bit logic.)
 *
 * then we right-shift the integer until it's 0 as we did in the previous function
 *
 * you need to reverse string at first to get the correct result
 */

char* dec_to_bin(const unsigned long count, unsigned long num)
{
        char* bits = malloc(count + 1);

        // you need to pass count as length not count + 1

        if (bits == NULL) return NULL;

        char* ch = bits;

        do {
                if (num == 0) break;

                if ((num & 1) != 0)
                        *ch = '1';

                else
                        *ch = '0';

                num >>= 1;

                ch++;
        }
        while (1);

        *ch = '\0';

        return bits;
}

// this fills integer with zeros if it's not a multiple of 8

char* fill_bin(const char* string, unsigned long count)
{
        char zero_add = 0;

        do {
                if (count >= 8 && count % 8 == 0) break;

                count++;

                zero_add++;
        }
        while (1);

        char* new_string = malloc(count + 1 + zero_add);

        if (new_string == NULL) return new_string;

        unsigned long new_id = 0;

        do {
                if (zero_add == 0)
                {
                        unsigned long string_id = 0;

                        do {
                                if (string[string_id] == '\0') break;

                                new_string[new_id + string_id] = string[string_id];

                                string_id++;
                        }
                        while (1);

                        break;
                }

                new_string[new_id] = '0';

                zero_add--;

                new_id++;
        }
        while (1);

        new_string[count + zero_add] = '\0';

        return new_string;
}
