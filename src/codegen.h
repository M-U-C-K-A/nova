/**
 * Nova Programming Language - Code Generator
 * Generates C code from AST
 */

#ifndef NOVA_CODEGEN_H
#define NOVA_CODEGEN_H

#include "ast.h"
#include <stdio.h>

// Simple symbol table for variable type tracking
#define MAX_VARS 256
typedef struct {
  char name[64];
  TypeKind type;
} VarEntry;

typedef struct {
  FILE *output;
  int indent_level;
  bool had_error;
  char error_message[512];
  bool needs_stdio;
  bool needs_stdlib;
  bool needs_string;
  bool needs_stdbool;
  bool needs_gc;
  // Variable type tracking
  VarEntry vars[MAX_VARS];
  int var_count;
} CodeGenerator;

void codegen_init(CodeGenerator *gen, FILE *output);
bool codegen_generate(CodeGenerator *gen, ASTProgram *program);
const char *codegen_get_error(CodeGenerator *gen);

#endif // NOVA_CODEGEN_H
