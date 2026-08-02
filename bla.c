#include <stdio.h>
#include <stdlib.h>

#define STRING_VIEW_IMPLEMENTATION
#define STRING_VIEW_TEST

#include "string_view.h"

#ifndef  STRING_VIEW_TEST 
int main(int argc, char *argv[])
{
  char* title = NULL;
  sv_append(&title, "**title**");
  char* title2 = sv_format("'%d --%s-- %d'", 1001, title, 1002);
  printf("%s\n", title2);
  sv_free(title);
  sv_free(title2);
  return EXIT_SUCCESS;
}

#endif /* ifndef  STRING_VIEW_TEST  */
