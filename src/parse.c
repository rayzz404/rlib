#pragma once

#include "../include/node.h"
#include <stdlib.h>

// it uses recursive descent to parse tokens
// you must do your own functions if you gonna make your own language

struct Node *block(struct Token* tokens[]), *end(struct Token* tokens[]), *cmp(struct Token* tokens[]), *mov(struct Token* tokens[]), *eq(struct Token* tokens[]);
struct Node *less_greater(struct Token* tokens[]), *bit_or(struct Token* tokens[]), *bit_xor(struct Token* tokens[]), *bit_and(struct Token* tokens[]), *enumer(struct Token* tokens[]);
struct Node *shift(struct Token* tokens[]), *expr(struct Token* tokens[]), *term(struct Token* tokens[]), *factor(struct Token* tokens[]), *param_list(struct Token* tokens[]);
struct Node* unar_op(struct Token* tokens[]);

struct Node* parse(struct Token* tokens)
{
        if (tokens == NULL) return NULL;

        struct Token* tokens_copy = tokens;

        struct Node* root = block(&tokens_copy);

        return root;
}

struct Node* block(struct Token* tokens[])
{
        struct Node* left = end(tokens);

        switch ((**tokens).type)
        {
        case LBRACE:
        case RBRACE: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = block(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* end(struct Token* tokens[])
{
        struct Node* left = param_list(tokens);

        switch ((**tokens).type)
        {
        case SEMICOLON:
        case COLON: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = end(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* param_list(struct Token* tokens[])
{
        struct Node* left = enumer(tokens);

        switch ((**tokens).type)
        {
        case DOLLAR: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = param_list(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* enumer(struct Token* tokens[])
{
        struct Node* left = mov(tokens);

        switch ((**tokens).type)
        {
        case COMMA: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = enumer(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* mov(struct Token* tokens[])
{
        struct Node* left = eq(tokens);

        switch ((**tokens).type)
        {
        case ASSIGN: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = mov(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* eq(struct Token* tokens[])
{
        struct Node* left = less_greater(tokens);

        switch ((**tokens).type)
        {
        case EQ:
        case NOT_EQ: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = eq(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* less_greater(struct Token* tokens[])
{
        struct Node* left = cmp(tokens);

        switch ((**tokens).type)
        {
        case LBRACKET_ANGLE:
        case RBRACKET_ANGLE:
        case LESS_EQ:
        case GREATER_EQ: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = less_greater(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* cmp(struct Token* tokens[])
{
        struct Node* left = bit_or(tokens);

        switch ((**tokens).type)
        {
        case QUES: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = cmp(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* bit_or(struct Token* tokens[])
{
        struct Node* left = bit_xor(tokens);

        switch ((**tokens).type)
        {
        case OR: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = bit_or(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* bit_xor(struct Token* tokens[])
{
        struct Node* left = bit_and(tokens);

        switch ((**tokens).type)
        {
        case XOR: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = bit_xor(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* bit_and(struct Token* tokens[])
{
        struct Node* left = shift(tokens);

        switch ((**tokens).type)
        {
        case AND: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = bit_and(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* shift(struct Token* tokens[])
{
        struct Node* left = expr(tokens);

        switch ((**tokens).type)
        {
        case LSHIFT:
        case RSHIFT: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = shift(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* expr(struct Token* tokens[])
{
        struct Node* left = term(tokens);

        switch ((**tokens).type)
        {
        case ADD:
        case SUB: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = expr(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* term(struct Token* tokens[])
{
        struct Node* left = unar_op(tokens);

        switch ((**tokens).type)
        {
        case MUL:
        case DIV:
        case PERCENT: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = term(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* unar_op(struct Token* tokens[])
{
        struct Node* left = factor(tokens);

        switch ((**tokens).type)
        {
        case AND:
        case NOT:
        case COLON:
        case INC:
        case DEC: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return left;
                }

                node->parent = **tokens;

                node->left = left;

                (*tokens)++;

                node->right = unar_op(tokens);

                return node;
        }
        default:
                return left;
        }
}

struct Node* factor(struct Token* tokens[])
{
        switch ((**tokens).type)
        {
        case VAR:
        case STR_LIT:
        case INT:
        case FLOAT: {
                struct Node* node = malloc(sizeof(struct Node));

                if (node == NULL)
                {
                        free(node);
                        return NULL;
                }

                node->parent = **tokens;

                node->left = NULL;

                (*tokens)++;

                node->right = factor(tokens);

                return node;
        }
        case LPAREN: {
                (*tokens)++;

                struct Node* node = enumer(tokens);

                if ((**tokens).type != RPAREN) return node;

                (*tokens)++;

                return node;
        }
        default:
                return NULL;
        }
}

void free_nodes(struct Node* node[])
{
        if (*node == NULL) return;

        free_nodes(&(*node)->left);
        free_nodes(&(*node)->right);

        if ((*node)->parent.type == VAR)
        {
                free((*node)->parent.name);
                (*node)->parent.name = NULL;
        }

        free(*node);
        *node = NULL;
}
