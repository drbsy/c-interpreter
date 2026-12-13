#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

token_map keywords[] = {{"var", tok_var}};
size_t keywords_len = sizeof(keywords) / sizeof(keywords[0]);

token_map symbols[] = { {"+", tok_plus},
                        {"-", tok_minus},
                        {"*", tok_star},
                        {"/", tok_slash},
                        {"=", tok_equal},
};
size_t symbols_len = sizeof(symbols) / sizeof(symbols[0]);

token_cheak is_symbol(const char *source)
{
    if (!source) return (token_cheak){.is_matched = false, .type = tok_id};
    for (size_t i = 0; i < symbols_len; i++)
    {
        if (strcmp(source, symbols[i].value) == 0)
        {
            return (token_cheak){.is_matched = true,.type = symbols[i].type};
        }
    }
    return (token_cheak){.is_matched = false, .type = tok_id};
}

token_cheak is_keyword(const char *source)
{
    if (!source) return (token_cheak){.is_matched = false, .type = tok_id};
    for (size_t i = 0; i < keywords_len; i++)
    {
        if (strcmp(source, keywords[i].value) == 0)
        {
            return (token_cheak){.is_matched = true, .type = keywords[i].type};
        }
    }
    return (token_cheak){.is_matched = false, .type = tok_id};
}

token_cheak is_int(const char *source)
{
    if (!source || *source == '\0') return (token_cheak){.is_matched = false, .type = tok_id}; 
    for (size_t i = 0; source[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)source[i]))
            return (token_cheak){.is_matched = false, .type = tok_id}; 
    }
    return (token_cheak){.is_matched = true, .type = tok_number};
} 

token_type classify_lexeme(const char *content)
{
    token_cheak result;
    result = is_keyword(content);
    if (result.is_matched)
        return result.type;

    result = is_int(content);
    if (result.is_matched)
        return result.type;
    return tok_id;
}

int extand_token_array(token_array *tokens)
{
    if (!tokens) return 1;
    if (tokens->capacity > tokens->length) return 0;
    if (tokens->capacity == SIZE_MAX) return 3;
    size_t new_cap = tokens->capacity + 1;
    if (new_cap > SIZE_MAX / sizeof(token)) return 4;
    token *growth = realloc(tokens->tokens,new_cap * sizeof(token));
    if (!growth) return 5;
    tokens->tokens = growth;
    tokens->capacity = new_cap;
    return 0;
}

int string_slice(const char *source,
    const size_t start,
    const size_t end,
    char *return_string)
{
    if (!source || !return_string) return 1;
    if (start > end) return 2;
    if (strlen(source) < end) return 3;
    size_t size = end - start + 1;
    memcpy(return_string, source + start, size);
    return_string[size] = '\0';
    return 0;
}

int tokenize(char *source, token_array *return_array)
{
    if (!source || !return_array) return 1;

    size_t left = 0, right = 0, line = 0, col = 0;

    token_array *tokens = return_array;
    while (source[right] != '\0')
    {
        break;
    }
    return 0;
}
