#include <stdio.h>
#include <stdlib.h>

#define STRING_VIEW_IMPLEMENTATION
// #define STRING_VIEW_TEST

#include "string_view.h"

#ifndef  STRING_VIEW_TEST 
int main(int argc, char *argv[])
{
  char* title = NULL;
  // sv_append(&title, "  **((padding))   ");
  sv_append(&title, "  ((**title))  ");
  char* title2 = sv_strip_left(" *(", title);
  char* title3 = sv_strip_right(" *)", title2);
  // sv_mod_strip_right(&title);
  printf("'%s'\n", title3);
  sv_free(title);
  sv_free(title2);
  sv_free(title3);
  return EXIT_SUCCESS;
}

#endif /* ifndef  STRING_VIEW_TEST  */
