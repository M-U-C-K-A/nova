/**
 * Nova Programming Language - Parser
 */

#ifndef NOVA_PARSER_H
#define NOVA_PARSER_H

#include "ast.h"
#include "lexer.h"

// ============================================================================
// Parser Structure
// ============================================================================

typedef struct {
  Lexer *lexer;
  Token current;
  Token previous;
  bool had_error;
  bool panic_mode;
  char error_message[512];
} Parser;

// ============================================================================
// Parser Functions
// ============================================================================

/**
 * Initialize the parser
 */
void parser_init(Parser *parser, Lexer *lexer);

/**
 * Parse a complete program
 */
ASTProgram *parser_parse_program(Parser *parser, const char *filename);

/**
 * Check if parsing had errors
 */
bool parser_had_error(Parser *parser);

/**
 * Get error message
 */
const char *parser_get_error(Parser *parser);

#endif // NOVA_PARSER_H
