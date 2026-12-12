#pragma once

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    // two chars per input, from and to, default 16 bytes;
    char* rep_digits;
    // one char per input, default 8 bytes;
    char* set_digits;
    // one char per input, default 8 bytes;
    char* div_digits;
    // one char per input, default 8 bytes;
    char* mul_digits;
    // 0 or 1
    char oct;
    // 0 or 1
    char bksp;

    int num_rep;
    int num_set;
    int num_div;
    int num_mul;
} parameters;

static void print_parameters(parameters* params)
{
    printf("Rep (%d): %s\n", params->num_rep, params->rep_digits);
    printf("Set (%d): %s\n", params->num_set, params->set_digits);
    printf("Div (%d): %s\n", params->num_div, params->div_digits);
    printf("Mul (%d): %s\n", params->num_mul, params->mul_digits);
    printf("oct: %s\n", params->oct ? "true" : "false");
    printf("bksp: %s\n", params->bksp ? "true" : "false");
}

static parameters* new_parameters()
{
    parameters* params = (parameters*)malloc(sizeof(parameters));
    params->rep_digits = (char*)calloc(1, 16);
    params->set_digits = (char*)calloc(1, 8);
    params->div_digits = (char*)calloc(1, 8);
    params->mul_digits = (char*)calloc(1, 8);
    params->oct = 0;
    params->bksp = 0;
    params->num_rep = 0;
    params->num_set = 0;
    params->num_div = 0;
    params->num_mul = 0;

    return params;
}

static void free_parameters(parameters* params)
{
    free(params->rep_digits);
    free(params->set_digits);
    free(params->div_digits);
    free(params->mul_digits);
    free(params);
}
