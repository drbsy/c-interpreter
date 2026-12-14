# **source.c**

## <u>Description</u>:
This module handles source-code acquisition.\
It's responsible for reading the source files and providing their contents.

## <u>functions</u>:

- ### read_file:

    ```c 
    char *read_file(const char *file_path) 
    ```
    - description:

        Reads the contents of a file and returns them as a dynamically allocated, null-terminated string.

    - parameters : 

        |parameter| Type | Description |
        |-|-|-|
        |file_path|String |file path |

    - return:

        The function return ```char *``` pointing to a null-terminated string containing the file contents

    - errors:

        In case of any error the return value will be ***NULL***.

    - example:
    ```c
        #include <stdio.h>
        #include "source.h"

        int main(void)
        {
            // Replace "file_path" with your file path.
            const char *f_path = "file_path";

            // Read the file contents and assign them to f_content.
            char *f_content = read_file(f_path);

            // Check for any reading errors.
            if (f_content == NULL)
            {
                return 1;
            }

            // Print the file contents.
            printf(f_content);

            return 0;
        }


    ```

---
# **lexer.c**

## <u>Description</u>:
This module handles lexical analysis.\
It's responsible for Tokenized  the source text and providing them as a token array.

## <u>functions</u>:

- ### is_symbol:

    ```c 
    token_check is_symbol(const char *source)
    ```
    - description:

        Checks if the source input is a symbol.

    - parameters : 

        |parameter| Type | Description |
        |-|-|-|
        |source|String |input text |

    - return:

        The function return [**token_check**](/docs/datatypes.md#token_check)

    - errors:

        In case of any error the return value will be [**{is_matched = false, type = tok_id}**](/docs/datatypes.md#token_check)  .

    - example:
    ```c
        #include <stdio.h>
        #include <string.h>
        #include "lexer.h"

        int main(void)
        {
            // Example 1
            const char *source_1 = "not symbol";

            token_check result = is_symbol(source_1);

            printf("is symbol : %s ,tok_type : %s",
                        result.is_matched ? "true" : "false",
                        result.type);
            /*
                Output:
                    is symbol : false ,tok_type : tok_id"
            */

            // Example 2
            const char *source_2 = "+";

            result = is_symbol(source_2);

            printf("is symbol : %s ,tok_type : %s",
                        result.is_matched ? "true" : "false",
                        result.type);
            /*
                Output:
                    is symbol : true ,tok_type : tok_plus"
            */

            return 0;
        }

    ```
