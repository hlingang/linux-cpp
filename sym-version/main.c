#include <stdio.h>
#include "myfunc.h"
int main (void) {
  printf ("new add(41) = %d\n", add (41));
  printf ("new bar(21) = %d\n", bar (21));
  printf ("new baz(10) = %d\n", baz (10));
  return 0;
}
