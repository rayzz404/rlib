#pragma once

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

// couple of functions to work with binary

// works only with big endian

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
 * a function to convert unsigned integer to bits as string
 *
 * you pass the result of previous function as first argument to allocate the string for our bits
 * and unsigned integer as second argument
 *
 * we use another pointer char* ch as 'current bit' of char* bits and assign it a value
 *
 * we check whether the current bit is 1 or 0 with an AND operator (this is just works so. bit logic.)
 *
 * then we right-shift the integer until it's 0 as we did in the previous function
 */

char* num_to_bits(const unsigned long count, unsigned long num)
{
        char* bits = malloc(count + 1);

        if (bits == NULL)
        {
                free(bits);
                return NULL;
        }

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

// same function but we fill integer with zeros if it's not a multiple of 8

char* num_to_bits_full(unsigned long count, unsigned long num)
{
        char zeros_add = 0;

        do {
                if (count >= 8 && count % 8 == 0) break;

                count++;

                zeros_add++;
        }
        while (1);

        char* bits = malloc(count + 1);

        if (bits == NULL)
        {
                free(bits);
                return NULL;
        }

        char* ch = bits;

        do {
                if (num == 0) break;

                if (num & 1)
                        *ch = '1';
                else
                        *ch = '0';

                num >>= 1;

                ch++;
        }
        while (1);

        do {
                if (zeros_add == 0) break;

                *ch = '0';

                ch++;

                zeros_add--;
        }
        while (1);

        *ch = '\0';

        return bits;
}

/*
 * a function to print binary file
 *
 * we use open syscall to get the file descriptor of a file and lseek to get the position at eof
 *
 * so we get the size of the file and start reading it from start with a read syscall
 *
 * we read it to buffer char* content and close the file descriptor
 *
 * we use num_to_bits_full function to convert every single byte to a bunch of another bits and print it
 *
 * only works with posix os
 */

void print_bin(const char* file_name, int flag, int mod)
{
        int fd = open(file_name, flag, mod);

        unsigned long byte_count = lseek(fd, 0LU, SEEK_END);

        lseek(fd, 0LU, SEEK_SET);

        char* content = malloc(byte_count);

        if (content == NULL)
        {
                free(content);
                return;
        }

        read(fd, content, byte_count);

        close(fd);

        unsigned long byte_id = 0;

        do {
                char* bits = num_to_bits_full(count_bits(content[byte_id]), (unsigned char)content[byte_id]);

                if (bits == NULL)
                {
                        free(bits);
                        goto end;
                }

                if (*bits != '\0')
                {
                        printf("%s", bits);

                        putchar(' ');
                }

                free(bits);

                byte_id++;

                if (byte_id == byte_count) break;

                if (byte_id >= 8 && byte_id % 8 == 0) putchar('\n');
        }
        while (1);

end:

        free(content);
}
