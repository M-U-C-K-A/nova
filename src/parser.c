/**
 * Nova Programming Language - Parser Implementation
 */

#include "parser.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// Forward Declarations
// ============================================================================

static ASTExpr *parse_expression(Parser *parser);
static ASTExpr *parse_assignment(Parser *parser);
static ASTStmt *parse_statement(Parser *parser);
static ASTStmt *parse_block(Parser *parser);
static ASTDecl *parse_declaration(Parser *parser);

// ============================================================================
// Helper Functions
// ============================================================================

static void advance(Parser *parser) {
  parser->previous = parser->current;

  for (;;) {
    parser->current = lexer_scan_token(parser->lexer);
    if (parser->current.type != TOKEN_ERROR)
      break;

    parser->had_error = true;
    snprintf(parser->error_message, sizeof(parser->error_message),
             "Lexer error at line %d: %.*s", parser->current.line,
             (int)parser->current.length, parser->current.start);
  }
}

static bool check(Parser *parser, TokenType type) {
  return parser->current.type == type;
}

static bool match(Parser *parser, TokenType type) {
  if (!check(parser, type))
    return false;
  advance(parser);
  return true;
}

static void error_at(Parser *parser, Token *token, const char *message) {
  if (parser->panic_mode)
    return;
  parser->panic_mode = true;
  parser->had_error = true;

  snprintf(parser->error_message, sizeof(parser->error_message),
           "[line %d] Error at '%.*s': %s", token->line, (int)token->length,
           token->start, message);
  fprintf(stderr, "%s\n", parser->error_message);
}

static void error(Parser *parser, const char *message) {
  error_at(parser, &parser->previous, message);
}

static void error_at_current(Parser *parser, const char *message) {
  error_at(parser, &parser->current, message);
}

static void consume(Parser *parser, TokenType type, const char *message) {
  if (parser->current.type == type) {
    advance(parser);
    return;
  }
  error_at_current(parser, message);
}

static char *copy_token_string(Token *token) {
  char *str = malloc(token->length + 1);
  memcpy(str, token->start, token->length);
  str[token->length] = '\0';
  return str;
}

static void synchronize(Parser *parser) {
  parser->panic_mode = false;

  while (parser->current.type != TOKEN_EOF) {
    if (parser->previous.type == TOKEN_SEMICOLON)
      return;

    switch (parser->current.type) {
    case TOKEN_CLASS:
    case TOKEN_FN:
    case TOKEN_VAR:
    case TOKEN_FOR:
    case TOKEN_IF:
    case TOKEN_WHILE:
    case TOKEN_RETURN:
    case TOKEN_IMPORT:
      return;
    default:
      break;
    }

    advance(parser);
  }
}

// ============================================================================
// Type Parsing
// ============================================================================

static ASTType *parse_type(Parser *parser) {
  int line = parser->current.line;
  int column = parser->current.column;

  ASTType *type = NULL;

  switch (parser->current.type) {
  case TOKEN_INT:
    advance(parser);
    type = ast_type_primitive(TYPE_INT, line, column);
    // Check for sized int: int[64], int[32], int[8], int[1]
    if (match(parser, TOKEN_LBRACKET)) {
      if (check(parser, TOKEN_INT_LITERAL)) {
        // Sized integer: int[N]
        type->bit_size = (int)parser->current.literal.int_value;
        advance(parser);
        consume(parser, TOKEN_RBRACKET, "Expected ']' after bit size");
      } else if (check(parser, TOKEN_RBRACKET)) {
        // Array type: int[]
        consume(parser, TOKEN_RBRACKET, "Expected ']' after '['");
        type = ast_type_array(type, line, column);
      } else {
        error_at_current(parser, "Expected bit size or ']'");
      }
    }
    break;
  case TOKEN_FLOAT:
    advance(parser);
    type = ast_type_primitive(TYPE_FLOAT, line, column);
    break;
  case TOKEN_BOOL:
    advance(parser);
    type = ast_type_primitive(TYPE_BOOL, line, column);
    break;
  case TOKEN_CHAR:
    advance(parser);
    type = ast_type_primitive(TYPE_CHAR, line, column);
    break;
  case TOKEN_STRING:
    advance(parser);
    type = ast_type_primitive(TYPE_STRING, line, column);
    break;
  case TOKEN_VOID:
    advance(parser);
    type = ast_type_primitive(TYPE_VOID, line, column);
    break;
  case TOKEN_IDENTIFIER: {
    char *name = copy_token_string(&parser->current);
    advance(parser);
    type = ast_type_class(name, line, column);
    free(name);
    break;
  }
  default:
    error_at_current(parser, "Expected type");
    return NULL;
  }

  // Check for array type (for non-int types): type[]
  if (type && type->kind != TYPE_ARRAY && match(parser, TOKEN_LBRACKET)) {
    consume(parser, TOKEN_RBRACKET, "Expected ']' after '['");
    type = ast_type_array(type, line, column);
  }

  // Check for nullable type: type?
  if (match(parser, TOKEN_QUESTION)) {
    type = ast_type_nullable(type, line, column);
  }

  return type;
}

// ============================================================================
// Expression Parsing (Pratt Parser)
// ============================================================================

typedef enum {
  PREC_NONE,
  PREC_ASSIGNMENT, // =
  PREC_OR,         // ||
  PREC_AND,        // &&
  PREC_EQUALITY,   // == !=
  PREC_COMPARISON, // < > <= >=
  PREC_TERM,       // + -
  PREC_FACTOR,     // * / %
  PREC_UNARY,      // ! -
  PREC_CALL,       // . ()
  PREC_PRIMARY
} Precedence;

typedef ASTExpr *(*ParseFn)(Parser *parser, bool can_assign);

typedef struct {
  ParseFn prefix;
  ParseFn infix;
  Precedence precedence;
} ParseRule;

static ASTExpr *parse_number(Parser *parser, bool can_assign);
static ASTExpr *parse_string(Parser *parser, bool can_assign);
static ASTExpr *parse_literal(Parser *parser, bool can_assign);
static ASTExpr *parse_identifier(Parser *parser, bool can_assign);
static ASTExpr *parse_grouping(Parser *parser, bool can_assign);
static ASTExpr *parse_unary(Parser *parser, bool can_assign);
static ASTExpr *parse_binary(Parser *parser, bool can_assign);
static ASTExpr *parse_call(Parser *parser, bool can_assign);
static ASTExpr *parse_dot(Parser *parser, bool can_assign);
static ASTExpr *parse_new(Parser *parser, bool can_assign);
static ASTExpr *parse_array(Parser *parser, bool can_assign);
static ASTExpr *parse_precedence(Parser *parser, Precedence precedence);

static ParseRule rules[] = {
    [TOKEN_LPAREN] = {parse_grouping, parse_call, PREC_CALL},
    [TOKEN_RPAREN] = {NULL, NULL, PREC_NONE},
    [TOKEN_LBRACE] = {NULL, NULL, PREC_NONE},
    [TOKEN_RBRACE] = {NULL, NULL, PREC_NONE},
    [TOKEN_LBRACKET] = {parse_array, NULL, PREC_NONE},
    [TOKEN_RBRACKET] = {NULL, NULL, PREC_NONE},
    [TOKEN_COMMA] = {NULL, NULL, PREC_NONE},
    [TOKEN_DOT] = {NULL, parse_dot, PREC_CALL},
    [TOKEN_MINUS] = {parse_unary, parse_binary, PREC_TERM},
    [TOKEN_PLUS] = {NULL, parse_binary, PREC_TERM},
    [TOKEN_SEMICOLON] = {NULL, NULL, PREC_NONE},
    [TOKEN_SLASH] = {NULL, parse_binary, PREC_FACTOR},
    [TOKEN_STAR] = {NULL, parse_binary, PREC_FACTOR},
    [TOKEN_PERCENT] = {NULL, parse_binary, PREC_FACTOR},
    [TOKEN_NOT] = {parse_unary, NULL, PREC_NONE},
    [TOKEN_NOT_EQUAL] = {NULL, parse_binary, PREC_EQUALITY},
    [TOKEN_EQUAL] = {NULL, NULL, PREC_NONE},
    [TOKEN_EQUAL_EQUAL] = {NULL, parse_binary, PREC_EQUALITY},
    [TOKEN_GREATER] = {NULL, parse_binary, PREC_COMPARISON},
    [TOKEN_GREATER_EQUAL] = {NULL, parse_binary, PREC_COMPARISON},
    [TOKEN_LESS] = {NULL, parse_binary, PREC_COMPARISON},
    [TOKEN_LESS_EQUAL] = {NULL, parse_binary, PREC_COMPARISON},
    [TOKEN_IDENTIFIER] = {parse_identifier, NULL, PREC_NONE},
    [TOKEN_STRING_LITERAL] = {parse_string, NULL, PREC_NONE},
    [TOKEN_INT_LITERAL] = {parse_number, NULL, PREC_NONE},
    [TOKEN_FLOAT_LITERAL] = {parse_number, NULL, PREC_NONE},
    [TOKEN_AND] = {NULL, parse_binary, PREC_AND},
    [TOKEN_OR] = {NULL, parse_binary, PREC_OR},
    [TOKEN_TRUE] = {parse_literal, NULL, PREC_NONE},
    [TOKEN_FALSE] = {parse_literal, NULL, PREC_NONE},
    [TOKEN_NULL] = {parse_literal, NULL, PREC_NONE},
    [TOKEN_NEW] = {parse_new, NULL, PREC_NONE},
    [TOKEN_EOF] = {NULL, NULL, PREC_NONE},
};

static ParseRule *get_rule(TokenType type) { return &rules[type]; }

static ASTExpr *parse_number(Parser *parser, bool can_assign) {
  (void)can_assign;
  Token *token = &parser->previous;
  if (token->type == TOKEN_INT_LITERAL) {
    return ast_expr_int(token->literal.int_value, token->line, token->column);
  } else {
    return ast_expr_float(token->literal.float_value, token->line,
                          token->column);
  }
}

static ASTExpr *parse_string(Parser *parser, bool can_assign) {
  (void)can_assign;
  Token *token = &parser->previous;

  // Remove quotes from string
  char *value = malloc(token->length - 1);
  int j = 0;
  for (size_t i = 1; i < token->length - 1; i++) {
    if (token->start[i] == '\\' && i + 1 < token->length - 1) {
      i++;
      switch (token->start[i]) {
      case 'n':
        value[j++] = '\n';
        break;
      case 't':
        value[j++] = '\t';
        break;
      case 'r':
        value[j++] = '\r';
        break;
      case '\\':
        value[j++] = '\\';
        break;
      case '"':
        value[j++] = '"';
        break;
      default:
        value[j++] = token->start[i];
        break;
      }
    } else {
      value[j++] = token->start[i];
    }
  }
  value[j] = '\0';

  ASTExpr *expr = ast_expr_string(value, token->line, token->column);
  free(value);
  return expr;
}

static ASTExpr *parse_literal(Parser *parser, bool can_assign) {
  (void)can_assign;
  Token *token = &parser->previous;
  switch (token->type) {
  case TOKEN_TRUE:
    return ast_expr_bool(true, token->line, token->column);
  case TOKEN_FALSE:
    return ast_expr_bool(false, token->line, token->column);
  case TOKEN_NULL:
    return ast_expr_null(token->line, token->column);
  default:
    return NULL;
  }
}

static ASTExpr *parse_identifier(Parser *parser, bool can_assign) {
  Token *token = &parser->previous;
  char *name = copy_token_string(token);
  ASTExpr *expr = ast_expr_identifier(name, token->line, token->column);

  // Check for assignment
  if (can_assign && match(parser, TOKEN_EQUAL)) {
    ASTExpr *value = parse_expression(parser);
    ASTExpr *assign = malloc(sizeof(ASTExpr));
    memset(assign, 0, sizeof(ASTExpr));
    assign->kind = EXPR_ASSIGN;
    assign->line = token->line;
    assign->column = token->column;
    assign->as.assign.target = expr;
    assign->as.assign.value = value;
    free(name);
    return assign;
  }

  free(name);
  return expr;
}

static ASTExpr *parse_grouping(Parser *parser, bool can_assign) {
  (void)can_assign;
  ASTExpr *expr = parse_expression(parser);
  consume(parser, TOKEN_RPAREN, "Expected ')' after expression");
  return expr;
}

static ASTExpr *parse_unary(Parser *parser, bool can_assign) {
  (void)can_assign;
  Token op_token = parser->previous;

  ASTExpr *operand = parse_precedence(parser, PREC_UNARY);

  UnaryOp op;
  switch (op_token.type) {
  case TOKEN_MINUS:
    op = UNOP_NEG;
    break;
  case TOKEN_NOT:
    op = UNOP_NOT;
    break;
  case TOKEN_TILDE:
    op = UNOP_BIT_NOT;
    break;
  default:
    return operand;
  }

  return ast_expr_unary(op, operand, op_token.line, op_token.column);
}

static ASTExpr *parse_binary(Parser *parser, bool can_assign) {
  (void)can_assign;
  Token op_token = parser->previous;

  ParseRule *rule = get_rule(op_token.type);
  ASTExpr *right = parse_precedence(parser, (Precedence)(rule->precedence + 1));

  BinaryOp op;
  switch (op_token.type) {
  case TOKEN_PLUS:
    op = BINOP_ADD;
    break;
  case TOKEN_MINUS:
    op = BINOP_SUB;
    break;
  case TOKEN_STAR:
    op = BINOP_MUL;
    break;
  case TOKEN_SLASH:
    op = BINOP_DIV;
    break;
  case TOKEN_PERCENT:
    op = BINOP_MOD;
    break;
  case TOKEN_EQUAL_EQUAL:
    op = BINOP_EQ;
    break;
  case TOKEN_NOT_EQUAL:
    op = BINOP_NE;
    break;
  case TOKEN_LESS:
    op = BINOP_LT;
    break;
  case TOKEN_LESS_EQUAL:
    op = BINOP_LE;
    break;
  case TOKEN_GREATER:
    op = BINOP_GT;
    break;
  case TOKEN_GREATER_EQUAL:
    op = BINOP_GE;
    break;
  case TOKEN_AND:
    op = BINOP_AND;
    break;
  case TOKEN_OR:
    op = BINOP_OR;
    break;
  default:
    return right;
  }

  // Note: Left operand is handled by the caller through the stack
  return ast_expr_binary(op, NULL, right, op_token.line, op_token.column);
}

static ASTExpr *parse_call(Parser *parser, bool can_assign) {
  (void)can_assign;
  int line = parser->previous.line;
  int column = parser->previous.column;

  // Parse arguments
  ASTExpr **args = NULL;
  int arg_count = 0;

  if (!check(parser, TOKEN_RPAREN)) {
    do {
      arg_count++;
      args = realloc(args, sizeof(ASTExpr *) * arg_count);
      args[arg_count - 1] = parse_expression(parser);
    } while (match(parser, TOKEN_COMMA));
  }

  consume(parser, TOKEN_RPAREN, "Expected ')' after arguments");

  return ast_expr_call(NULL, args, arg_count, line, column);
}

static ASTExpr *parse_dot(Parser *parser, bool can_assign) {
  (void)can_assign;
  consume(parser, TOKEN_IDENTIFIER, "Expected property name after '.'");

  int line = parser->previous.line;
  int column = parser->previous.column;
  char *name = copy_token_string(&parser->previous);

  // Check if it's a method call
  if (match(parser, TOKEN_LPAREN)) {
    ASTExpr **args = NULL;
    int arg_count = 0;

    if (!check(parser, TOKEN_RPAREN)) {
      do {
        arg_count++;
        args = realloc(args, sizeof(ASTExpr *) * arg_count);
        args[arg_count - 1] = parse_expression(parser);
      } while (match(parser, TOKEN_COMMA));
    }

    consume(parser, TOKEN_RPAREN, "Expected ')' after arguments");

    ASTExpr *expr = malloc(sizeof(ASTExpr));
    memset(expr, 0, sizeof(ASTExpr));
    expr->kind = EXPR_METHOD_CALL;
    expr->line = line;
    expr->column = column;
    expr->as.method_call.object = NULL; // Will be set by caller
    expr->as.method_call.method_name = name;
    expr->as.method_call.args = args;
    expr->as.method_call.arg_count = arg_count;
    return expr;
  }

  // Property access
  ASTExpr *expr = malloc(sizeof(ASTExpr));
  memset(expr, 0, sizeof(ASTExpr));
  expr->kind = EXPR_MEMBER;
  expr->line = line;
  expr->column = column;
  expr->as.member.object = NULL; // Will be set by caller
  expr->as.member.member_name = name;
  return expr;
}

static ASTExpr *parse_new(Parser *parser, bool can_assign) {
  (void)can_assign;
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_IDENTIFIER, "Expected class name after 'new'");
  char *class_name = copy_token_string(&parser->previous);

  consume(parser, TOKEN_LPAREN, "Expected '(' after class name");

  ASTExpr **args = NULL;
  int arg_count = 0;

  if (!check(parser, TOKEN_RPAREN)) {
    do {
      arg_count++;
      args = realloc(args, sizeof(ASTExpr *) * arg_count);
      args[arg_count - 1] = parse_expression(parser);
    } while (match(parser, TOKEN_COMMA));
  }

  consume(parser, TOKEN_RPAREN, "Expected ')' after arguments");

  ASTExpr *expr =
      ast_expr_new_instance(class_name, args, arg_count, line, column);
  free(class_name);
  return expr;
}

static ASTExpr *parse_array(Parser *parser, bool can_assign) {
  (void)can_assign;
  int line = parser->previous.line;
  int column = parser->previous.column;

  ASTExpr **elements = NULL;
  int count = 0;

  if (!check(parser, TOKEN_RBRACKET)) {
    do {
      count++;
      elements = realloc(elements, sizeof(ASTExpr *) * count);
      elements[count - 1] = parse_expression(parser);
    } while (match(parser, TOKEN_COMMA));
  }

  consume(parser, TOKEN_RBRACKET, "Expected ']' after array elements");

  ASTExpr *expr = malloc(sizeof(ASTExpr));
  memset(expr, 0, sizeof(ASTExpr));
  expr->kind = EXPR_ARRAY;
  expr->line = line;
  expr->column = column;
  expr->as.array.elements = elements;
  expr->as.array.element_count = count;
  return expr;
}

static ASTExpr *parse_precedence(Parser *parser, Precedence precedence) {
  advance(parser);

  ParseFn prefix_rule = get_rule(parser->previous.type)->prefix;
  if (prefix_rule == NULL) {
    error(parser, "Expected expression");
    return NULL;
  }

  bool can_assign = precedence <= PREC_ASSIGNMENT;
  ASTExpr *left = prefix_rule(parser, can_assign);

  while (precedence <= get_rule(parser->current.type)->precedence) {
    advance(parser);
    ParseFn infix_rule = get_rule(parser->previous.type)->infix;
    ASTExpr *right = infix_rule(parser, can_assign);

    // Link binary operands
    if (right && right->kind == EXPR_BINARY) {
      right->as.binary.left = left;
      left = right;
    } else if (right && right->kind == EXPR_CALL) {
      right->as.call.callee = left;
      left = right;
    } else if (right && right->kind == EXPR_MEMBER) {
      right->as.member.object = left;
      left = right;
    } else if (right && right->kind == EXPR_METHOD_CALL) {
      right->as.method_call.object = left;
      left = right;
    } else {
      left = right;
    }
  }

  return left;
}

static ASTExpr *parse_expression(Parser *parser) {
  return parse_precedence(parser, PREC_ASSIGNMENT);
}

// ============================================================================
// Statement Parsing
// ============================================================================

static ASTStmt *parse_expression_statement(Parser *parser) {
  int line = parser->current.line;
  int column = parser->current.column;

  ASTExpr *expr = parse_expression(parser);
  consume(parser, TOKEN_SEMICOLON, "Expected ';' after expression");

  return ast_stmt_expr(expr, line, column);
}

static ASTStmt *parse_var_declaration(Parser *parser, bool is_const) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_IDENTIFIER, "Expected variable name");
  char *name = copy_token_string(&parser->previous);

  ASTType *type = NULL;
  if (match(parser, TOKEN_COLON)) {
    type = parse_type(parser);
  }

  ASTExpr *initializer = NULL;
  if (match(parser, TOKEN_EQUAL)) {
    initializer = parse_expression(parser);
  }

  consume(parser, TOKEN_SEMICOLON, "Expected ';' after variable declaration");

  ASTStmt *stmt = ast_stmt_var(name, type, initializer, is_const, line, column);
  free(name);
  return stmt;
}

static ASTStmt *parse_block(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  ASTStmt **statements = NULL;
  int count = 0;

  while (!check(parser, TOKEN_RBRACE) && !check(parser, TOKEN_EOF)) {
    ASTStmt *stmt = parse_statement(parser);
    if (stmt) {
      count++;
      statements = realloc(statements, sizeof(ASTStmt *) * count);
      statements[count - 1] = stmt;
    }
  }

  consume(parser, TOKEN_RBRACE, "Expected '}' after block");

  return ast_stmt_block(statements, count, line, column);
}

static ASTStmt *parse_if_statement(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_LPAREN, "Expected '(' after 'if'");
  ASTExpr *condition = parse_expression(parser);
  consume(parser, TOKEN_RPAREN, "Expected ')' after condition");

  ASTStmt *then_branch = parse_statement(parser);

  ASTStmt *else_branch = NULL;
  if (match(parser, TOKEN_ELSE)) {
    else_branch = parse_statement(parser);
  }

  return ast_stmt_if(condition, then_branch, else_branch, line, column);
}

static ASTStmt *parse_while_statement(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_LPAREN, "Expected '(' after 'while'");
  ASTExpr *condition = parse_expression(parser);
  consume(parser, TOKEN_RPAREN, "Expected ')' after condition");

  ASTStmt *body = parse_statement(parser);

  return ast_stmt_while(condition, body, line, column);
}

static ASTStmt *parse_for_statement(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_LPAREN, "Expected '(' after 'for'");

  // Initializer
  ASTStmt *initializer = NULL;
  if (match(parser, TOKEN_SEMICOLON)) {
    // No initializer
  } else if (match(parser, TOKEN_VAR)) {
    initializer = parse_var_declaration(parser, false);
  } else {
    initializer = parse_expression_statement(parser);
  }

  // Condition
  ASTExpr *condition = NULL;
  if (!check(parser, TOKEN_SEMICOLON)) {
    condition = parse_expression(parser);
  }
  consume(parser, TOKEN_SEMICOLON, "Expected ';' after loop condition");

  // Update
  ASTExpr *update = NULL;
  if (!check(parser, TOKEN_RPAREN)) {
    update = parse_expression(parser);
  }
  consume(parser, TOKEN_RPAREN, "Expected ')' after for clauses");

  ASTStmt *body = parse_statement(parser);

  return ast_stmt_for(initializer, condition, update, body, line, column);
}

static ASTStmt *parse_return_statement(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  ASTExpr *value = NULL;
  if (!check(parser, TOKEN_SEMICOLON)) {
    value = parse_expression(parser);
  }

  consume(parser, TOKEN_SEMICOLON, "Expected ';' after return value");

  return ast_stmt_return(value, line, column);
}

static ASTStmt *parse_switch_statement(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_LPAREN, "Expected '(' after 'switch'");
  ASTExpr *expr = parse_expression(parser);
  consume(parser, TOKEN_RPAREN, "Expected ')' after switch expression");
  consume(parser, TOKEN_LBRACE, "Expected '{' before switch body");

  // Dynamic arrays for cases
  int capacity = 8;
  int case_count = 0;
  ASTExpr **case_values = malloc(capacity * sizeof(ASTExpr *));
  ASTStmt **case_bodies = malloc(capacity * sizeof(ASTStmt *));
  ASTStmt *default_body = NULL;

  while (!check(parser, TOKEN_RBRACE) && !check(parser, TOKEN_EOF)) {
    if (match(parser, TOKEN_CASE)) {
      // Parse case value
      ASTExpr *case_val = parse_expression(parser);
      consume(parser, TOKEN_COLON, "Expected ':' after case value");

      // Parse case body statements until next case/default/}
      int body_capacity = 8;
      int body_count = 0;
      ASTStmt **body_stmts = malloc(body_capacity * sizeof(ASTStmt *));

      while (!check(parser, TOKEN_CASE) && !check(parser, TOKEN_DEFAULT) &&
             !check(parser, TOKEN_RBRACE) && !check(parser, TOKEN_EOF)) {
        if (body_count >= body_capacity) {
          body_capacity *= 2;
          body_stmts = realloc(body_stmts, body_capacity * sizeof(ASTStmt *));
        }
        body_stmts[body_count++] = parse_statement(parser);
      }

      ASTStmt *body = ast_stmt_block(body_stmts, body_count, line, column);

      // Add to arrays
      if (case_count >= capacity) {
        capacity *= 2;
        case_values = realloc(case_values, capacity * sizeof(ASTExpr *));
        case_bodies = realloc(case_bodies, capacity * sizeof(ASTStmt *));
      }
      case_values[case_count] = case_val;
      case_bodies[case_count] = body;
      case_count++;

    } else if (match(parser, TOKEN_DEFAULT)) {
      consume(parser, TOKEN_COLON, "Expected ':' after 'default'");

      // Parse default body
      int body_capacity = 8;
      int body_count = 0;
      ASTStmt **body_stmts = malloc(body_capacity * sizeof(ASTStmt *));

      while (!check(parser, TOKEN_CASE) && !check(parser, TOKEN_DEFAULT) &&
             !check(parser, TOKEN_RBRACE) && !check(parser, TOKEN_EOF)) {
        if (body_count >= body_capacity) {
          body_capacity *= 2;
          body_stmts = realloc(body_stmts, body_capacity * sizeof(ASTStmt *));
        }
        body_stmts[body_count++] = parse_statement(parser);
      }

      default_body = ast_stmt_block(body_stmts, body_count, line, column);
    } else {
      error(parser, "Expected 'case' or 'default' in switch statement");
      break;
    }
  }

  consume(parser, TOKEN_RBRACE, "Expected '}' after switch body");

  return ast_stmt_switch(expr, case_values, case_bodies, case_count,
                         default_body, line, column);
}

static ASTStmt *parse_statement(Parser *parser) {
  if (match(parser, TOKEN_VAR)) {
    return parse_var_declaration(parser, false);
  }
  if (match(parser, TOKEN_CONST)) {
    return parse_var_declaration(parser, true);
  }
  if (match(parser, TOKEN_LBRACE)) {
    return parse_block(parser);
  }
  if (match(parser, TOKEN_IF)) {
    return parse_if_statement(parser);
  }
  if (match(parser, TOKEN_WHILE)) {
    return parse_while_statement(parser);
  }
  if (match(parser, TOKEN_FOR)) {
    return parse_for_statement(parser);
  }
  if (match(parser, TOKEN_SWITCH)) {
    return parse_switch_statement(parser);
  }
  if (match(parser, TOKEN_RETURN)) {
    return parse_return_statement(parser);
  }
  if (match(parser, TOKEN_BREAK)) {
    int line = parser->previous.line;
    int column = parser->previous.column;
    consume(parser, TOKEN_SEMICOLON, "Expected ';' after 'break'");
    return ast_stmt_break(line, column);
  }
  if (match(parser, TOKEN_CONTINUE)) {
    int line = parser->previous.line;
    int column = parser->previous.column;
    consume(parser, TOKEN_SEMICOLON, "Expected ';' after 'continue'");
    return ast_stmt_continue(line, column);
  }

  return parse_expression_statement(parser);
}

// ============================================================================
// Declaration Parsing
// ============================================================================

static ASTDecl *parse_function(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  consume(parser, TOKEN_IDENTIFIER, "Expected function name");
  char *name = copy_token_string(&parser->previous);

  consume(parser, TOKEN_LPAREN, "Expected '(' after function name");

  // Parse parameters
  char **param_names = NULL;
  ASTType **param_types = NULL;
  int param_count = 0;

  if (!check(parser, TOKEN_RPAREN)) {
    do {
      param_count++;
      param_types = realloc(param_types, sizeof(ASTType *) * param_count);
      param_names = realloc(param_names, sizeof(char *) * param_count);

      // Parse type first
      param_types[param_count - 1] = parse_type(parser);

      // Then parameter name
      consume(parser, TOKEN_IDENTIFIER, "Expected parameter name");
      param_names[param_count - 1] = copy_token_string(&parser->previous);
    } while (match(parser, TOKEN_COMMA));
  }

  consume(parser, TOKEN_RPAREN, "Expected ')' after parameters");

  // Return type
  ASTType *return_type = NULL;
  if (match(parser, TOKEN_ARROW)) {
    return_type = parse_type(parser);
  } else {
    return_type = ast_type_primitive(TYPE_VOID, line, column);
  }

  // Body
  consume(parser, TOKEN_LBRACE, "Expected '{' before function body");
  ASTStmt *body = parse_block(parser);

  ASTDecl *decl = ast_decl_function(name, param_names, param_types, param_count,
                                    return_type, body, true, line, column);
  free(name);
  return decl;
}

static ASTDecl *parse_import(Parser *parser) {
  int line = parser->previous.line;
  int column = parser->previous.column;

  // Build module path: std.io or similar
  char path[256] = "";

  do {
    consume(parser, TOKEN_IDENTIFIER, "Expected module name");
    strcat(path, parser->previous.start);
    strncat(path, "", parser->previous.length);

    // Manually copy the identifier
    size_t len = strlen(path);
    strncat(path, parser->previous.start, parser->previous.length);
    path[len + parser->previous.length] = '\0';

    if (match(parser, TOKEN_DOT)) {
      strcat(path, ".");
    } else {
      break;
    }
  } while (true);

  consume(parser, TOKEN_SEMICOLON, "Expected ';' after import");

  return ast_decl_import(path, line, column);
}

static ASTDecl *parse_declaration(Parser *parser) {
  if (match(parser, TOKEN_FN)) {
    return parse_function(parser);
  }
  if (match(parser, TOKEN_IMPORT)) {
    return parse_import(parser);
  }

  // For now, treat other statements as function-level
  error_at_current(parser, "Expected declaration");
  synchronize(parser);
  return NULL;
}

// ============================================================================
// Public Functions
// ============================================================================

void parser_init(Parser *parser, Lexer *lexer) {
  parser->lexer = lexer;
  parser->had_error = false;
  parser->panic_mode = false;
  parser->error_message[0] = '\0';

  // Prime the parser
  advance(parser);
}

ASTProgram *parser_parse_program(Parser *parser, const char *filename) {
  ASTProgram *program = ast_program_new(filename);

  while (!check(parser, TOKEN_EOF)) {
    ASTDecl *decl = parse_declaration(parser);
    if (decl) {
      ast_program_add_decl(program, decl);
    }

    if (parser->panic_mode) {
      synchronize(parser);
    }
  }

  return program;
}

bool parser_had_error(Parser *parser) { return parser->had_error; }

const char *parser_get_error(Parser *parser) { return parser->error_message; }
