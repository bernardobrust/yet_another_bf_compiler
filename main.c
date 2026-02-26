#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc == 1) {
    printf("File please\n");
    return 1;
  }

  unsigned char memory[16384] = {0};
  unsigned int data_pointer = 0, code_pointer = 0;

  char *filepath = argv[1];

  FILE *source = fopen(filepath, "rb");
  if (source == NULL) {
    printf("No files?\n");
    return 1;
  }

  fseek(source, 0, SEEK_END);
  long file_size = ftell(source);
  if (file_size < 0) {
    fclose(source);
    return 1;
  }
  fseek(source, 0, SEEK_SET);

  char *code = malloc(file_size + 1);

  size_t bytes_read = fread(code, 1, file_size, source);
  fclose(source);
  if (bytes_read != file_size) {
    perror("Error reading file");
    free(code);
    return 1;
  }
  code[file_size] = '\0';

  char current;
  unsigned depth;
  while (code_pointer < file_size) {
    current = code[code_pointer];
    switch (current) {
      case '>':
        ++data_pointer;
        ++code_pointer;
        break;

      case '<':
        --data_pointer;
        ++code_pointer;
        break;

      case '.':
        putchar(memory[data_pointer]);
        ++code_pointer;
        break;
      case ',':
        memory[data_pointer] = getchar();
        ++code_pointer;
        break;

      case '+':
        memory[data_pointer]++;
        ++code_pointer;
        break;

      case '-':
        memory[data_pointer]--;
        ++code_pointer;
        break;

      case '[':
        if (memory[data_pointer] == 0) {
          depth = 1;
          while (depth) {
            ++code_pointer;
            if (code[code_pointer] == '[')
              ++depth;
            else if (code[code_pointer] == ']')
              --depth;
          }
        }
        ++code_pointer;
        break;

      case ']':
        if (memory[data_pointer] != 0) {
          depth = 1;
          while (depth) {
            --code_pointer;
            if (code[code_pointer] == ']')
              ++depth;
            else if (code[code_pointer] == '[')
              --depth;
          }
        }
        ++code_pointer;
        break;

      default:
        ++code_pointer;
        break;
    }
  }
  printf("\n");

  free(code);

  return 0;
}
