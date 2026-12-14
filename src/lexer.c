#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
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

typedef enum
{
    none,
    integer ,
    keyword
}lexeme_state;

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

int emit_token(token *tok,
    token_type type,const char *content,
    size_t col, size_t row)
{
    if (!tok || !content) return 1;
    size_t size = strlen(content) + 1;
    char *copy = malloc(size);
    if(!copy) return 2;
    memcpy(copy, content, size);
    *tok = (token){
        .type = type,
        .content = copy,
        .col = col,
        .row = row
    };
    return 0;
}

bool is_space(char c)
{
    return c == ' ' || c == '\t';
}

int free_token_array(token_array *tokens)
{
    if (!tokens) return 1;
    for (size_t i = 0; i < tokens->length; i++)
    {
        free((void *)tokens->tokens[i].content);
        tokens->tokens[i].content = NULL;
    }
    free(tokens->tokens);
    tokens->tokens = NULL;
    tokens->length = 0;
    tokens->capacity = 0;
    return 0;
}

int tokenize(char *source, token_array *return_array)
{
    if (!source || !return_array) return 1;

    size_t left = 0, right = 0, line = 0, col = 0;
    
    token_array *tokens = return_array;
    *tokens = (token_array){0}; 

    while (source[right] != '\0')
    {
        // skip spaces
        if (is_space(source[right]))
        {
            right++;
            col++;
            continue;
        }

        /* 
            skip new lines:
            '\n' modern mac and linux.
            '\r' legacy mac os.
            '\r' + '\n' windows.
        */
        if (source[right] == '\n' || source[right] == '\r')
        {
            if (source[right] == '\r' && source[right + 1] == '\n')
            {
                right++;
            }
            right++;
            line++;
            col = 0;
            continue;
        }

        left = right;
        size_t start_col = col;

        // Cheak for symbols 
    
        char symbol[3] = {source[right], '\0', '\0'};
        token_cheak symbol_result = is_symbol(symbol);

        if (symbol_result.is_matched)
        {
            if (source[right + 1] != '\0')
            {
                symbol[1] = source[right + 1];
                //This is for future double symbol char
                if (is_symbol(symbol).is_matched)
                {
                    symbol_result = is_symbol(symbol);
                    right++;
                    col++;
                }
                else
                    symbol[1] = '\0';
            }
            
            right++;
            col++;

            if (extand_token_array(tokens) != 0)
            {
                free_token_array(tokens);
                return 2;
            }

            if (emit_token(&tokens->tokens[tokens->length],
                symbol_result.type, symbol, start_col, line) != 0)
            {
                free_token_array(tokens);
                return 3;
            }

            tokens->length++;
            left = right;
            continue;
        }

        token_cheak keyword_result = {.is_matched = false, .type = tok_id};
        lexeme_state current_state = none;

        while (true)
        {
            size_t lexeme_len = right - left;
            char *content = malloc(sizeof(char) * lexeme_len + 1);
            if (!content)
            {
                free_token_array(tokens);
                return 5;
            }

            if (lexeme_len == 0)
                content[0] = '\0';
            else if (string_slice(source, left, right - 1, content) != 0)
            {
                free(content);
                free_token_array(tokens);
                return 4;
            }

            current_state = none;
            keyword_result = is_keyword(content);

            if (keyword_result.is_matched)
            {
                current_state = keyword;
            }
            else if (is_int(content).is_matched && current_state == none)
            {
                current_state = integer ;
            }

            char one[2] = {source[right], '\0'};
            if (is_symbol(one).is_matched || is_space(source[right]) || 
                source[right] == '\0' ||  source[right] == '\r' || source[right] == '\n') 
            {
                switch (current_state)
                {
                    case keyword:
                        if (extand_token_array(tokens) != 0)
                        {
                            free(content);
                            free_token_array(tokens);
                            return 2;
                        }
                        if (emit_token(&tokens->tokens[tokens->length],
                            keyword_result.type, content, start_col, line) != 0)
                        {
                            free(content);
                            free_token_array(tokens);
                            return 3;
                        }
                        break;
                    case integer :
                        if (extand_token_array(tokens) != 0)
                        {
                            free(content);
                            free_token_array(tokens);
                            return 2;
                        }
                        
                        if (emit_token(&tokens->tokens[tokens->length],
                            tok_number, content, start_col, line) != 0)
                        {
                            free(content);
                            free_token_array(tokens);
                            return 3;
                        }
                        break;
                    case none:
                        if (extand_token_array(tokens) != 0)
                        {
                            free(content);
                            free_token_array(tokens);
                            return 2;
                        }
                        
                        if (emit_token(&tokens->tokens[tokens->length],
                            tok_id, content, start_col, line) != 0)
                        {
                            free(content);
                            free_token_array(tokens);
                            return 3;
                        }
                        break;
                }
                keyword_result = (token_cheak){.is_matched = false, .type = tok_id};
                tokens->length++;
                free(content);
                break;
            }

            right++;
            col++;
            free(content);
        }
    }

    if (extand_token_array(tokens) != 0)
    {
        free_token_array(tokens);
        return 2;
    }
    
    if (emit_token(&tokens->tokens[tokens->length],
        tok_eof, "", col, line) != 0)
    {
        free_token_array(tokens);
        return 3;
    }
    tokens->length++;
    return 0;
}

