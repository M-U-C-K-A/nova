/**
 * Nova Programming Language - Lexer
 * Tokenizer for the Nova language
 */

#ifndef NOVA_LEXER_H
#define NOVA_LEXER_H

#include <stdbool.h>
#include <stddef.h>

// ============================================================================
// Token Types
// ============================================================================

typedef enum {
  // Literals
  TOKEN_INT_LITERAL,    // 42
  TOKEN_FLOAT_LITERAL,  // 3.14
  TOKEN_STRING_LITERAL, // "hello"
  TOKEN_CHAR_LITERAL,   // 'a'
  TOKEN_TRUE,           // true
  TOKEN_FALSE,          // false
  TOKEN_NULL,           // null

  // Identifiers and Keywords
  TOKEN_IDENTIFIER, // variable names, function names, etc.

  // Keywords
  TOKEN_FN,         // fn
  TOKEN_VAR,        // var
  TOKEN_CONST,      // const
  TOKEN_IF,         // if
  TOKEN_ELSE,       // else
  TOKEN_WHILE,      // while
  TOKEN_FOR,        // for
  TOKEN_RETURN,     // return
  TOKEN_BREAK,      // break
  TOKEN_CONTINUE,   // continue
  TOKEN_CLASS,      // class
  TOKEN_EXTENDS,    // extends
  TOKEN_IMPLEMENTS, // implements
  TOKEN_INTERFACE,  // interface
  TOKEN_NEW,        // new
  TOKEN_SELF,       // self
  TOKEN_SUPER,      // super
  TOKEN_IMPORT,     // import
  TOKEN_EXPORT,     // export
  TOKEN_PUBLIC,     // public
  TOKEN_PRIVATE,    // private
  TOKEN_STATIC,     // static
  TOKEN_SWITCH,     // switch
  TOKEN_CASE,       // case
  TOKEN_DEFAULT,    // default

  // Type keywords
  TOKEN_INT,    // int
  TOKEN_FLOAT,  // float
  TOKEN_BOOL,   // bool
  TOKEN_CHAR,   // char
  TOKEN_STRING, // string
  TOKEN_VOID,   // void

  // Operators
  TOKEN_PLUS,          // +
  TOKEN_MINUS,         // -
  TOKEN_STAR,          // *
  TOKEN_SLASH,         // /
  TOKEN_PERCENT,       // %
  TOKEN_EQUAL,         // =
  TOKEN_EQUAL_EQUAL,   // ==
  TOKEN_NOT_EQUAL,     // !=
  TOKEN_LESS,          // <
  TOKEN_LESS_EQUAL,    // <=
  TOKEN_GREATER,       // >
  TOKEN_GREATER_EQUAL, // >=
  TOKEN_AND,           // &&
  TOKEN_OR,            // ||
  TOKEN_NOT,           // !
  TOKEN_AMPERSAND,     // &
  TOKEN_PIPE,          // |
  TOKEN_CARET,         // ^
  TOKEN_TILDE,         // ~
  TOKEN_PLUS_EQUAL,    // +=
  TOKEN_MINUS_EQUAL,   // -=
  TOKEN_STAR_EQUAL,    // *=
  TOKEN_SLASH_EQUAL,   // /=
  TOKEN_PLUS_PLUS,     // ++
  TOKEN_MINUS_MINUS,   // --
  TOKEN_ARROW,         // ->
  TOKEN_FAT_ARROW,     // =>

  // Delimiters
  TOKEN_LPAREN,    // (
  TOKEN_RPAREN,    // )
  TOKEN_LBRACE,    // {
  TOKEN_RBRACE,    // }
  TOKEN_LBRACKET,  // [
  TOKEN_RBRACKET,  // ]
  TOKEN_SEMICOLON, // ;
  TOKEN_COLON,     // :
  TOKEN_COMMA,     // ,
  TOKEN_DOT,       // .
  TOKEN_QUESTION,  // ?

  // Special
  TOKEN_EOF,   // End of file
  TOKEN_ERROR, // Lexer error
} TokenType;

// ============================================================================
// Token Structure
// ============================================================================

typedef struct {
  TokenType type;
  const char *start; // Pointer to start of token in source
  size_t length;     // Length of token
  int line;          // Line number (1-indexed)
  int column;        // Column number (1-indexed)

  // For literal values
  union {
    long long int_value;
    double float_value;
    char char_value;
  } literal;
} Token;

// ============================================================================
// Lexer Structure
// ============================================================================

typedef struct {
  const char *source;  // Source code
  const char *start;   // Start of current token
  const char *current; // Current position in source
  int line;            // Current line number
  int column;          // Current column number

  // Error handling
  bool had_error;
  char error_message[256];
} Lexer;

// ============================================================================
// Lexer Functions
// ============================================================================

/**
 * Initialize the lexer with source code
 */
void lexer_init(Lexer *lexer, const char *source);

/**
 * Scan and return the next token
 */
Token lexer_scan_token(Lexer *lexer);

/**
 * Get a string representation of a token type
 */
const char *token_type_to_string(TokenType type);

/**
 * Print a token for debugging
 */
void token_print(Token *token);

#endif // NOVA_LEXER_H
