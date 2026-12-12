#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "input.h"

#ifdef TEST1
INPUT1
#endif

#if !defined(TEST1)
INPUT1
#endif

int get_min_num_instructions(char* barcode)
{
  char instructions[65536] = {0};

  int len = 0;
  int it_works = 0;
  while (!it_works)
  {
    len += 1;
    int test = 1;
    memset(instructions, 0, sizeof(instructions));
    for (int i = 0; barcode[i] != '\0'; i++)
    {
      if (barcode[i] == '?')
      {
        continue;
      }
    
      int index = i % len;
      char color = barcode[i];
      if (!instructions[index])
      {
        instructions[index] = color;
      }
      else if (instructions[index] != color)
      {
        test = 0;
        break;
      }
    }  
    it_works = test;
  }
  return len;
}

char* get_big_barcode()
{
  int sum = 0;
  for (int i = 0; i < sizeof(input) / SIZE; i++)
  {
     sum += strnlen(input[i], SIZE);
  }

  char* big = (char*) malloc(sum);

  int cursor = 0;
  for (int i = 0; i < sizeof(input) / SIZE; i++)
  {
    int n = strnlen(input[i], SIZE);
    memcpy(big + cursor, input[i], n);
    cursor += n;
  }

  return big;
}

int main()
{
  int len = sizeof(input) / SIZE;
  int sum = 0;
  for (int i = 0; i < len; i++)
  {
    char* barcode = input[i];
    int num_instructions = get_min_num_instructions(barcode);
    sum += num_instructions;
  }

  printf("Total number of instructions: %d\n", sum);

  char* big = get_big_barcode();
  printf("Big barcode instructions: %d\n", get_min_num_instructions(big));

  return 0;
}
