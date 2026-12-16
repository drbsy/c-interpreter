# lexer.c

# functions

## is_symbol:
- **function:**

    ```c
    token_check is_symbol(const char *source)
    ```

- **description:**

    This function check if the input string is in the symbols table.

- **parameters:**

    |parameter|type|description|
    |---------|-------------|-------------|
    |source| string| The input string|

- **returns:**

    |return|meaning|
    |---------|-------------|
    |[.is_matched = false, .type = tok_id]()| The input is invalid or the input is not in the symbol table|
    |[.is_matched = true, .type = {type_from the symbol table}]()| The input exists in the symbol table|

## is_keyword:
- **function:**

    ```c
    token_check is_keyword(const char *source)
    ```


- **description:**

    This function check if the input string is in the keywords table.

- **parameters**:
    |parameter|type|description|
    |---------|-------------|-------------|
    |source| string| The input string|

- **returns:**

    |return|meaning|
    |---------|-------------|
    |[.is_matched = false, .type = tok_id]()| The input is invalid or the input is not in the keywords table|
    |[.is_matched = true, .type = {type_from the keywords table}]()| The input exists in the keywords table|

## is_int:
- **function:**

    ```c
    token_check is_int(const char *source)
    ```

- **description:**

    This function check if the input string is an integer.

- **parameters:**

    |parameter|type|description|
    |---------|-------------|-------------|
    |source| string| The input string|

- **returns:**

    |return|meaning|
    |---------|-------------|
    |[.is_matched = false, .type = tok_id]()| The input is invalid or the input is not an integer.|
    |[.is_matched = true, .type = {type_from the keywords table}]()| The input is an integer|


## extand_token_array:
- **function:**

    ```c
    int extand_token_array(token_array *tokens)
    ```

- **description:**

    This function extends the [token_array.tokens]() array by 1.

- **parameters:**
    |parameter|type|description|
    |---------|-------------|-------------|
    |tokens| [token_array]()|Pointer to the token_array to resize.|


- **returns:**

    |return|meaning|
    |---------|-------------|
    |0| success| 
    |1| invalid input|
    |2| capacity reach max size (overflow protect)|
    |3| multiplication overflow (multiplication overflow)|
    |4| failed to allocate ram|

## string_slice:
- **function:**

    ```c
    int string_slice(const char *source,const size_t start,const size_t end,char *return_string)
    ```

- **description:**

    This function slices the input string and writes the result to the return_string pointer.

- **parameters:**
    |parameter|type|description|
    |---------|-------------|-------------|
    |source| string|The input string.|
    |start| size_t|The start index of the slice.|
    |end| size_t|The end index of the slice|
    |return_string| string|Pointer to the return_string to store the output|


- **returns:**

    |return|meaning|
    |---------|-------------|
    |0| Success| 
    |1| Invalid input.|
    |2| Invalid start, end input values.|
    |3| the string is to short to cut.|


## emit_token:

- **function:**

    ```c
   int emit_token(token *tok,token_type type,const char *content,size_t col, size_t row)
    ```

- **description:**

    This function emits the input token info into the tok.

- parameters:
    |parameter|type|description|
    |---------|-------------|-------------|
    |tok| [token]()| the destination|
    |type| [token_type]()|token type|
    |content| string|token content|
    |col| size_t|token col|
    |row|size_t|token row or line|


- **returns:**

    |return|meaning|
    |---------|-------------|
    |0| Success| 
    |1| Invalid input.|
    |2| Failed to allocate ram.|
