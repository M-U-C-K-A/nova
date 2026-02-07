/**
 * Nova Programming Language - Code Generator Implementation
 */

#include "codegen.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static void emit(CodeGenerator *gen, const char *format, ...);
static void emit_indent(CodeGenerator *gen);
static void gen_expr(CodeGenerator *gen, ASTExpr *expr);
static void gen_stmt(CodeGenerator *gen, ASTStmt *stmt);
static void gen_decl(CodeGenerator *gen, ASTDecl *decl);

// Variable type tracking helpers
static void register_var(CodeGenerator *gen, const char *name, TypeKind type) {
  if (gen->var_count < MAX_VARS) {
    strncpy(gen->vars[gen->var_count].name, name, 63);
    gen->vars[gen->var_count].name[63] = '\0';
    gen->vars[gen->var_count].type = type;
    gen->var_count++;
  }
}

static TypeKind lookup_var_type(CodeGenerator *gen, const char *name) {
  for (int i = gen->var_count - 1; i >= 0; i--) {
    if (strcmp(gen->vars[i].name, name) == 0) {
      return gen->vars[i].type;
    }
  }
  return TYPE_INT; // fallback
}

// Helper: detect type of expression for print/log dispatch
static const char *detect_value_type(ASTExpr *arg, CodeGenerator *gen) {
  if (!arg)
    return "str";
  if (arg->kind == EXPR_INT_LITERAL)
    return "int";
  if (arg->kind == EXPR_FLOAT_LITERAL)
    return "float";
  if (arg->kind == EXPR_BOOL_LITERAL)
    return "bool";
  if (arg->kind == EXPR_STRING_LITERAL)
    return "str";
  if (arg->kind == EXPR_ARRAY)
    return "array_int";
  if (arg->kind == EXPR_IDENTIFIER) {
    TypeKind vtype = lookup_var_type(gen, arg->as.identifier.name);
    switch (vtype) {
    case TYPE_INT:
      return "int";
    case TYPE_FLOAT:
      return "float";
    case TYPE_BOOL:
      return "bool";
    case TYPE_STRING:
      return "str";
    case TYPE_ARRAY:
      return "array_int";
    default:
      return "int";
    }
  }
  if (arg->kind == EXPR_CALL && arg->as.call.callee &&
      arg->as.call.callee->kind == EXPR_IDENTIFIER) {
    const char *fn = arg->as.call.callee->as.identifier.name;
    if (strncmp(fn, "nova_", 5) == 0)
      return "float";
  }
  return "str";
}

// Helper: check if arg is a SORT_* algorithm constant
static bool is_sort_algo_arg(ASTExpr *arg) {
  return arg && arg->kind == EXPR_IDENTIFIER &&
         strncmp(arg->as.identifier.name, "SORT_", 5) == 0;
}

// Helper: check if arg is COLOR_*
static bool is_color_arg(ASTExpr *arg) {
  return arg && arg->kind == EXPR_IDENTIFIER &&
         strncmp(arg->as.identifier.name, "COLOR_", 6) == 0;
}

// Helper: check if arg is DATE_*
static bool is_date_arg(ASTExpr *arg) {
  return arg && arg->kind == EXPR_IDENTIFIER &&
         strncmp(arg->as.identifier.name, "DATE_", 5) == 0;
}

// ============================================================================
// Helper Functions
// ============================================================================

static void emit(CodeGenerator *gen, const char *format, ...) {
  va_list args;
  va_start(args, format);
  vfprintf(gen->output, format, args);
  va_end(args);
}

// Helper: emit a string with proper C escaping
static void emit_escaped_string(CodeGenerator *gen, const char *str) {
  while (*str) {
    switch (*str) {
    case '\n':
      fprintf(gen->output, "\\n");
      break;
    case '\r':
      fprintf(gen->output, "\\r");
      break;
    case '\t':
      fprintf(gen->output, "\\t");
      break;
    case '\\':
      fprintf(gen->output, "\\\\");
      break;
    case '"':
      fprintf(gen->output, "\\\"");
      break;
    default:
      fputc(*str, gen->output);
      break;
    }
    str++;
  }
}

static void emit_indent(CodeGenerator *gen) {
  for (int i = 0; i < gen->indent_level; i++) {
    fprintf(gen->output, "    ");
  }
}

static const char *type_to_c(ASTType *type) {
  if (!type)
    return "void";
  switch (type->kind) {
  case TYPE_INT:
    // Handle sized integers
    if (type->bit_size > 0) {
      if (type->bit_size <= 1)
        return "bool"; // int[1] -> bool
      if (type->bit_size <= 8)
        return "int8_t"; // int[8] -> int8_t
      if (type->bit_size <= 16)
        return "int16_t"; // int[16] -> int16_t
      if (type->bit_size <= 32)
        return "int32_t"; // int[32] -> int32_t
      return "int64_t";   // int[64] -> int64_t
    }
    return "int64_t"; // default int -> int64_t
  case TYPE_FLOAT:
    return "double";
  case TYPE_BOOL:
    return "bool";
  case TYPE_CHAR:
    return "char";
  case TYPE_STRING:
    return "NovaString*";
  case TYPE_VOID:
    return "void";
  case TYPE_ARRAY:
    // For int[] -> int64_t*, float[] -> double*, etc.
    if (type->element_type) {
      switch (type->element_type->kind) {
      case TYPE_INT:
        return "int64_t*";
      case TYPE_FLOAT:
        return "double*";
      case TYPE_BOOL:
        return "bool*";
      case TYPE_CHAR:
        return "char*";
      default:
        return "void*";
      }
    }
    return "void*";
  default:
    return "void*";
  }
}

// ============================================================================
// Expression Generation
// ============================================================================

static void gen_expr(CodeGenerator *gen, ASTExpr *expr) {
  if (!expr)
    return;

  switch (expr->kind) {
  case EXPR_INT_LITERAL:
    emit(gen, "%lld", expr->as.int_value);
    break;

  case EXPR_FLOAT_LITERAL:
    emit(gen, "%f", expr->as.float_value);
    break;

  case EXPR_STRING_LITERAL:
    gen->needs_gc = true;
    emit(gen, "nova_string_new(\"");
    emit_escaped_string(gen, expr->as.string_value);
    emit(gen, "\")");
    break;

  case EXPR_CHAR_LITERAL:
    emit(gen, "'%c'", expr->as.char_value);
    break;

  case EXPR_BOOL_LITERAL:
    emit(gen, "%s", expr->as.bool_value ? "true" : "false");
    break;

  case EXPR_NULL_LITERAL:
    emit(gen, "NULL");
    break;

  case EXPR_IDENTIFIER:
    emit(gen, "%s", expr->as.identifier.name);
    break;

  case EXPR_BINARY: {
    gen_expr(gen, expr->as.binary.left);
    switch (expr->as.binary.op) {
    case BINOP_ADD:
      emit(gen, " + ");
      break;
    case BINOP_SUB:
      emit(gen, " - ");
      break;
    case BINOP_MUL:
      emit(gen, " * ");
      break;
    case BINOP_DIV:
      emit(gen, " / ");
      break;
    case BINOP_MOD:
      emit(gen, " %% ");
      break;
    case BINOP_EQ:
      emit(gen, " == ");
      break;
    case BINOP_NE:
      emit(gen, " != ");
      break;
    case BINOP_LT:
      emit(gen, " < ");
      break;
    case BINOP_LE:
      emit(gen, " <= ");
      break;
    case BINOP_GT:
      emit(gen, " > ");
      break;
    case BINOP_GE:
      emit(gen, " >= ");
      break;
    case BINOP_AND:
      emit(gen, " && ");
      break;
    case BINOP_OR:
      emit(gen, " || ");
      break;
    default:
      break;
    }
    gen_expr(gen, expr->as.binary.right);
    break;
  }

  case EXPR_UNARY:
    switch (expr->as.unary.op) {
    case UNOP_NEG:
      emit(gen, "-");
      break;
    case UNOP_NOT:
      emit(gen, "!");
      break;
    case UNOP_BIT_NOT:
      emit(gen, "~");
      break;
    default:
      break;
    }
    gen_expr(gen, expr->as.unary.operand);
    break;

  case EXPR_CALL: {
    // Check for special function dispatching (log, print with flexible args)
    ASTExpr *callee = expr->as.call.callee;
    bool handled = false;

    if (callee && callee->kind == EXPR_IDENTIFIER) {
      const char *fname = callee->as.identifier.name;
      int argc = expr->as.call.arg_count;

      // Handle print() and log() with flexible arguments
      if ((strcmp(fname, "print") == 0 || strcmp(fname, "log") == 0) &&
          argc >= 1) {
        handled = true;

        const char *type_prefix = detect_value_type(expr->as.call.args[0], gen);
        bool has_date = false;
        bool has_color = false;
        int date_idx = -1, color_idx = -1;

        // Scan remaining arguments for DATE_* and COLOR_*
        for (int i = 1; i < argc; i++) {
          if (is_date_arg(expr->as.call.args[i])) {
            has_date = true;
            date_idx = i;
          } else if (is_color_arg(expr->as.call.args[i])) {
            has_color = true;
            color_idx = i;
          }
        }

        // Generate appropriate function call
        if (strcmp(fname, "print") == 0) {
          // print uses different naming: print_int, print_float, println (for
          // str)
          if (strcmp(type_prefix, "str") == 0) {
            if (has_date && has_color) {
              emit(gen, "log_str_dc("); // print with date+color -> use log
            } else if (has_date) {
              emit(gen, "log_str_d(");
            } else if (has_color) {
              emit(gen, "println_c(");
            } else {
              emit(gen, "println(");
            }
          } else {
            if (has_date && has_color) {
              emit(gen, "log_%s_dc(", type_prefix);
            } else if (has_date) {
              emit(gen, "log_%s_d(", type_prefix);
            } else if (has_color) {
              emit(gen, "print_%s_c(", type_prefix);
            } else {
              emit(gen, "print_%s(", type_prefix);
            }
          }
        } else {
          // log() always uses log_* variants
          if (has_date && has_color) {
            emit(gen, "log_%s_dc(", type_prefix);
          } else if (has_date) {
            emit(gen, "log_%s_d(", type_prefix);
          } else if (has_color) {
            emit(gen, "log_%s_c(", type_prefix);
          } else {
            emit(gen, "log_%s(", type_prefix);
          }
        }

        // Emit arguments in correct order: value, [length for arrays], [date],
        // [color]
        gen_expr(gen, expr->as.call.args[0]); // value

        // For arrays, add length parameter
        if (strcmp(type_prefix, "array_int") == 0) {
          ASTExpr *arr_arg = expr->as.call.args[0];
          if (arr_arg->kind == EXPR_IDENTIFIER) {
            emit(gen, ", %s_len", arr_arg->as.identifier.name);
          } else {
            emit(gen, ", 0");
          }
        }

        if (has_date) {
          emit(gen, ", ");
          gen_expr(gen, expr->as.call.args[date_idx]);
        }
        if (has_color) {
          emit(gen, ", ");
          gen_expr(gen, expr->as.call.args[color_idx]);
        }
        emit(gen, ")");
      }
      // Handle sort(input, output, ALGO) with length
      else if (strcmp(fname, "sort") == 0 && argc == 3) {
        handled = true;
        // sort(nums, output, SORT_*) -> sort(nums, output, nums_len, SORT_*)
        ASTExpr *input_arg = expr->as.call.args[0];
        emit(gen, "sort(");
        gen_expr(gen, input_arg);
        emit(gen, ", ");
        gen_expr(gen, expr->as.call.args[1]);
        emit(gen, ", ");
        // Add length parameter
        if (input_arg->kind == EXPR_IDENTIFIER) {
          emit(gen, "%s_len, ", input_arg->as.identifier.name);
        } else {
          emit(gen, "0, ");
        }
        gen_expr(gen, expr->as.call.args[2]); // algorithm
        emit(gen, ")");
      }
      // Legacy support for explicit function calls
      else if (strcmp(fname, "println") == 0 && argc >= 1) {
        handled = true;
        if (argc == 2 && is_color_arg(expr->as.call.args[1])) {
          emit(gen, "println_c(");
        } else {
          emit(gen, "println(");
        }
      }
    }

    if (!handled) {
      gen_expr(gen, expr->as.call.callee);
      emit(gen, "(");
      for (int i = 0; i < expr->as.call.arg_count; i++) {
        if (i > 0)
          emit(gen, ", ");
        gen_expr(gen, expr->as.call.args[i]);
      }
      emit(gen, ")");
    }
    break;
  }

  case EXPR_ASSIGN:
    gen_expr(gen, expr->as.assign.target);
    emit(gen, " = ");
    gen_expr(gen, expr->as.assign.value);
    break;

  case EXPR_ARRAY:
    // C compound literal for array
    emit(gen, "(int64_t[]){");
    for (int i = 0; i < expr->as.array.element_count; i++) {
      if (i > 0)
        emit(gen, ", ");
      gen_expr(gen, expr->as.array.elements[i]);
    }
    emit(gen, "}");
    break;

  case EXPR_INDEX:
    gen_expr(gen, expr->as.index.array);
    emit(gen, "[");
    gen_expr(gen, expr->as.index.index);
    emit(gen, "]");
    break;

  default:
    emit(gen, "/* unsupported expr */");
  }
}

// ============================================================================
// Statement Generation
// ============================================================================

static void gen_stmt(CodeGenerator *gen, ASTStmt *stmt) {
  if (!stmt)
    return;

  switch (stmt->kind) {
  case STMT_EXPR:
    emit_indent(gen);
    gen_expr(gen, stmt->as.expr.expr);
    emit(gen, ";\n");
    break;

  case STMT_VAR: {
    emit_indent(gen);
    const char *type_str = type_to_c(stmt->as.var.type);

    // Special handling for arrays - also generate length variable
    if (stmt->as.var.type && stmt->as.var.type->kind == TYPE_ARRAY) {
      emit(gen, "%s %s", type_str, stmt->as.var.name);
      if (stmt->as.var.initializer &&
          stmt->as.var.initializer->kind == EXPR_ARRAY) {
        int len = stmt->as.var.initializer->as.array.element_count;
        emit(gen, " = ");
        gen_expr(gen, stmt->as.var.initializer);
        emit(gen, ";\n");
        // Generate length variable
        emit_indent(gen);
        emit(gen, "size_t %s_len = %d;\n", stmt->as.var.name, len);
      } else {
        emit(gen, ";\n");
        emit_indent(gen);
        emit(gen, "size_t %s_len = 0;\n", stmt->as.var.name);
      }
    } else {
      emit(gen, "%s %s", type_str, stmt->as.var.name);
      if (stmt->as.var.initializer) {
        emit(gen, " = ");
        gen_expr(gen, stmt->as.var.initializer);
      }
      emit(gen, ";\n");
    }
    // Track variable type for print() dispatch
    if (stmt->as.var.type) {
      register_var(gen, stmt->as.var.name, stmt->as.var.type->kind);
    }
    break;
  }

  case STMT_BLOCK:
    emit_indent(gen);
    emit(gen, "{\n");
    gen->indent_level++;
    for (int i = 0; i < stmt->as.block.statement_count; i++) {
      gen_stmt(gen, stmt->as.block.statements[i]);
    }
    gen->indent_level--;
    emit_indent(gen);
    emit(gen, "}\n");
    break;

  case STMT_IF:
    emit_indent(gen);
    emit(gen, "if (");
    gen_expr(gen, stmt->as.if_stmt.condition);
    emit(gen, ") ");
    if (stmt->as.if_stmt.then_branch->kind != STMT_BLOCK) {
      emit(gen, "{\n");
      gen->indent_level++;
      gen_stmt(gen, stmt->as.if_stmt.then_branch);
      gen->indent_level--;
      emit_indent(gen);
      emit(gen, "}");
    } else {
      gen_stmt(gen, stmt->as.if_stmt.then_branch);
    }
    if (stmt->as.if_stmt.else_branch) {
      emit(gen, " else ");
      gen_stmt(gen, stmt->as.if_stmt.else_branch);
    }
    break;

  case STMT_WHILE:
    emit_indent(gen);
    emit(gen, "while (");
    gen_expr(gen, stmt->as.while_stmt.condition);
    emit(gen, ") ");
    gen_stmt(gen, stmt->as.while_stmt.body);
    break;

  case STMT_FOR:
    emit_indent(gen);
    emit(gen, "for (");
    if (stmt->as.for_stmt.initializer) {
      // Handle var decl specially
      if (stmt->as.for_stmt.initializer->kind == STMT_VAR) {
        ASTStmt *var = stmt->as.for_stmt.initializer;
        emit(gen, "%s %s", type_to_c(var->as.var.type), var->as.var.name);
        if (var->as.var.initializer) {
          emit(gen, " = ");
          gen_expr(gen, var->as.var.initializer);
        }
      } else {
        gen_expr(gen, stmt->as.for_stmt.initializer->as.expr.expr);
      }
    }
    emit(gen, "; ");
    if (stmt->as.for_stmt.condition) {
      gen_expr(gen, stmt->as.for_stmt.condition);
    }
    emit(gen, "; ");
    if (stmt->as.for_stmt.update) {
      gen_expr(gen, stmt->as.for_stmt.update);
    }
    emit(gen, ") ");
    gen_stmt(gen, stmt->as.for_stmt.body);
    break;

  case STMT_SWITCH:
    emit_indent(gen);
    emit(gen, "switch (");
    gen_expr(gen, stmt->as.switch_stmt.expr);
    emit(gen, ") {\n");
    gen->indent_level++;

    // Generate case statements
    for (int i = 0; i < stmt->as.switch_stmt.case_count; i++) {
      emit_indent(gen);
      emit(gen, "case ");
      gen_expr(gen, stmt->as.switch_stmt.case_values[i]);
      emit(gen, ":\n");
      gen->indent_level++;

      // Generate case body (which is a block)
      ASTStmt *body = stmt->as.switch_stmt.case_bodies[i];
      if (body && body->kind == STMT_BLOCK) {
        for (int j = 0; j < body->as.block.statement_count; j++) {
          gen_stmt(gen, body->as.block.statements[j]);
        }
      }
      emit_indent(gen);
      emit(gen, "break;\n");
      gen->indent_level--;
    }

    // Generate default case
    if (stmt->as.switch_stmt.default_body) {
      emit_indent(gen);
      emit(gen, "default:\n");
      gen->indent_level++;
      ASTStmt *def = stmt->as.switch_stmt.default_body;
      if (def->kind == STMT_BLOCK) {
        for (int j = 0; j < def->as.block.statement_count; j++) {
          gen_stmt(gen, def->as.block.statements[j]);
        }
      }
      emit_indent(gen);
      emit(gen, "break;\n");
      gen->indent_level--;
    }

    gen->indent_level--;
    emit_indent(gen);
    emit(gen, "}\n");
    break;

  case STMT_RETURN:
    emit_indent(gen);
    emit(gen, "return");
    if (stmt->as.return_stmt.value) {
      emit(gen, " ");
      gen_expr(gen, stmt->as.return_stmt.value);
    }
    emit(gen, ";\n");
    break;

  case STMT_BREAK:
    emit_indent(gen);
    emit(gen, "break;\n");
    break;

  case STMT_CONTINUE:
    emit_indent(gen);
    emit(gen, "continue;\n");
    break;
  }
}

// ============================================================================
// Declaration Generation
// ============================================================================

static void gen_decl(CodeGenerator *gen, ASTDecl *decl) {
  switch (decl->kind) {
  case DECL_FUNCTION: {
    // Special handling for main to return int
    const char *ret = type_to_c(decl->as.function.return_type);
    bool is_main = strcmp(decl->as.function.name, "main") == 0;
    if (is_main) {
      ret = "int";
    }
    emit(gen, "%s %s(", ret, decl->as.function.name);

    for (int i = 0; i < decl->as.function.param_count; i++) {
      if (i > 0)
        emit(gen, ", ");
      emit(gen, "%s %s", type_to_c(decl->as.function.param_types[i]),
           decl->as.function.param_names[i]);
    }

    if (decl->as.function.param_count == 0) {
      emit(gen, "void");
    }

    emit(gen, ") ");
    gen_stmt(gen, decl->as.function.body);
    emit(gen, "\n");
    break;
  }

  case DECL_IMPORT:
    // Handled separately
    break;

  default:
    break;
  }
}

// ============================================================================
// Public Functions
// ============================================================================

void codegen_init(CodeGenerator *gen, FILE *output) {
  gen->output = output;
  gen->indent_level = 0;
  gen->had_error = false;
  gen->error_message[0] = '\0';
  gen->needs_stdio = true;
  gen->needs_stdlib = true;
  gen->needs_string = false;
  gen->needs_stdbool = true;
  gen->needs_gc = false;
  gen->var_count = 0;
}

bool codegen_generate(CodeGenerator *gen, ASTProgram *program) {
  // Header comment
  emit(gen, "/* Generated by Nova Compiler */\n\n");

  // Standard includes
  emit(gen, "#include <stdio.h>\n");
  emit(gen, "#include <stdlib.h>\n");
  emit(gen, "#include <stdbool.h>\n");
  emit(gen, "#include <stdint.h>\n");
  emit(gen, "#include <string.h>\n");
  emit(gen, "#include \"nova_runtime.h\"\n");
  emit(gen, "#include \"nova_math.h\"\n");
  emit(gen, "#include \"nova_sort.h\"\n");
  emit(gen, "\n");

  // Generate declarations
  for (int i = 0; i < program->declaration_count; i++) {
    gen_decl(gen, program->declarations[i]);
  }

  return !gen->had_error;
}

const char *codegen_get_error(CodeGenerator *gen) { return gen->error_message; }
