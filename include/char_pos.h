#pragma once

//same as Char but with position

#include "char.h"

struct CharPos
{       
        unsigned long* position, pos_count;
        char ch;
};
