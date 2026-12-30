#pragma once

#include <stdio.h>
#include <stdlib.h>

//custom mem_cpy

// that one only copies orig from start to end instead of everything like the original memcpy does
//(the copy should be allocated dynamically)

void* mem_cpy_from(void* copy, const void* orig, unsigned long start, unsigned long end)
{
        char* copy_str = copy;

        const char* orig_str = orig;

        do {
                if (start == end) break;

                copy_str[start] = orig_str[start];

                start++;
        }
        while (1);

        return copy_str;
}

//simple function that just copies
//static string

char* mem_cpy(char* copy, const char* original, unsigned long len)
{
	unsigned long i = 0;

	do
	{
		if (i == len) break;

		copy[i] = original[i];

		i++;
	}
	while (1);

	copy[i] = '\0';

	return copy;
}

//same for '\0'

char* mem_cpy_null(char* copy, const char* original)
{
	unsigned long i = 0;

	do
	{
		if (original[i] == '\0') break;

		copy[i] = original[i];

		i++;
	}
	while (1);

	copy[i] = '\0';

	return copy;
}
