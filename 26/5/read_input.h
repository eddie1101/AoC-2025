#pragma once

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solve.h"

static parameters* read_input(char* filename, int* success)
{
    FILE* file = fopen(filename, "r");
    char* line = NULL;
    size_t size = 0;

    size_t bytes = getline(&line, &size, file);
    if (bytes == -1 && ferror(file))
    {
        perror("Could not read from file");
        free(line);
        *success = 0;
        return NULL;
    }

    parameters* params = new_parameters();

    char* button = strtok(line, " ");
    while (button != NULL)
    {
        for (char* c = button; *c != '\0'; c++)
        {
            if (*c >= 48 && *c <= 57 && *(c + 1) != '-')
            {
                params->set_digits[params->num_set] = *c;
                params->num_set += 1;
                break;
            }
            else if (*c == '/')
            {
                params->div_digits[params->num_div] = *(c + 1);
                params->num_div += 1;
                break;
            }
            else if (*c == '*')
            {
                params->mul_digits[params->num_mul] = *(c + 1);
                params->num_mul += 1;
                break;
            }
            else if (*c == '-')
            {
                params->rep_digits[params->num_div * 2] = *(c - 1);
                params->rep_digits[params->num_div * 2 + 1] = *(c + 2);
                params->num_rep += 1;
                break;
            }
            else if (*c == 'o')
            {
                params->oct = 1;
                break;
            }
            else if (*c == 'b')
            {
                params->bksp = 1;
                break;
            }
        }
        button = strtok(NULL, " ");
    }

    *success = 1;
    return params;
}
