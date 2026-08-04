#ifndef STRING_VIEW_H
#define STRING_VIEW_H

#include <stddef.h>

typedef struct StrHdr{
  char hdr[3]; //SVH ??
  size_t len;
  size_t capacity;
  // char* orig;
  void* orig; // original StrHdr block
} *Str_Hdr;


// typedef char* String;


char* sv_copy(char* sv_str);
void sv_append(char** str, char* app);
void sv_free(char* s);
char* sv_strip_left(char* chars_to_strip, char *str);
char* sv_strip_right(char* chars_to_strip, char *str);
void sv_mod_strip_left(char* chars_to_strip, char **str);
void sv_mod_strip_right(char* chars_to_strip, char **str);
size_t  sv_len(char* str);
char* sv_format(char* fmt, ...);

#ifdef STRING_VIEW_IMPLEMENTATION


#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdbool.h>

static bool is_sv_str(char* s)
{
  Str_Hdr h = (Str_Hdr)s - 1;
  assert(strncmp("SVH", h->hdr, 3) == 0);
  return true;
}

char* sv_format(char* fmt, ...)
{
  char* buffer = NULL;
  int len=0;
  va_list args;
  va_start(args, fmt);
  len = vsnprintf(buffer, 0, fmt, args);
  va_end(args);
  if (len < 0) return NULL;
  len++;
  buffer = (char*) malloc(len);

  va_start(args, fmt);
  len = vsnprintf(buffer, len, fmt, args);
  // buffer[len+1] = '\x0';
  va_end(args);
  if (len < 0) return NULL;

  char* sv_string = NULL;
  sv_append(&sv_string, buffer);
  free(buffer) ;
  return sv_string;
}

size_t sv_len(char* sv_str)
{
  is_sv_str(sv_str);
  Str_Hdr h = (Str_Hdr)sv_str - 1;
  return h->len;
}

char* sv_copy(char* sv_str) 
{
  if (sv_str == NULL && is_sv_str(sv_str)) assert(false);
  Str_Hdr h = (Str_Hdr)sv_str - 1;

  size_t capacity = sizeof(struct StrHdr) + h->len;
  Str_Hdr new_header = (Str_Hdr)malloc(capacity + 1);
  char *s = (char*) (new_header+1);
  strncpy(s, sv_str, h->len);
  s[h->len] = '\x0';
  strncpy(new_header->hdr, "SVH", 3);
  new_header->len = h->len;
  new_header->capacity = capacity;
  new_header->orig = new_header;
  return s;
}

#define DEFAULT_CAPACITY 64 
void sv_append(char** str, char* app)
{
  if (*str == NULL) {
    Str_Hdr h = (Str_Hdr) malloc(sizeof(struct StrHdr)+ DEFAULT_CAPACITY);
    strncpy(h->hdr, "SVH", 3);
    h->capacity = DEFAULT_CAPACITY;
    h->len = 0;
    *str =  (char*) (h + 1);
    h->orig = h;
    // strncpy(*str, "AAA", 3);
  }
  if (*app == '\x0') return;

  is_sv_str(*str) ;
  size_t len = strlen(app);
  Str_Hdr h = (Str_Hdr)*str-1;
  // printf("len: %zu, cap: %zu\n", h->len, h->capacity);
  size_t total = len + h->len;
  if (total + 1 >= h->capacity) {
    // printf("realloc\n");
    if (h->capacity*2 < total) h->capacity = total + 1;
    h = (Str_Hdr) realloc(h, sizeof(struct StrHdr) + h->capacity*2);
    h->capacity = h->capacity * 2;
    *str =  (char*)(h + 1);
    h->orig = h;
  }
  char *s = *str + h->len;
  strncpy(s, app, len);
  s[len] = 0; //End with '\x0'
  h->len = total;
}

void sv_free(char* s)
{
  // With sv_mod_strip_* is it impossible to find back the 
  // pointer to the header????
  Str_Hdr h = (Str_Hdr)s-1;
  free(h->orig);
  // if (h->orig) {
  //   free(h->orig);
  //
  // } else {
  //   free(h);
  // }
}


void sv_mod_strip_left(char* chars_to_strip, char **str)
{

  is_sv_str(*str);
  if (str == NULL || *str == NULL) assert(false);
  Str_Hdr h = (Str_Hdr)*str - 1;
  assert(h->orig != NULL);
  char *p = *str;
  while (*p != '\x0' && strchr(chars_to_strip, *p) != NULL) {
    char c = *p;
    while (*p == c && *p != '\x0')p++;
  }
  Str_Hdr new_hdr = (Str_Hdr)p - 1;
  memcpy(new_hdr, h, sizeof(*h));
  new_hdr->len -= (p-*str);
  *str = p;
}

char* sv_strip_left(char* chars_to_strip, char *str)
{
  is_sv_str(str);
  if (str == NULL) assert(false);
  // Str_Hdr h = (Str_Hdr)str-1;
  char *p = str;
  while (*p != '\x0' && strchr(chars_to_strip, *p) != NULL) {
    char c = *p;
    while (*p == c && *p != '\x0')p++;
  }
  // *str = *str + h->ltrim;
  char* new_str = NULL;
  sv_append(&new_str, p);
  return new_str;
}

void sv_mod_strip_right(char* chars_to_strip, char **str)
{
  is_sv_str(*str);
  if (str == NULL || *str == NULL) assert(false);
  Str_Hdr h = (Str_Hdr)*str - 1;
  assert(h->orig != NULL);
  char *p = *str + h->len - 1;
  while (p != *str && strchr(chars_to_strip, *p) != NULL) {
    char c = *p;
    while (*p == c) p--;
  }
  p++;
  *p = '\x0';
  h->len = p - *str;
}

char* sv_strip_right(char* chars_to_strip, char *str)
{
  is_sv_str(str);
  if (str == NULL ) assert(false);
  Str_Hdr h = (Str_Hdr)str-1;
  char *p = str + h->len - 1;
  while (p != str && strchr(chars_to_strip, *p) != NULL) {
    char c = *p;
    while (*p == c) p--;
  }
  size_t prev_len = h->len;
  h->len = p - str + 1;
  char* new_str = sv_copy(str);
  h->len = prev_len;
  // sv_append(&new_str, p);
  return new_str;
}
//
// Run tests after defining STRING_VIEW_TEST
//

#ifdef STRING_VIEW_TEST




#include <stdio.h>
#include <string.h>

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

void test_sv_append_read_whole_file()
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
  // printf("%s", whole_file);
  // printf("%s", sv_lines);
  sv_free(sv_lines);
  free(line);
}
int main(int argc, char *argv[])
{
  char* s = NULL; // = sv_init(10);
  printf("Test: Appending\n");
  sv_append(&s, "hello ");
  sv_append(&s, "world\n");
  assert(strcmp(s, "hello world\n") == 0);
  printf("%s", s);
  sv_free(s);

  printf("Test: Appending, read whole file\n");
  test_sv_append_read_whole_file();

  printf("\n\nTest: stripping\n");
  s = NULL;
  sv_append(&s, "  (**hello**)  ");
  char *s2 = sv_strip_left(" *(", s);
  char *s3 = sv_strip_right(" )*", s2);
  printf("|%s|\n", s);
  printf("|%s|\n", s2);
  printf("|%s|\n", s3);
  sv_free(s);
  sv_free(s2);

  // s= NULL;
  printf("\n\nTest: copy\n");
  char *s4 = sv_copy(s3);
  printf("copy |%s|\n", s4);
  assert(strcmp(s3, s4) == 0);
  sv_free(s4);
  sv_free(s3);

  printf("\n\nTest: sv_mod_strip_*\n");
  s = NULL;
  sv_append(&s, "  (**hello*))  ");
  printf("|%s|\n", s);
  sv_mod_strip_left("*( ",&s);
  printf("|%s|\n", s);
  sv_mod_strip_right("*) ",&s);
  printf("|%s|\n", s);
  sv_free(s);
  
  printf("\n\nTest: Format strings\n");
  char* title = NULL;
  sv_append(&title, "**title**");
  char* title2 = sv_format("'%d --%s-- %d'", 1001, title, 1002);
  printf("%s\n", title2);
  printf("len: %d", sv_len(title2));
  sv_free(title);
  sv_free(title2);

  // title = "  title  ";
  // sv_mod_strip_left(" ", &title);
  // sv_len(title);
  return EXIT_SUCCESS;
}
#endif // !STRING_VIEW_TEST
#endif // !STRING_VIEW_IMPLEMENTATION
#endif // !STRING_VIEW_H
