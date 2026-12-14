#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "source.h"
#include "lexer.h"

int main(void)
{
    const char *f_path = "tests/test.file";

    char *f_content = read_file(f_path);

    if (f_content == NULL)
    {
        return 1;
    }

    token_array tok = {0};

    if (tokenize(f_content, &tok) != 0) 
    {
        free_token_array(&tok);
        free(f_content);
        return 2;
    }

    for (size_t i = 0; i < tok.length; i++)
    {
        printf("type : %d , content : %s, line : %lld, col : %lld . \n",
        tok.tokens[i].type, tok.tokens[i].content, tok.tokens[i].row, tok.tokens[i].col);
    }
    
    free_token_array(&tok); 
    free(f_content);

    return 0;
}
