#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "source.h"

#define BUFFER_SIZE 4096

char *read_file(const char *file_path)
{
    if (!file_path)
    {
        return NULL;
    }
    
    FILE* fp = fopen(file_path, "rb");
    if (!fp)
    {
        return NULL;
    }

    char *buffer = malloc(sizeof(char) * BUFFER_SIZE);
    if (buffer == NULL)
    {
        fclose(fp);
        return NULL;
    }

    size_t buffer_len = 0;
    size_t buffer_cap = BUFFER_SIZE;

    //Read File Content 
    while (true)
    {
        //check if we have enough byffer and keeping room for '\0'
        if (buffer_len + 1 >= buffer_cap)
        {
            if (buffer_cap >= SIZE_MAX - BUFFER_SIZE)
            {
                free(buffer);
                fclose(fp);
                return NULL;
            }
            size_t new_buffer_cap = buffer_cap + BUFFER_SIZE;
            char *new_buffer = realloc(buffer, new_buffer_cap);
            if (new_buffer == NULL)
            {
                free(buffer);
                fclose(fp);
                return NULL;
            }
            buffer = new_buffer;
            buffer_cap = new_buffer_cap;
        }
        
        //READ THE FILE
        size_t available_space = buffer_cap - buffer_len -1;
        size_t x = fread(buffer + buffer_len, 1, available_space, fp);
        buffer_len += x;

        //check if it reaches EOF
        if (x < available_space)
        {
            //check if it a read error;
            if (ferror(fp))
            {
                free(buffer);
                fclose(fp);
                return NULL;
            }
            break;
        }
    }
    buffer[buffer_len] = '\0';
    fclose(fp);
    return buffer;
}