#pragma once

// custom mem_cpy

// that one only copies orig from start to end instead of everything like the original memcpy does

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
