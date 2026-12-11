#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ord(char waypoint)
{
  switch(waypoint){
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
    default:
      return -2140000000;
  }
}

char chr(int ord)
{
  switch(ord)
  {
    case 0:
      return 'r';
    case 1:
      return 'o';
    case 2:
      return 'y';
    case 3:
      return 'g';
    case 4:
      return 'b';
    case 5:
      return 'v';
    default:
      return 'z';
  }
}

int distance(char current, char next)
{
  int c_id = ord(current);
  int n_id = ord(next);
  if (c_id == n_id)
  {
    return 6;
  }
  else if (c_id > n_id)
  {
    return 6 - (c_id - n_id);
  }
  else
  {
    return n_id - c_id;
  }
}

int execute_program(char* program_start, char* program_end)
{
  int sum = 0;
  char last = 'r';
  for (char* waypoint = program_start; waypoint < program_end - 1; waypoint += 1)
  {
    int d = distance(last, *waypoint); 
    // printf("%c -> %c: %d\n", *waypoint, *(waypoint + 1), d);
    sum += d;
    last = *waypoint;
  }
  return sum;
}

typedef struct {
  int r;
  int o;
  int y;
  int g;
  int b;
  int v;
} instruction_histogram;

void print_histogram(instruction_histogram* hist)
{
  printf("r: %d\n", hist->r);
  printf("o: %d\n", hist->o);
  printf("y: %d\n", hist->y);
  printf("g: %d\n", hist->g);
  printf("b: %d\n", hist->b);
  printf("v: %d\n", hist->v);
}

instruction_histogram* analyze_program(char* program_start, char* program_end)
{
  instruction_histogram* hist = (instruction_histogram*) calloc(1, sizeof(instruction_histogram));
  for (char* waypoint = program_start; waypoint < program_end - 1; waypoint += 1)
  {
    int instruction = ord(*waypoint);
    int* member = (int*) hist + instruction;
    *member += 1;
  }

  return hist;
}

char* stretched_program(char* program_start, char* program_end)
{
  instruction_histogram* hist = analyze_program(program_start, program_end);
  int len = program_end - program_start - 1;
  char* new_program = (char*) calloc(1, len);

  char* start = &new_program[0];
  if (hist->r > 0)
  {
    memset(start, 'r', hist->r);
    start += hist->r;
  }
  if (hist->v > 0)
  {
    memset(start, 'v', hist->v);
    start += hist->v;
  }
  if (hist->b > 0)
  {
    memset(start, 'b', hist->b);
    start += hist->b;
  }
  if (hist->g > 0)
  {
    memset(start, 'g', hist->g);
    start += hist->g;
  }
  if (hist->y > 0)
  {
    memset(start, 'y', hist->y);
    start += hist->y;
  }
  if (hist->o > 0)
  {
    memset(start, 'o', hist->o);
    start += hist->o;
  }

  free(hist);
  return new_program;
}

int main()
{
  char program[] = {"bobbvyororrybbyyyyvvbrobrborrbrybvbbryryrobbryvboyvyrbrbvbyryvvrrbrrybbryryyobrrvrvrbrbyoybbrryoroyvvyyyvyyyyyybyrrrbyvroryyybyyybbybyovyvyyryrrobryvryryyyrryrooyoborvyvrvryrrrryrbrrrybryvrrryryborvrvyvryobryrroroyrryoobvyborybryyoybryoybyrororbyorrbroybbrvybryyyoryryoyrroyorvryoyvyroorrrrobrvvrobvbryyobrobbryyybrrvybrrryryybovorrbryorbrorobbrbbyoybvooyvrvrbyobrrybyyoybrrvryvobborvbrbbybvryrbbrryyyorvoyorbrbyybbyrrbyobybvvobbbrorrbvvrrybbyobvvyvoybyyryorboyybrroorrbrrrbbyvbyrrbobybryvorryoyrrvrryrrrrbbvvryyrrvybbbyybbrbyyvoyyobryybvoyyyrbyvorryyrybvbbyyovyyyoovrobrbyooryybybbrbyryrbbrybyyvyyrrbrbbbbbybyrbroyyyobyrrrbvrbrrvvbboyrbyyrvbovrrrvryyrryybryyorrvyborbbyoyoyyyrvrryyybbyrvvorybryyvbobrbyyrrybybvobbyyryoyyybbyooryrovrrvbvvrovoybyvybyryyyvyrbyyyrobrbbyrybybboyyyrryovoyybrrrroyoyoybryybryrryrrborrrvvrbobrybrvrvvyyrrvobyryyyryborryyvybobryybvrbvvyyorrryvyybrobyyyryrbbrybrbbyrryybryrrvbroryyorrryyyoyvbovoybyvbryvbyvybbrbyrborrbbvryvorrbybbrvorbbyrrovrroybyrob"};
  char* begin = &program[0];
  char* end = &program[sizeof(program)];
  int total_distance = execute_program(begin, end);
  printf("Total distance traveled by program: %d\n", total_distance);

  char* new_program = stretched_program(begin, end);
  begin = &new_program[0];
  end = &new_program[sizeof(program)];
  // printf("%s\n", new_program);
  total_distance = execute_program(begin, end);
  printf("Total distance traveled by program: %d\n", total_distance);

  free(new_program);
}
