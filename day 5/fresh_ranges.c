#include <stdio.h>
#include <stdlib.h>

#include <ecl_ranges.h>

int main(int argc, char** argv)
{
  char* filename = "input";
  if (argc > 1)
  {
    filename = argv[1];
  }

  FILE* input = fopen(filename, "r");
  if (!input)
  {
    char* error_message = NULL;
    sprintf(error_message, "Could not open file \'%s\':", filename);
    perror(error_message);
    free(error_message);
    return -1;
  }

  range_list* ranges = read_ranges_file(input);

  // The plan is to iteratively consolidate overlapping ranges until no more overlaps
  // exist, at which point the total number of IDs can be trivially calculated from the
  // remaining ranges.

  for (size_t range_idx = 0; range_idx < ranges->num_ranges; range_idx++)
  {
    for (size_t cmp = 0; cmp < ranges->num_ranges; cmp++)
    {
      range* range = get_range(ranges, range_idx), *orange = get_range(ranges, cmp);
      // Why is there an error on the below but not the above? This is a declaration,
      // not a usage... WTF???
      // range* orange = get_range(ranges, cmp);
      long low = range->low, high = range->high;
      long olow = orange->low, ohigh = orange->high;

      if ((low == 0 && high == 0) || (olow == 0 && ohigh == 0)) continue;
      
      long new_low = low, new_high = high;
      int consume_range = 0;
      if (low >= olow && low <= ohigh)
      {
        new_low = olow;
        consume_range = 1;
      }
      if (high >= olow && high <= ohigh)
      {
        new_high = ohigh;
        consume_range = 1;
      }
      if (low <= olow && high >= ohigh)
      {
        consume_range = 1;
      }
      if (consume_range)
      {
        orange->low = 0;
        orange->high = 0;
        printf("Range #%ld %ld-%ld overlaps with range #%ld %ld-%ld!\n", range_idx, low, high, cmp, olow, ohigh);
        printf("Consolidating into range %ld-%ld\n\n", new_low, new_high);
      }
      range->low = new_low;
      range->high = new_high;
    }
  }

  int count = 0;
  for (size_t i = 0; i < ranges->num_ranges; i++)
  {
    range* r = get_range(ranges, i);
    if (r->low != 0 || r->high != 0) count += 1;
  }
  printf("Computing fresh IDs with %d remaining ranges.\n", count);

  long sum = 0;
  for (size_t i = 0; i < ranges->num_ranges; i++)
  {
    range* r = get_range(ranges, i);
    sum += r->high - r->low;
  }

  printf("There are %ld fresh IDs within the provided ranges.\n", sum);
  
  free(ranges);
}
