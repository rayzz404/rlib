#pragma once

//same as Char but with position

#include "char.h"

struct CharPos
{       
        unsigned long repeats, *position, pos_count;
        char ch;
};
