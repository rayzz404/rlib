 #pragma once

/*
 * same as in word.h but with position
 *
 * do not confuse it with custom structure that just stores string
 */

struct WordPos
{
        unsigned long repeats, *position, pos_count;
        char* string;
};

