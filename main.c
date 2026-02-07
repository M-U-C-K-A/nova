/**
 * Nova Compiler - Main Entry Point
 */

#include "src/codegen.h"
#include "src/lexer.h"
#include "src/parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_file(const char *path) {
  FILE *file = fopen(path, "rb");
  if (!file) {
    fprintf(stderr, "Error: Could not open file '%s'\n", path);
    return NULL;
  }

  fseek(file, 0, SEEK_END);
  size_t size = ftell(file);
  rewind(file);

  char *buffer = malloc(size + 1);
  if (!buffer) {
    fprintf(stderr, "Error: Not enough memory to read '%s'\n", path);
    fclose(file);
    return NULL;
  }

  size_t read = fread(buffer, 1, size, file);
  buffer[read] = '\0';
  fclose(file);
  return buffer;
}

static void print_usage(const char *program) {
  printf("Nova Programming Language Compiler v0.1\n\n");
  printf("Usage: %s <command> [options] <file>\n\n", program);
  printf("Commands:\n");
  printf("  compile <file.nva>     Compile to C and build executable\n");
  printf("  build <file.nva>       Same as compile\n");
  printf("  run <file.nva>         Compile and run immediately\n");
  printf("  tokens <file.nva>      Print lexer tokens (debug)\n");
  printf("  ast <file.nva>         Print AST (debug)\n");
  printf("\nOptions:\n");
  printf("  -o <output>            Output file name\n");
  printf("  -c                     Generate C code only (no compile)\n");
  printf("  --help                 Show this help\n");
}

static int cmd_tokens(const char *filename) {
  char *source = read_file(filename);
  if (!source)
    return 1;

  Lexer lexer;
  lexer_init(&lexer, source);

  printf("=== Tokens for %s ===\n", filename);

  Token token;
  do {
    token = lexer_scan_token(&lexer);
    token_print(&token);
  } while (token.type != TOKEN_EOF);

  free(source);
  return 0;
}

static int cmd_ast(const char *filename) {
  char *source = read_file(filename);
  if (!source)
    return 1;

  Lexer lexer;
  lexer_init(&lexer, source);

  Parser parser;
  parser_init(&parser, &lexer);

  ASTProgram *program = parser_parse_program(&parser, filename);

  if (parser_had_error(&parser)) {
    fprintf(stderr, "Parse error: %s\n", parser_get_error(&parser));
    free(source);
    return 1;
  }

  ast_print(program);

  ast_program_free(program);
  free(source);
  return 0;
}

static int cmd_compile(const char *filename, const char *output, bool c_only) {
  char *source = read_file(filename);
  if (!source)
    return 1;

  // Generate output filename
  char c_file[256];
  char exe_file[256];

  if (output) {
    snprintf(exe_file, sizeof(exe_file), "%s", output);
    snprintf(c_file, sizeof(c_file), "%s.c", output);
  } else {
    // Remove .nova extension
    strncpy(c_file, filename, sizeof(c_file) - 1);
    char *dot = strrchr(c_file, '.');
    if (dot)
      *dot = '\0';
    strncpy(exe_file, c_file, sizeof(exe_file) - 1);
    strcat(c_file, ".c");
  }

  // Parse
  Lexer lexer;
  lexer_init(&lexer, source);

  Parser parser;
  parser_init(&parser, &lexer);

  ASTProgram *program = parser_parse_program(&parser, filename);

  if (parser_had_error(&parser)) {
    fprintf(stderr, "Parse error: %s\n", parser_get_error(&parser));
    free(source);
    return 1;
  }

  // Generate C code
  FILE *out = fopen(c_file, "w");
  if (!out) {
    fprintf(stderr, "Error: Could not create output file '%s'\n", c_file);
    ast_program_free(program);
    free(source);
    return 1;
  }

  CodeGenerator gen;
  codegen_init(&gen, out);

  if (!codegen_generate(&gen, program)) {
    fprintf(stderr, "Code generation error: %s\n", codegen_get_error(&gen));
    fclose(out);
    ast_program_free(program);
    free(source);
    return 1;
  }

  fclose(out);
  printf("Generated: %s\n", c_file);

  if (!c_only) {
    // Compile with GCC/Clang
    char cmd[1024];
    snprintf(cmd, sizeof(cmd),
             "cc -o %s %s runtime/nova_runtime.c runtime/nova_math.c "
             "runtime/nova_sort.c -Iruntime "
             "-O2 -Wall -lm",
             exe_file, c_file);

    printf("Compiling: %s\n", cmd);
    int result = system(cmd);

    if (result == 0) {
      printf("Built: %s\n", exe_file);
    } else {
      fprintf(stderr, "Compilation failed\n");
    }
  }

  ast_program_free(program);
  free(source);
  return 0;
}

static int cmd_run(const char *filename) {
  int result = cmd_compile(filename, NULL, false);
  if (result != 0)
    return result;

  // Get executable name
  char exe_file[256];
  strncpy(exe_file, filename, sizeof(exe_file) - 1);
  char *dot = strrchr(exe_file, '.');
  if (dot)
    *dot = '\0';

  printf("\n=== Running %s ===\n", exe_file);

  char cmd[512];
  snprintf(cmd, sizeof(cmd), "./%s", exe_file);
  return system(cmd);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage(argv[0]);
    return 1;
  }

  const char *command = argv[1];

  if (strcmp(command, "--help") == 0 || strcmp(command, "-h") == 0) {
    print_usage(argv[0]);
    return 0;
  }

  if (argc < 3) {
    fprintf(stderr, "Error: No input file specified\n");
    return 1;
  }

  const char *filename = argv[2];
  const char *output = NULL;
  bool c_only = false;

  // Parse options
  for (int i = 3; i < argc; i++) {
    if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
      output = argv[++i];
    } else if (strcmp(argv[i], "-c") == 0) {
      c_only = true;
    }
  }

  if (strcmp(command, "tokens") == 0) {
    return cmd_tokens(filename);
  } else if (strcmp(command, "ast") == 0) {
    return cmd_ast(filename);
  } else if (strcmp(command, "compile") == 0 || strcmp(command, "build") == 0) {
    return cmd_compile(filename, output, c_only);
  } else if (strcmp(command, "run") == 0) {
    return cmd_run(filename);
  } else {
    fprintf(stderr, "Unknown command: %s\n", command);
    print_usage(argv[0]);
    return 1;
  }
}
