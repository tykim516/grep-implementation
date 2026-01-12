// GREP (Global Regular Expression Print)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long int get_file_size(FILE *file) {
  fseek(file, 0, SEEK_END);
  long int size = ftell(file);
  fseek(file, 0, SEEK_SET); // Removing this line, does not move the seek indicator to the start of the file
  printf("File size: %ld\n", size);
  return size;
}

int count_lines(FILE *file) {
  int lines = 1;
  char ch;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == '\n')
        lines++;
  }
  printf("Lines: %d\n", lines);
  return lines;
}

// "void" keyword indicates tha a function either returns no value or accepts no parameters
void search_pattern(FILE *file, const char *pattern) {
// Creates a variable line, which is an array of 1024 "char" elements  
  char line[1024];
  int line_number = 1;

// Common way to read a file, line-by-line
// Stores characters in the buffer variable line
// Maximum number of characters defined by sizeof(line)
// "file" represents a pointer to the file to be streamed
  while (fgets(line, sizeof(line), file)) {

    // Searches for first instance of pattern in line
    if (strstr(line, pattern)) {
      printf("Line %d: %s", line_number, line);
    }
    line_number++;
  }
}

// argv[] represents an array of command line strings
int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <pattern> <filename>\n", argv[0]);
    return 1;
  }

// Read file into file pointer variable
  FILE *file = fopen(argv[2], "r");
  if (!file) {
    fprintf(stderr, "Error opening file: %s\n", argv[2]);
    return 1;
  }

  get_file_size(file);
  count_lines(file);

  printf("Simple search\n");
  search_pattern(file, argv[1]);
  fclose(file);
  return 0;
}


