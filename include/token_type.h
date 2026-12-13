#pragma once

/*
 * this basically stores any ascii as enum excluding space characters
 * and this also stores c-style operators and such
 *
 * such decision was made to check characters more fast way
 *
 * used for lex() and parsing functions in src/parse.c
 */

enum TokenType
{
        EX_MARK,
        W_QUOT,
        HASH,
        DOLLAR,
        PERCENT,
        AND,
        QUOT,
        LPAREN,
        RPAREN,
        MUL,
        ADD,
        COMMA,
        SUB,
        DOT,
        DIV,
        COLON,
        SEMICOLON,
        LBRACKET_ANGLE,
        ASSIGN,
        RBRACKET_ANGLE,
        QUES,
        AT,
        LBRACKET_SQUARE,
        SLASH,
        RBRACKET_SQUARE,
        XOR,
        UNDERLINE,
        WEIRD_QUOT,
        LBRACE,
        OR,
        RBRACE,
        NOT,
        INT,
        FLOAT,
        VAR,
        STR_LIT,
        INC,
        DEC,
        NOT_EQ,
        EQ,
        LESS_EQ,
        GREATER_EQ,
        LSHIFT,
        RSHIFT,
        END,
	NUL
};
