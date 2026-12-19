#pragma once

#include "../include/token.h"
#include "strings.c"
#include <stdlib.h>

/*
 * the lexer for some pl i didn't release yet
 *
 * it looks if it's a string, number or anything and creates separate tokens from this
 *
 * doesn't use state machine or anything it just checks characters directly the simplest way
 * because I didn't figure out how to do it without making the function slower
 *
 * works only with ascii for now
 */

struct Token* lex(const char* input, const unsigned long len)
{
        unsigned long tokens_size = 2;

        struct Token* tokens = malloc(sizeof(struct Token) * tokens_size);

        if (tokens == NULL)
        {
                free(tokens);
                return NULL;
        }

        unsigned long input_id = 0, token_id = 0;

        do {
                if (input_id == len) break;

                if (input[input_id] <= ' ' || input[input_id] == 127)
                {
                        input_id++;
                        continue;
                }
                else if ((input[input_id] >= 'A' && input[input_id] <= 'Z') || (input[input_id] >= 'a' && input[input_id] <= 'z'))
                {
                        // read ascii and get the string

                        unsigned long string_size = 2;

                        char* string = malloc(string_size);

                        if (string != NULL)
                        {
                                unsigned long string_id = 0;

                                do {
                                        string[string_id] = input[input_id];

                                        string_id++;

                                        if (string_id == string_size)
                                        {
                                                string_size *= 2;

                                                char* temp_str = realloc(string, string_size);

                                                if (temp_str == NULL) break;

                                                string = temp_str;
                                        }

                                        input_id++;

                                        if (input[input_id] < '0' || (input[input_id] > '9' && input[input_id] < 'A') || (input[input_id] > 'Z' && input[input_id] < 'a') || input[input_id] > 'z') break;
                                }
                                while (1);

                                string[string_id] = '\0';

                                tokens[token_id].name = string;

                                tokens[token_id].type = VAR;
                        }
                        else
                                tokens[token_id].type = NUL;
                }
                else if (input[input_id] >= '0' && input[input_id] <= '9')
                {
                        // read the digits and convert string to an integer or float number

                        unsigned long string_size = 2;

                        char* string = malloc(string_size);

                        if (string != NULL)
                        {
                                unsigned long string_id = 0;

                                do {
                                        // optimization tip for future: this entire string check could be replaced
                                        // with something like goto but i don't do it cuz i don't know how properly

                                        string[string_id] = input[input_id];

                                        string_id++;

                                        if (string_id == string_size)
                                        {
                                                string_size *= 2;

                                                char* temp_str = realloc(string, string_size);

                                                if (temp_str == NULL) goto inc_token_id;

                                                string = temp_str;
                                        }

                                        input_id++;

                                        if (input[input_id] == '.')
                                        {
                                                do {
                                                        // this just repeats what we did before

                                                        string[string_id] = input[input_id];

                                                        string_id++;

                                                        if (string_id == string_size)
                                                        {
                                                                string_size *= 2;

                                                                char* temp_str = realloc(string, string_size);

                                                                if (temp_str == NULL) goto inc_token_id;

                                                                string = temp_str;
                                                        }

                                                        input_id++;

                                                        if (input[input_id] < '0' || input[input_id] > '9')
                                                        {
                                                                tokens[token_id].float_num = string_to_float(string, string_id);

                                                                free(string);

                                                                tokens[token_id].type = FLOAT;

                                                                goto inc_token_id;
                                                        }
                                                }
                                                while (1);
                                        }
                                        else if (input[input_id] < '0' || input[input_id] > '9')
                                        {
                                                tokens[token_id].num = string_to_unum(string, string_id);

                                                free(string);

                                                tokens[token_id].type = INT;

                                                break;
                                        }
                                }
                                while (1);
                        }
                        else
                                tokens[token_id].type = NUL;
                }
                else if (input[input_id] == '\'')
                {
                        // read this and get string literal

                        unsigned long string_size = 2;

                        char* string = malloc(string_size);

                        char is_end = 0;

                        if (string != NULL)
                        {
                                unsigned long string_id = 0;

                                do {
                                        input_id++;

                                        if (input_id == len)
                                        {
                                                is_end = 1;
                                                break;
                                        }

                                        if (input[input_id] == '\'') break;

                                        // some parts repeat here

                                        string[string_id] = input[input_id];

                                        string_id++;

                                        if (string_id == string_size)
                                        {
                                                string_size *= 2;

                                                char* temp_str = realloc(string, string_size);

                                                if (temp_str == NULL) break;

                                                string = temp_str;
                                        }
                                }
                                while (1);

                                string[string_id] = '\0';

                                tokens[token_id].name = string;

                                tokens[token_id].type = STR_LIT;

                                if (is_end == 1)
                                {
                                        // if this is the end of input we increase the token_id
                                        // as we do in the end of the loop and break it

                                        // this is could be replaced too

                                        token_id++;

                                        if (token_id == tokens_size)
                                        {
                                                tokens_size *= 2;

                                                struct Token* temp_tokens = realloc(tokens, sizeof(struct Token) * tokens_size);

                                                if (temp_tokens == NULL) break;

                                                tokens = temp_tokens;
                                        }

                                        break;
                                }
                        }
                        else
                                tokens[token_id].type = NUL;

                        goto inc_input_id;
                }
                else
                {
                        // in another case if this is some operator

                        if (input[input_id] >= '!' && input[input_id] <= '/')
                        {
                                if (input[input_id + 1] == input[input_id])
                                {
                                        if (input[input_id] == '+')
                                                tokens[token_id].type = INC;
                                        else if (input[input_id] == '-')
                                                tokens[token_id].type = DEC;
                                        else
                                        {
                                                tokens[token_id].type = input[input_id] - '!';
                                                goto inc_input_id;
                                        }
                                }
                                else if (input[input_id] == '!' && input[input_id + 1] == '=')
                                        tokens[token_id].type = NOT_EQ;
                                else
                                {
                                        tokens[token_id].type = input[input_id] - '!';
                                        goto inc_input_id;
                                }

                                input_id++;
                        }
                        else if (input[input_id] >= ':' && input[input_id] <= '@')
                        {
                                if (input[input_id + 1] == input[input_id])
                                {
                                        if (input[input_id] == '=')
                                                tokens[token_id].type = EQ;
                                        else if (input[input_id] == '<')
                                                tokens[token_id].type = LSHIFT;
                                        else if (input[input_id] == '>')
                                                tokens[token_id].type = RSHIFT;
                                        else
                                        {
                                                tokens[token_id].type = input[input_id] - ':' + COLON;
                                                goto inc_input_id;
                                        }
                                }
                                else if (input[input_id + 1] == '=')
                                {
                                        if (input[input_id] == '<')
                                                tokens[token_id].type = LESS_EQ;
                                        else if (input[input_id] == '>')
                                                tokens[token_id].type = GREATER_EQ;
                                        else
                                        {
                                                tokens[token_id].type = input[input_id] - ':' + COLON;
                                                goto inc_input_id;
                                        }
                                }
                                else
                                {
                                        tokens[token_id].type = input[input_id] - ':' + COLON;
                                        goto inc_input_id;
                                }

                                input_id++;
                        }
                        else if (input[input_id] >= '[' && input[input_id] <= '`')
                                tokens[token_id].type = input[input_id] - '[' + LBRACKET_SQUARE;
                        else if (input[input_id] >= '{' && input[input_id] <= '~')
                                tokens[token_id].type = input[input_id] - '{' + LBRACE;

                inc_input_id:

                        input_id++;
                }

        inc_token_id:

                token_id++;

                // realloc tokens if they're not enought
                // if realloc returns NULL then break the loop

                if (token_id == tokens_size)
                {
                        tokens_size *= 2;

                        struct Token* temp_tokens = realloc(tokens, sizeof(struct Token) * tokens_size);

                        if (temp_tokens == NULL) break;

                        tokens = temp_tokens;
                }
        }
        while (1);

        tokens[token_id].type = END;

        return tokens;
}

void free_tokens(struct Token* tokens[])
{
        free(*tokens);
        *tokens = NULL;
}
