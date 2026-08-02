#include <stdio.h>
#include <stdlib.h>

#define STRING_VIEW_IMPLEMENTATION
#define STRING_VIEW_TEST

#include "string_view.h"

#ifndef  STRING_VIEW_TEST 
int main(int argc, char *argv[])
{
  char* title = NULL;
  sv_append(&title, "   padding   ");
  sv_mod_strip_left(&title);
  sv_mod_strip_right(&title);
  printf("'%s'\n", title);
  return EXIT_SUCCESS;
}

#endif /* ifndef  STRING_VIEW_TEST  */
