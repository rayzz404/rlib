#pragma once

/*
 * same as in char.h but for strings
 *
 * do not confuse it with custom structure that just stores string
 */

struct Word
{
        unsigned long repeats;
        char* string;
};
