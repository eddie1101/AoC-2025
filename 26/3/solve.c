#include <stdio.h>
#include <stdlib.h>

#include "input.h"

#ifdef TEST1
INPUT1
#endif

#ifdef TEST2
INPUT2
#endif

#ifdef TEST3
INPUT3
#endif

#if !defined(TEST1) && !defined(TEST2) && !defined(TEST3)
INPUT1
#endif

typedef struct
{
  int row;
  int col;
} vec;

void print_vec(vec* vec)
{
  printf("[%d, %d]\n", vec->row, vec->col);
}

vec* rotate(vec* side)
{
  int new_row, new_col;

  new_row = -side->col;
  new_col = side->row;

  side->row = new_row;
  side->col = new_col;

  return side;
}

int is_rotated_square_recursive(vec* side, const int r, const int c, const int depth)
{
  if (depth >= 4)
  {
    // printf("Found rotated square at:\n[%d, %d]\n", r, c);
    return 1;
  }

  if (r < 0 || r >= SIZE || c < 0 || c >= SIZE)
  {
    // printf("Not rotated square: Out of bounds at corner [%d, %d]\n", r, c);
    return 0;
  }

  if (input[r][c] != '#')
  {
    // printf("Not rotated square: not a tree [%d, %d]\n", r, c);
    return 0;
  }

  // printf("Searching from [%d, %d]...\n", r, c);

  int next_r = r + side->row;
  int next_c = c + side->col;
  rotate(side);
  int result = is_rotated_square_recursive(side, next_r, next_c, depth + 1);
  if (result)
  {
    // printf("[%d, %d]\n", r, c);
  }
  return result;
}

int is_rotated_square(const int r1, const int c1, const int r2, const int c2)
{
  vec* side = (vec*) malloc(sizeof(vec));
  side->row = r2 - r1;
  side->col = c2 - c1;
  int result = is_rotated_square_recursive(side, r1, c1, 0);
  free(side);
  return result;
}

int count_rotated_squares(const int r1, const int c1)
{
  if (c1 == 0)
  {
    return 0;
  }
  int sum = 0;
  for (int r2 = r1 + 1; r2 < SIZE - 1; r2++)
  {
    for (int c2 = 0; c2 < c1; c2++)
    {
      if (input[r2][c2] == '#' && is_rotated_square(r1, c1, r2, c2))
      {
        sum += 1;
      }
    }
  }
  return sum;
}

int count_axis_aligned_squares(const int r1, const int c1)
{
  int sum = 0;
  for (int c2 = c1 + 1; c2 < SIZE; c2++)
  {
    if (input[r1][c2] == '#')
    {
      int sidelen = c2 - c1;
      int r2 = r1 + sidelen;
      if (r2 < SIZE)
      {
        char sample1 = input[r2][c1];
        char sample2 = input[r2][c2];
        if (sample1 == '#' && sample2 == '#')
        {
          sum += 1;
        }
      }
    }
  }
  return sum;
}


int main()
{
  int sum = 0;
  for (int row = 0; row < SIZE - 1; row++)
  {
    for (int col = 0; col < SIZE - 1; col++)
    {
      int axis_aligned_squares = 0;
      int rotated_squares = 0;
      if (input[row][col] == '#' && row < SIZE - 2 && col < SIZE - 2)
      {
        axis_aligned_squares = count_axis_aligned_squares(row, col);
        sum += axis_aligned_squares;
        rotated_squares = count_rotated_squares(row, col);
        sum += rotated_squares;
      }
    }
  }

  printf("Total squares: %d\n", sum);
}
