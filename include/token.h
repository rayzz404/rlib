#pragma once

#include "token_type.h"

/*
 * the Token structure for lexing
 *
 * has own token types so for your own programming language you must
 * make your own functions & structures and not use lex.h and parse.h
 *
 */

struct Token
{
        union {
                unsigned long num;
		double float_num;
                char* name;
        };

        enum TokenType type;
};
