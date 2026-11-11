#include <stdio.h>
#include "myfunc.h"
__asm__ (".symver add, add@MYLIB_1.0");
int main (void) {
  printf ("old add(41) = %d\n", add (41));
  printf ("old bar(21) = %d\n", bar (21));
  printf ("old baz(10) = %d\n", baz (10));
  return 0;
}
