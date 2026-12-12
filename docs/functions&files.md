# **source.c**/**source.h**

## <u>Description</u>:
This module handles source-code acquisition.\
It's resposible for reading the source files and providing there contents.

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

        The function return ```char *``` poiting to a null-terminated string containing the file contents

    - errors:

        In case of any error the retrun value well be ***NULL***.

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
            printf(text);

            return 0;
        }


    ```


