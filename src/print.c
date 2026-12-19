#pragma once

#include "../include/char.h"
#include "../include/char_pos.h"
#include "../include/node.h"
#include "../include/token.h"
#include "../include/word.h"
#include "../include/word_pos.h"

#include <stdio.h>

// some functions to print anything

static inline void print_token(const struct Token token)
{
        if (token.type >= EX_MARK && token.type <= DIV)
                printf("%c", token.type - EX_MARK + '!');
        else if (token.type >= COLON && token.type <= AT)
                printf("%c", token.type - COLON + ':');
        else if (token.type >= LBRACKET_SQUARE && token.type <= WEIRD_QUOT)
                printf("%c", token.type - LBRACKET_SQUARE + '[');
        else if (token.type >= LBRACE && token.type <= NOT)
                printf("%c", token.type - LBRACE + '{');
        else
        {
                switch (token.type)
                {
                case VAR:
                case STR_LIT:
                        printf("%s", token.name);
                        break;
                case INT:
                        printf("%lu", token.num);
                        break;
                case FLOAT:
                        printf("%f", token.float_num);
                        break;
                case INC:
                        printf("++");
                        break;
                case DEC:
                        printf("--");
                        break;
                case NOT_EQ:
                        printf("!=");
                        break;
                case EQ:
                        printf("==");
                        break;
                case LESS_EQ:
                        printf("<=");
                        break;
                case GREATER_EQ:
                        printf(">=");
                        break;
                case LSHIFT:
                        printf("<<");
                        break;
                case RSHIFT:
                        printf(">>");
                        break;
                case NUL:
                        printf("(null)");
                        break;
                default:
                        break;
                }
        }
}

void print_tokens(const struct Token* tokens)
{
        unsigned long cur_token = 0;

        do {
                if (tokens[cur_token].type == END) break;

                print_token(tokens[cur_token]);

                putchar('|');

                cur_token++;
        }
        while (1);

        putchar('\n');
}

void print_nodes(const struct Node* node, const unsigned long level)
{
        if (node == NULL) return;

        unsigned long white_space = 0;

        do {
                if (white_space == level) break;

                putchar(' ');

                white_space++;
        }
        while (1);

        putchar('|');

        print_token(node->parent);

        putchar('\n');

        print_nodes(node->left, level + 1);
        print_nodes(node->right, level + 1);
}

void print_words(const struct Word* words)
{
        unsigned long word_id = 0;

        do {
                if (words[word_id].string == NULL) break;

                printf("%s", words[word_id].string);

                putchar(' ');

                printf("%lu\n", words[word_id].repeats);

                word_id++;
        }
        while (1);
}

// prints words with names

void print_words_names(const struct Word* words)
{
        unsigned long word_id = 0;

        do {
                if (words[word_id].string == NULL) break;

                printf("string: %s", words[word_id].string);

                putchar(' ');

                printf("repeats: %lu\n", words[word_id].repeats);

                word_id++;
        }
        while (1);
}

void print_chars(const struct Char* chars)
{
        unsigned long cur_char = 0;

        do {
                if (chars[cur_char].ch == '\0') break;

                printf("%c", chars[cur_char].ch);

                putchar(' ');

                printf("%lu\n", chars[cur_char].repeats);

                cur_char++;
        }
        while (1);
}

// prints chars with names

void print_chars_names(const struct Char* chars)
{
        unsigned long cur_char = 0;

        do {
                if (chars[cur_char].ch == '\0') break;

                printf("char: %c", chars[cur_char].ch);

                putchar(' ');

                printf("repeats: %lu\n", chars[cur_char].repeats);

                cur_char++;
        }
        while (1);
}

void print_chpos(const struct CharPos* chars)
{
        unsigned long cur_char = 0;

        do {
                if (chars[cur_char].ch == '\0') break;

                printf("%c", chars[cur_char].ch);

                putchar(' ');

                printf("%lu\n", chars[cur_char].repeats);

                unsigned long cur_pos = 0;

                do {
                        if (cur_pos == chars[cur_char].pos_count) break;

                        printf("%lu\n", chars[cur_char].position[cur_pos]);

                        cur_pos++;
                }
                while (1);

                cur_char++;
        }
        while (1);
}

// prints chars with names

void print_chpos_names(const struct CharPos* chars)
{
        unsigned long cur_char = 0;

        do {
                if (chars[cur_char].ch == '\0') break;

                printf("char: %c", chars[cur_char].ch);

                putchar(' ');

                printf("repeats: %lu\n", chars[cur_char].repeats);

                unsigned long cur_pos = 0;

                do {
                        if (cur_pos == chars[cur_char].pos_count) break;

                        printf("position: %lu\n", chars[cur_char].position[cur_pos]);

                        cur_pos++;
                }
                while (1);

                cur_char++;
        }
        while (1);
}

void print_wordpos(const struct WordPos* words)
{
        unsigned long word_id = 0;

        do {
                if (words[word_id].string == NULL) break;

                printf("%s", words[word_id].string);

                putchar(' ');

                printf("%lu\n", words[word_id].repeats);

                unsigned long pos_id = 0;

                do {
                        if (pos_id == words[word_id].pos_count) break;

                        printf("%lu\n", words[word_id].position[pos_id]);

                        pos_id++;
                }
                while (1);

                word_id++;
        }
        while (1);
}

// prints words with names

void print_wordpos_names(const struct WordPos* words)
{
        unsigned long word_id = 0;

        do {
                if (words[word_id].string == NULL) break;

                printf("string: %s", words[word_id].string);

                putchar(' ');

                printf("repeats: %lu\n", words[word_id].repeats);

                unsigned long pos_id = 0;

                do {
                        if (pos_id == words[word_id].pos_count) break;

                        printf("position: %lu\n", words[word_id].position[pos_id]);

                        pos_id++;
                }
                while (1);

                word_id++;
        }
        while (1);
}

/*
[Verse 1]
I'm winning, you're losing
I'm falling, your agony
Lower than lower, before
Your forgotten memory

[Pre-Chorus]
My heaven, your hell
I'm killing your fantasy
More and more, you follow
Your deepest reality

[Chorus]
You're trying to take me
You're trying to make me
This is the only
Give me the only thing
I'm tired of trying
I'm tired of lying
The only thing I understand is what I feel

[Verse 2]
Identity, fantasy
Heresy, killing me
Lower than lower, before
This thing to feed
You might also like
She Knows
J. Cole
Ice + Alabaster
9mice & Kai Angel
ALL RED
Playboi Carti
[Pre-Chorus]
Hypocrite, lunatic
Fanatic, heretic
More and more, you follow
Your deepest reality

[Chorus]
You're trying to take me
You're trying to make me
This is the only
Give me the only thing
I'm tired of trying
I'm tired of lying
The only thing I understand is what I feel

[Bridge]
Hypocrite, lunatic, fanatic, heretic
Hypocrite, lunatic, fanatic, heretic
Hypocrite, lunatic, fanatic, heretic
Hypocrite, lunatic, fanatic, heretic

[Chorus]
You're trying to take me
You're trying to make me
This is the only
Give me the only thing
I'm tired of trying
I'm tired of lying
The only thing I understand is what I feel
You're trying to take me
You're trying to make me
This is the only
Give me the only thing
I'm tired of trying
I'm tired of lying
The only thing I understand is what I feel
*/
