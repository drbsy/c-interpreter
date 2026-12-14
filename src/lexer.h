#ifndef LEXER_H
#define LEXER_H

#include <stdbool.h>

typedef enum
{
    tok_var,
    tok_number,
    tok_id,
    tok_plus,
    tok_minus,
    tok_star,
    tok_equal,
    tok_slash,
    tok_eof,
}token_type;

typedef struct
{
    token_type type;
    char *content;
    size_t col;
    size_t row;
}token;

typedef struct 
{
    char *value;
    token_type type;
}token_map;

typedef struct 
{
    token *tokens;
    size_t length;
    size_t capacity;
}token_array;

typedef struct
{
    bool is_matched;
    token_type type;
} token_cheak;


int tokenize(char *source, token_array *return_array);
int free_token_array(token_array *tokens);

#endif