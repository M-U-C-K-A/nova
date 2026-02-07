/**
 * Nova Programming Language - AST Implementation
 */

#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// Memory Helpers
// ============================================================================

static char *str_dup(const char *str) {
  if (!str)
    return NULL;
  size_t len = strlen(str) + 1;
  char *copy = malloc(len);
  if (copy)
    memcpy(copy, str, len);
  return copy;
}

// ============================================================================
// Type Functions
// ============================================================================

ASTType *ast_type_primitive(TypeKind kind, int line, int column) {
  ASTType *type = malloc(sizeof(ASTType));
  type->kind = kind;
  type->name = NULL;
  type->element_type = NULL;
  type->param_types = NULL;
  type->param_count = 0;
  type->return_type = NULL;
  type->bit_size = 0; // 0 = default size
  type->line = line;
  type->column = column;
  return type;
}

ASTType *ast_type_class(const char *name, int line, int column) {
  ASTType *type = malloc(sizeof(ASTType));
  type->kind = TYPE_CLASS;
  type->name = str_dup(name);
  type->element_type = NULL;
  type->param_types = NULL;
  type->param_count = 0;
  type->return_type = NULL;
  type->bit_size = 0;
  type->line = line;
  type->column = column;
  return type;
}

ASTType *ast_type_array(ASTType *element_type, int line, int column) {
  ASTType *type = malloc(sizeof(ASTType));
  type->kind = TYPE_ARRAY;
  type->name = NULL;
  type->element_type = element_type;
  type->param_types = NULL;
  type->param_count = 0;
  type->return_type = NULL;
  type->bit_size = 0;
  type->line = line;
  type->column = column;
  return type;
}

ASTType *ast_type_nullable(ASTType *inner_type, int line, int column) {
  ASTType *type = malloc(sizeof(ASTType));
  type->kind = TYPE_NULLABLE;
  type->name = NULL;
  type->element_type = inner_type;
  type->param_types = NULL;
  type->param_count = 0;
  type->return_type = NULL;
  type->bit_size = 0;
  type->line = line;
  type->column = column;
  return type;
}

void ast_type_free(ASTType *type) {
  if (!type)
    return;
  free(type->name);
  ast_type_free(type->element_type);
  for (int i = 0; i < type->param_count; i++) {
    ast_type_free(type->param_types[i]);
  }
  free(type->param_types);
  ast_type_free(type->return_type);
  free(type);
}

// ============================================================================
// Expression Functions
// ============================================================================

static ASTExpr *make_expr(ExprKind kind, int line, int column) {
  ASTExpr *expr = malloc(sizeof(ASTExpr));
  memset(expr, 0, sizeof(ASTExpr));
  expr->kind = kind;
  expr->resolved_type = NULL;
  expr->line = line;
  expr->column = column;
  return expr;
}

ASTExpr *ast_expr_int(long long value, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_INT_LITERAL, line, column);
  expr->as.int_value = value;
  return expr;
}

ASTExpr *ast_expr_float(double value, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_FLOAT_LITERAL, line, column);
  expr->as.float_value = value;
  return expr;
}

ASTExpr *ast_expr_string(const char *value, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_STRING_LITERAL, line, column);
  expr->as.string_value = str_dup(value);
  return expr;
}

ASTExpr *ast_expr_char(char value, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_CHAR_LITERAL, line, column);
  expr->as.char_value = value;
  return expr;
}

ASTExpr *ast_expr_bool(bool value, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_BOOL_LITERAL, line, column);
  expr->as.bool_value = value;
  return expr;
}

ASTExpr *ast_expr_null(int line, int column) {
  return make_expr(EXPR_NULL_LITERAL, line, column);
}

ASTExpr *ast_expr_identifier(const char *name, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_IDENTIFIER, line, column);
  expr->as.identifier.name = str_dup(name);
  return expr;
}

ASTExpr *ast_expr_binary(BinaryOp op, ASTExpr *left, ASTExpr *right, int line,
                         int column) {
  ASTExpr *expr = make_expr(EXPR_BINARY, line, column);
  expr->as.binary.op = op;
  expr->as.binary.left = left;
  expr->as.binary.right = right;
  return expr;
}

ASTExpr *ast_expr_unary(UnaryOp op, ASTExpr *operand, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_UNARY, line, column);
  expr->as.unary.op = op;
  expr->as.unary.operand = operand;
  return expr;
}

ASTExpr *ast_expr_call(ASTExpr *callee, ASTExpr **args, int arg_count, int line,
                       int column) {
  ASTExpr *expr = make_expr(EXPR_CALL, line, column);
  expr->as.call.callee = callee;
  expr->as.call.args = args;
  expr->as.call.arg_count = arg_count;
  return expr;
}

ASTExpr *ast_expr_new_instance(const char *class_name, ASTExpr **args,
                               int arg_count, int line, int column) {
  ASTExpr *expr = make_expr(EXPR_NEW, line, column);
  expr->as.new_expr.class_name = str_dup(class_name);
  expr->as.new_expr.args = args;
  expr->as.new_expr.arg_count = arg_count;
  return expr;
}

// Alias for header compatibility
ASTExpr *ast_expr_new(const char *class_name, ASTExpr **args, int arg_count,
                      int line, int column) {
  return ast_expr_new_instance(class_name, args, arg_count, line, column);
}

void ast_expr_free(ASTExpr *expr) {
  if (!expr)
    return;

  switch (expr->kind) {
  case EXPR_STRING_LITERAL:
    free(expr->as.string_value);
    break;
  case EXPR_IDENTIFIER:
    free(expr->as.identifier.name);
    break;
  case EXPR_BINARY:
    ast_expr_free(expr->as.binary.left);
    ast_expr_free(expr->as.binary.right);
    break;
  case EXPR_UNARY:
    ast_expr_free(expr->as.unary.operand);
    break;
  case EXPR_CALL:
    ast_expr_free(expr->as.call.callee);
    for (int i = 0; i < expr->as.call.arg_count; i++) {
      ast_expr_free(expr->as.call.args[i]);
    }
    free(expr->as.call.args);
    break;
  case EXPR_NEW:
    free(expr->as.new_expr.class_name);
    for (int i = 0; i < expr->as.new_expr.arg_count; i++) {
      ast_expr_free(expr->as.new_expr.args[i]);
    }
    free(expr->as.new_expr.args);
    break;
  default:
    break;
  }

  ast_type_free(expr->resolved_type);
  free(expr);
}

// ============================================================================
// Statement Functions
// ============================================================================

static ASTStmt *ast_stmt_new(StmtKind kind, int line, int column) {
  ASTStmt *stmt = malloc(sizeof(ASTStmt));
  memset(stmt, 0, sizeof(ASTStmt));
  stmt->kind = kind;
  stmt->line = line;
  stmt->column = column;
  return stmt;
}

ASTStmt *ast_stmt_expr(ASTExpr *expr, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_EXPR, line, column);
  stmt->as.expr.expr = expr;
  return stmt;
}

ASTStmt *ast_stmt_var(const char *name, ASTType *type, ASTExpr *init,
                      bool is_const, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_VAR, line, column);
  stmt->as.var.name = str_dup(name);
  stmt->as.var.type = type;
  stmt->as.var.initializer = init;
  stmt->as.var.is_const = is_const;
  return stmt;
}

ASTStmt *ast_stmt_block(ASTStmt **statements, int count, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_BLOCK, line, column);
  stmt->as.block.statements = statements;
  stmt->as.block.statement_count = count;
  return stmt;
}

ASTStmt *ast_stmt_if(ASTExpr *cond, ASTStmt *then_br, ASTStmt *else_br,
                     int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_IF, line, column);
  stmt->as.if_stmt.condition = cond;
  stmt->as.if_stmt.then_branch = then_br;
  stmt->as.if_stmt.else_branch = else_br;
  return stmt;
}

ASTStmt *ast_stmt_while(ASTExpr *cond, ASTStmt *body, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_WHILE, line, column);
  stmt->as.while_stmt.condition = cond;
  stmt->as.while_stmt.body = body;
  return stmt;
}

ASTStmt *ast_stmt_for(ASTStmt *init, ASTExpr *cond, ASTExpr *update,
                      ASTStmt *body, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_FOR, line, column);
  stmt->as.for_stmt.initializer = init;
  stmt->as.for_stmt.condition = cond;
  stmt->as.for_stmt.update = update;
  stmt->as.for_stmt.body = body;
  return stmt;
}

ASTStmt *ast_stmt_return(ASTExpr *value, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_RETURN, line, column);
  stmt->as.return_stmt.value = value;
  return stmt;
}

ASTStmt *ast_stmt_break(int line, int column) {
  return ast_stmt_new(STMT_BREAK, line, column);
}

ASTStmt *ast_stmt_continue(int line, int column) {
  return ast_stmt_new(STMT_CONTINUE, line, column);
}

ASTStmt *ast_stmt_switch(ASTExpr *expr, ASTExpr **case_values,
                         ASTStmt **case_bodies, int case_count,
                         ASTStmt *default_body, int line, int column) {
  ASTStmt *stmt = ast_stmt_new(STMT_SWITCH, line, column);
  stmt->as.switch_stmt.expr = expr;
  stmt->as.switch_stmt.case_values = case_values;
  stmt->as.switch_stmt.case_bodies = case_bodies;
  stmt->as.switch_stmt.case_count = case_count;
  stmt->as.switch_stmt.default_body = default_body;
  return stmt;
}

void ast_stmt_free(ASTStmt *stmt) {
  if (!stmt)
    return;

  switch (stmt->kind) {
  case STMT_EXPR:
    ast_expr_free(stmt->as.expr.expr);
    break;
  case STMT_VAR:
    free(stmt->as.var.name);
    ast_type_free(stmt->as.var.type);
    ast_expr_free(stmt->as.var.initializer);
    break;
  case STMT_BLOCK:
    for (int i = 0; i < stmt->as.block.statement_count; i++) {
      ast_stmt_free(stmt->as.block.statements[i]);
    }
    free(stmt->as.block.statements);
    break;
  case STMT_IF:
    ast_expr_free(stmt->as.if_stmt.condition);
    ast_stmt_free(stmt->as.if_stmt.then_branch);
    ast_stmt_free(stmt->as.if_stmt.else_branch);
    break;
  case STMT_WHILE:
    ast_expr_free(stmt->as.while_stmt.condition);
    ast_stmt_free(stmt->as.while_stmt.body);
    break;
  case STMT_FOR:
    ast_stmt_free(stmt->as.for_stmt.initializer);
    ast_expr_free(stmt->as.for_stmt.condition);
    ast_expr_free(stmt->as.for_stmt.update);
    ast_stmt_free(stmt->as.for_stmt.body);
    break;
  case STMT_SWITCH:
    ast_expr_free(stmt->as.switch_stmt.expr);
    for (int i = 0; i < stmt->as.switch_stmt.case_count; i++) {
      ast_expr_free(stmt->as.switch_stmt.case_values[i]);
      ast_stmt_free(stmt->as.switch_stmt.case_bodies[i]);
    }
    free(stmt->as.switch_stmt.case_values);
    free(stmt->as.switch_stmt.case_bodies);
    ast_stmt_free(stmt->as.switch_stmt.default_body);
    break;
  case STMT_RETURN:
    ast_expr_free(stmt->as.return_stmt.value);
    break;
  default:
    break;
  }

  free(stmt);
}

// ============================================================================
// Declaration Functions
// ============================================================================

ASTDecl *ast_decl_function(const char *name, char **param_names,
                           ASTType **param_types, int param_count,
                           ASTType *return_type, ASTStmt *body, bool is_public,
                           int line, int column) {
  ASTDecl *decl = malloc(sizeof(ASTDecl));
  decl->kind = DECL_FUNCTION;
  decl->line = line;
  decl->column = column;
  decl->as.function.name = str_dup(name);
  decl->as.function.param_names = param_names;
  decl->as.function.param_types = param_types;
  decl->as.function.param_count = param_count;
  decl->as.function.return_type = return_type;
  decl->as.function.body = body;
  decl->as.function.is_public = is_public;
  return decl;
}

ASTDecl *ast_decl_import(const char *module_path, int line, int column) {
  ASTDecl *decl = malloc(sizeof(ASTDecl));
  decl->kind = DECL_IMPORT;
  decl->line = line;
  decl->column = column;
  decl->as.import.module_path = str_dup(module_path);
  return decl;
}

void ast_decl_free(ASTDecl *decl) {
  if (!decl)
    return;

  switch (decl->kind) {
  case DECL_FUNCTION:
    free(decl->as.function.name);
    for (int i = 0; i < decl->as.function.param_count; i++) {
      free(decl->as.function.param_names[i]);
      ast_type_free(decl->as.function.param_types[i]);
    }
    free(decl->as.function.param_names);
    free(decl->as.function.param_types);
    ast_type_free(decl->as.function.return_type);
    ast_stmt_free(decl->as.function.body);
    break;
  case DECL_IMPORT:
    free(decl->as.import.module_path);
    break;
  default:
    break;
  }

  free(decl);
}

// ============================================================================
// Program Functions
// ============================================================================

ASTProgram *ast_program_new(const char *filename) {
  ASTProgram *program = malloc(sizeof(ASTProgram));
  program->declarations = NULL;
  program->declaration_count = 0;
  program->filename = str_dup(filename);
  return program;
}

void ast_program_add_decl(ASTProgram *program, ASTDecl *decl) {
  program->declaration_count++;
  program->declarations = realloc(
      program->declarations, sizeof(ASTDecl *) * program->declaration_count);
  program->declarations[program->declaration_count - 1] = decl;
}

void ast_program_free(ASTProgram *program) {
  if (!program)
    return;

  for (int i = 0; i < program->declaration_count; i++) {
    ast_decl_free(program->declarations[i]);
  }
  free(program->declarations);
  free(program->filename);
  free(program);
}

// ============================================================================
// Debug Printing
// ============================================================================

static void print_indent(int depth) {
  for (int i = 0; i < depth; i++) {
    printf("  ");
  }
}

static const char *type_to_string(ASTType *type) {
  if (!type)
    return "auto";
  switch (type->kind) {
  case TYPE_INT:
    return "int";
  case TYPE_FLOAT:
    return "float";
  case TYPE_BOOL:
    return "bool";
  case TYPE_CHAR:
    return "char";
  case TYPE_STRING:
    return "string";
  case TYPE_VOID:
    return "void";
  case TYPE_CLASS:
    return type->name;
  default:
    return "unknown";
  }
}

static void print_expr(ASTExpr *expr, int depth);

static void print_stmt(ASTStmt *stmt, int depth) {
  if (!stmt)
    return;

  print_indent(depth);
  switch (stmt->kind) {
  case STMT_EXPR:
    printf("ExprStmt:\n");
    print_expr(stmt->as.expr.expr, depth + 1);
    break;
  case STMT_VAR:
    printf("VarDecl: %s : %s\n", stmt->as.var.name,
           type_to_string(stmt->as.var.type));
    if (stmt->as.var.initializer) {
      print_expr(stmt->as.var.initializer, depth + 1);
    }
    break;
  case STMT_BLOCK:
    printf("Block:\n");
    for (int i = 0; i < stmt->as.block.statement_count; i++) {
      print_stmt(stmt->as.block.statements[i], depth + 1);
    }
    break;
  case STMT_IF:
    printf("If:\n");
    print_indent(depth + 1);
    printf("Condition:\n");
    print_expr(stmt->as.if_stmt.condition, depth + 2);
    print_indent(depth + 1);
    printf("Then:\n");
    print_stmt(stmt->as.if_stmt.then_branch, depth + 2);
    if (stmt->as.if_stmt.else_branch) {
      print_indent(depth + 1);
      printf("Else:\n");
      print_stmt(stmt->as.if_stmt.else_branch, depth + 2);
    }
    break;
  case STMT_WHILE:
    printf("While:\n");
    print_expr(stmt->as.while_stmt.condition, depth + 1);
    print_stmt(stmt->as.while_stmt.body, depth + 1);
    break;
  case STMT_RETURN:
    printf("Return:\n");
    if (stmt->as.return_stmt.value) {
      print_expr(stmt->as.return_stmt.value, depth + 1);
    }
    break;
  default:
    printf("Statement\n");
  }
}

static void print_expr(ASTExpr *expr, int depth) {
  if (!expr)
    return;

  print_indent(depth);
  switch (expr->kind) {
  case EXPR_INT_LITERAL:
    printf("Int: %lld\n", expr->as.int_value);
    break;
  case EXPR_FLOAT_LITERAL:
    printf("Float: %f\n", expr->as.float_value);
    break;
  case EXPR_STRING_LITERAL:
    printf("String: \"%s\"\n", expr->as.string_value);
    break;
  case EXPR_BOOL_LITERAL:
    printf("Bool: %s\n", expr->as.bool_value ? "true" : "false");
    break;
  case EXPR_IDENTIFIER:
    printf("Identifier: %s\n", expr->as.identifier.name);
    break;
  case EXPR_BINARY:
    printf("Binary:\n");
    print_expr(expr->as.binary.left, depth + 1);
    print_expr(expr->as.binary.right, depth + 1);
    break;
  case EXPR_CALL:
    printf("Call:\n");
    print_expr(expr->as.call.callee, depth + 1);
    for (int i = 0; i < expr->as.call.arg_count; i++) {
      print_expr(expr->as.call.args[i], depth + 1);
    }
    break;
  default:
    printf("Expr\n");
  }
}

void ast_print(ASTProgram *program) {
  printf("=== AST for %s ===\n", program->filename);

  for (int i = 0; i < program->declaration_count; i++) {
    ASTDecl *decl = program->declarations[i];

    switch (decl->kind) {
    case DECL_FUNCTION:
      printf("Function: %s\n", decl->as.function.name);
      printf("  Return: %s\n", type_to_string(decl->as.function.return_type));
      printf("  Params: %d\n", decl->as.function.param_count);
      print_stmt(decl->as.function.body, 1);
      break;
    case DECL_IMPORT:
      printf("Import: %s\n", decl->as.import.module_path);
      break;
    default:
      printf("Declaration\n");
    }
    printf("\n");
  }
}
