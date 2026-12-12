#pragma once

#include "token.h"

//the Node structure for parsing

struct Node
{
        struct Token parent;
        struct Node* left;
        struct Node* right;
};
