#include <stdio.h>

#include "read_input.h"
#include "solve.h"


int main()
{
  int success = 0;
  parameters* params = read_input("input.txt", &success);

  if (success)
  {
    print_parameters(params);
  }
  else
  {
    printf("Could not open file!\n");
  }
}
