#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STRING_VIEW_IMPLEMENTATION
#define STRING_VIEW_TEST

#include "string_view.h"

#ifndef  STRING_VIEW_TEST 

char* read_whole_file(char* filename)
{
  FILE *fp = fopen(filename, "r");
  fseek(fp,0,SEEK_END);
  long size = ftell(fp);

  char* buffer = calloc(size, sizeof(char));
  fseek(fp, 0, SEEK_SET);
  fread(buffer, sizeof(char), size, fp);
  fclose(fp);
  return buffer;
  
}
int main(int argc, char *argv[])
{
  FILE *fp = fopen("main.c", "r");
  char line_buffer[1024];
  char *line;
  char *sv_lines = NULL;
  while ((line = fgets(line_buffer, 1024, fp)) != NULL){
    // printf("%s", line);
    sv_append(&sv_lines, line);
  }


  char* whole_file = read_whole_file("main.c");
  assert(strcmp(whole_file, sv_lines) == 0);
  printf("%s", whole_file);
  printf("%s", sv_lines);

  sv_free(sv_lines);
  free(line);
}

#endif /* ifndef  STRING_VIEW_TEST  */
