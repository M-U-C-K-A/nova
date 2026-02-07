/**
 * Nova Programming Language - Lexer Implementation
 */

#include "lexer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// Helper Functions
// ============================================================================

static bool is_at_end(Lexer *lexer) { return *lexer->current == '\0'; }

static char advance(Lexer *lexer) {
  lexer->column++;
  return *lexer->current++;
}

static char peek(Lexer *lexer) { return *lexer->current; }

static char peek_next(Lexer *lexer) {
  if (is_at_end(lexer))
    return '\0';
  return lexer->current[1];
}

static bool match(Lexer *lexer, char expected) {
  if (is_at_end(lexer))
    return false;
  if (*lexer->current != expected)
    return false;
  lexer->current++;
  lexer->column++;
  return true;
}

static Token make_token(Lexer *lexer, TokenType type) {
  Token token;
  token.type = type;
  token.start = lexer->start;
  token.length = (size_t)(lexer->current - lexer->start);
  token.line = lexer->line;
  token.column = lexer->column - (int)token.length;
  return token;
}

static Token error_token(Lexer *lexer, const char *message) {
  Token token;
  token.type = TOKEN_ERROR;
  token.start = message;
  token.length = strlen(message);
  token.line = lexer->line;
  token.column = lexer->column;
  lexer->had_error = true;
  strncpy(lexer->error_message, message, sizeof(lexer->error_message) - 1);
  return token;
}

static void skip_whitespace(Lexer *lexer) {
  for (;;) {
    char c = peek(lexer);
    switch (c) {
    case ' ':
    case '\r':
    case '\t':
      advance(lexer);
      break;
    case '\n':
      lexer->line++;
      lexer->column = 0;
      advance(lexer);
      break;
    case '/':
      if (peek_next(lexer) == '/') {
        // Single-line comment
        while (peek(lexer) != '\n' && !is_at_end(lexer)) {
          advance(lexer);
        }
      } else if (peek_next(lexer) == '*') {
        // Multi-line comment
        advance(lexer); // consume '/'
        advance(lexer); // consume '*'
        while (!is_at_end(lexer)) {
          if (peek(lexer) == '*' && peek_next(lexer) == '/') {
            advance(lexer); // consume '*'
            advance(lexer); // consume '/'
            break;
          }
          if (peek(lexer) == '\n') {
            lexer->line++;
            lexer->column = 0;
          }
          advance(lexer);
        }
      } else {
        return;
      }
      break;
    default:
      return;
    }
  }
}

// ============================================================================
// Keyword Detection
// ============================================================================

typedef struct {
  const char *keyword;
  TokenType type;
} Keyword;

static const Keyword keywords[] = {
    {"fn", TOKEN_FN},
    {"var", TOKEN_VAR},
    {"const", TOKEN_CONST},
    {"if", TOKEN_IF},
    {"else", TOKEN_ELSE},
    {"while", TOKEN_WHILE},
    {"for", TOKEN_FOR},
    {"return", TOKEN_RETURN},
    {"break", TOKEN_BREAK},
    {"continue", TOKEN_CONTINUE},
    {"class", TOKEN_CLASS},
    {"extends", TOKEN_EXTENDS},
    {"implements", TOKEN_IMPLEMENTS},
    {"interface", TOKEN_INTERFACE},
    {"new", TOKEN_NEW},
    {"self", TOKEN_SELF},
    {"super", TOKEN_SUPER},
    {"import", TOKEN_IMPORT},
    {"export", TOKEN_EXPORT},
    {"public", TOKEN_PUBLIC},
    {"private", TOKEN_PRIVATE},
    {"static", TOKEN_STATIC},
    {"switch", TOKEN_SWITCH},
    {"case", TOKEN_CASE},
    {"default", TOKEN_DEFAULT},
    {"int", TOKEN_INT},
    {"float", TOKEN_FLOAT},
    {"bool", TOKEN_BOOL},
    {"char", TOKEN_CHAR},
    {"string", TOKEN_STRING},
    {"void", TOKEN_VOID},
    {"true", TOKEN_TRUE},
    {"false", TOKEN_FALSE},
    {"null", TOKEN_NULL},
    {NULL, TOKEN_IDENTIFIER} // Sentinel
};

static TokenType identifier_type(Lexer *lexer) {
  size_t length = lexer->current - lexer->start;

  for (int i = 0; keywords[i].keyword != NULL; i++) {
    if (strlen(keywords[i].keyword) == length &&
        memcmp(lexer->start, keywords[i].keyword, length) == 0) {
      return keywords[i].type;
    }
  }

  return TOKEN_IDENTIFIER;
}

// ============================================================================
// Token Scanning
// ============================================================================

static Token scan_string(Lexer *lexer) {
  while (peek(lexer) != '"' && !is_at_end(lexer)) {
    if (peek(lexer) == '\n') {
      lexer->line++;
      lexer->column = 0;
    }
    if (peek(lexer) == '\\' && peek_next(lexer) != '\0') {
      advance(lexer); // Skip escape character
    }
    advance(lexer);
  }

  if (is_at_end(lexer)) {
    return error_token(lexer, "Unterminated string");
  }

  advance(lexer); // Closing quote
  return make_token(lexer, TOKEN_STRING_LITERAL);
}

static Token scan_char(Lexer *lexer) {
  if (peek(lexer) == '\\') {
    advance(lexer); // Skip escape character
  }

  if (is_at_end(lexer)) {
    return error_token(lexer, "Unterminated character literal");
  }

  advance(lexer); // The character itself

  if (peek(lexer) != '\'') {
    return error_token(lexer, "Unterminated character literal");
  }

  advance(lexer); // Closing quote

  Token token = make_token(lexer, TOKEN_CHAR_LITERAL);
  // Parse the character value
  if (lexer->start[1] == '\\') {
    switch (lexer->start[2]) {
    case 'n':
      token.literal.char_value = '\n';
      break;
    case 't':
      token.literal.char_value = '\t';
      break;
    case 'r':
      token.literal.char_value = '\r';
      break;
    case '\\':
      token.literal.char_value = '\\';
      break;
    case '\'':
      token.literal.char_value = '\'';
      break;
    case '0':
      token.literal.char_value = '\0';
      break;
    default:
      token.literal.char_value = lexer->start[2];
      break;
    }
  } else {
    token.literal.char_value = lexer->start[1];
  }
  return token;
}

static Token scan_number(Lexer *lexer) {
  while (isdigit(peek(lexer))) {
    advance(lexer);
  }

  // Look for decimal part
  if (peek(lexer) == '.' && isdigit(peek_next(lexer))) {
    advance(lexer); // Consume '.'

    while (isdigit(peek(lexer))) {
      advance(lexer);
    }

    Token token = make_token(lexer, TOKEN_FLOAT_LITERAL);
    char *end;
    token.literal.float_value = strtod(lexer->start, &end);
    return token;
  }

  Token token = make_token(lexer, TOKEN_INT_LITERAL);
  token.literal.int_value = strtoll(lexer->start, NULL, 10);
  return token;
}

static Token scan_identifier(Lexer *lexer) {
  while (isalnum(peek(lexer)) || peek(lexer) == '_') {
    advance(lexer);
  }
  return make_token(lexer, identifier_type(lexer));
}

// ============================================================================
// Public Functions
// ============================================================================

void lexer_init(Lexer *lexer, const char *source) {
  lexer->source = source;
  lexer->start = source;
  lexer->current = source;
  lexer->line = 1;
  lexer->column = 1;
  lexer->had_error = false;
  lexer->error_message[0] = '\0';
}

Token lexer_scan_token(Lexer *lexer) {
  skip_whitespace(lexer);

  lexer->start = lexer->current;

  if (is_at_end(lexer)) {
    return make_token(lexer, TOKEN_EOF);
  }

  char c = advance(lexer);

  // Identifiers and keywords
  if (isalpha(c) || c == '_') {
    return scan_identifier(lexer);
  }

  // Numbers
  if (isdigit(c)) {
    return scan_number(lexer);
  }

  switch (c) {
  // Single-character tokens
  case '(':
    return make_token(lexer, TOKEN_LPAREN);
  case ')':
    return make_token(lexer, TOKEN_RPAREN);
  case '{':
    return make_token(lexer, TOKEN_LBRACE);
  case '}':
    return make_token(lexer, TOKEN_RBRACE);
  case '[':
    return make_token(lexer, TOKEN_LBRACKET);
  case ']':
    return make_token(lexer, TOKEN_RBRACKET);
  case ';':
    return make_token(lexer, TOKEN_SEMICOLON);
  case ':':
    return make_token(lexer, TOKEN_COLON);
  case ',':
    return make_token(lexer, TOKEN_COMMA);
  case '.':
    return make_token(lexer, TOKEN_DOT);
  case '?':
    return make_token(lexer, TOKEN_QUESTION);
  case '~':
    return make_token(lexer, TOKEN_TILDE);
  case '^':
    return make_token(lexer, TOKEN_CARET);

  // One or two character tokens
  case '+':
    if (match(lexer, '+'))
      return make_token(lexer, TOKEN_PLUS_PLUS);
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_PLUS_EQUAL);
    return make_token(lexer, TOKEN_PLUS);
  case '-':
    if (match(lexer, '-'))
      return make_token(lexer, TOKEN_MINUS_MINUS);
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_MINUS_EQUAL);
    if (match(lexer, '>'))
      return make_token(lexer, TOKEN_ARROW);
    return make_token(lexer, TOKEN_MINUS);
  case '*':
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_STAR_EQUAL);
    return make_token(lexer, TOKEN_STAR);
  case '/':
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_SLASH_EQUAL);
    return make_token(lexer, TOKEN_SLASH);
  case '%':
    return make_token(lexer, TOKEN_PERCENT);
  case '=':
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_EQUAL_EQUAL);
    if (match(lexer, '>'))
      return make_token(lexer, TOKEN_FAT_ARROW);
    return make_token(lexer, TOKEN_EQUAL);
  case '!':
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_NOT_EQUAL);
    return make_token(lexer, TOKEN_NOT);
  case '<':
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_LESS_EQUAL);
    return make_token(lexer, TOKEN_LESS);
  case '>':
    if (match(lexer, '='))
      return make_token(lexer, TOKEN_GREATER_EQUAL);
    return make_token(lexer, TOKEN_GREATER);
  case '&':
    if (match(lexer, '&'))
      return make_token(lexer, TOKEN_AND);
    return make_token(lexer, TOKEN_AMPERSAND);
  case '|':
    if (match(lexer, '|'))
      return make_token(lexer, TOKEN_OR);
    return make_token(lexer, TOKEN_PIPE);

  // Strings and characters
  case '"':
    return scan_string(lexer);
  case '\'':
    return scan_char(lexer);
  }

  return error_token(lexer, "Unexpected character");
}

const char *token_type_to_string(TokenType type) {
  switch (type) {
  case TOKEN_INT_LITERAL:
    return "INT_LITERAL";
  case TOKEN_FLOAT_LITERAL:
    return "FLOAT_LITERAL";
  case TOKEN_STRING_LITERAL:
    return "STRING_LITERAL";
  case TOKEN_CHAR_LITERAL:
    return "CHAR_LITERAL";
  case TOKEN_TRUE:
    return "TRUE";
  case TOKEN_FALSE:
    return "FALSE";
  case TOKEN_NULL:
    return "NULL";
  case TOKEN_IDENTIFIER:
    return "IDENTIFIER";
  case TOKEN_FN:
    return "FN";
  case TOKEN_VAR:
    return "VAR";
  case TOKEN_CONST:
    return "CONST";
  case TOKEN_IF:
    return "IF";
  case TOKEN_ELSE:
    return "ELSE";
  case TOKEN_WHILE:
    return "WHILE";
  case TOKEN_FOR:
    return "FOR";
  case TOKEN_RETURN:
    return "RETURN";
  case TOKEN_BREAK:
    return "BREAK";
  case TOKEN_CONTINUE:
    return "CONTINUE";
  case TOKEN_CLASS:
    return "CLASS";
  case TOKEN_EXTENDS:
    return "EXTENDS";
  case TOKEN_IMPLEMENTS:
    return "IMPLEMENTS";
  case TOKEN_INTERFACE:
    return "INTERFACE";
  case TOKEN_NEW:
    return "NEW";
  case TOKEN_SELF:
    return "SELF";
  case TOKEN_SUPER:
    return "SUPER";
  case TOKEN_IMPORT:
    return "IMPORT";
  case TOKEN_EXPORT:
    return "EXPORT";
  case TOKEN_PUBLIC:
    return "PUBLIC";
  case TOKEN_PRIVATE:
    return "PRIVATE";
  case TOKEN_STATIC:
    return "STATIC";
  case TOKEN_SWITCH:
    return "SWITCH";
  case TOKEN_CASE:
    return "CASE";
  case TOKEN_DEFAULT:
    return "DEFAULT";
  case TOKEN_INT:
    return "INT";
  case TOKEN_FLOAT:
    return "FLOAT";
  case TOKEN_BOOL:
    return "BOOL";
  case TOKEN_CHAR:
    return "CHAR";
  case TOKEN_STRING:
    return "STRING";
  case TOKEN_VOID:
    return "VOID";
  case TOKEN_PLUS:
    return "PLUS";
  case TOKEN_MINUS:
    return "MINUS";
  case TOKEN_STAR:
    return "STAR";
  case TOKEN_SLASH:
    return "SLASH";
  case TOKEN_PERCENT:
    return "PERCENT";
  case TOKEN_EQUAL:
    return "EQUAL";
  case TOKEN_EQUAL_EQUAL:
    return "EQUAL_EQUAL";
  case TOKEN_NOT_EQUAL:
    return "NOT_EQUAL";
  case TOKEN_LESS:
    return "LESS";
  case TOKEN_LESS_EQUAL:
    return "LESS_EQUAL";
  case TOKEN_GREATER:
    return "GREATER";
  case TOKEN_GREATER_EQUAL:
    return "GREATER_EQUAL";
  case TOKEN_AND:
    return "AND";
  case TOKEN_OR:
    return "OR";
  case TOKEN_NOT:
    return "NOT";
  case TOKEN_AMPERSAND:
    return "AMPERSAND";
  case TOKEN_PIPE:
    return "PIPE";
  case TOKEN_CARET:
    return "CARET";
  case TOKEN_TILDE:
    return "TILDE";
  case TOKEN_PLUS_EQUAL:
    return "PLUS_EQUAL";
  case TOKEN_MINUS_EQUAL:
    return "MINUS_EQUAL";
  case TOKEN_STAR_EQUAL:
    return "STAR_EQUAL";
  case TOKEN_SLASH_EQUAL:
    return "SLASH_EQUAL";
  case TOKEN_PLUS_PLUS:
    return "PLUS_PLUS";
  case TOKEN_MINUS_MINUS:
    return "MINUS_MINUS";
  case TOKEN_ARROW:
    return "ARROW";
  case TOKEN_FAT_ARROW:
    return "FAT_ARROW";
  case TOKEN_LPAREN:
    return "LPAREN";
  case TOKEN_RPAREN:
    return "RPAREN";
  case TOKEN_LBRACE:
    return "LBRACE";
  case TOKEN_RBRACE:
    return "RBRACE";
  case TOKEN_LBRACKET:
    return "LBRACKET";
  case TOKEN_RBRACKET:
    return "RBRACKET";
  case TOKEN_SEMICOLON:
    return "SEMICOLON";
  case TOKEN_COLON:
    return "COLON";
  case TOKEN_COMMA:
    return "COMMA";
  case TOKEN_DOT:
    return "DOT";
  case TOKEN_QUESTION:
    return "QUESTION";
  case TOKEN_EOF:
    return "EOF";
  case TOKEN_ERROR:
    return "ERROR";
  default:
    return "UNKNOWN";
  }
}

void token_print(Token *token) {
  printf("[%d:%d] %s", token->line, token->column,
         token_type_to_string(token->type));

  if (token->type == TOKEN_IDENTIFIER || token->type == TOKEN_STRING_LITERAL ||
      token->type == TOKEN_ERROR) {
    printf(" '%.*s'", (int)token->length, token->start);
  } else if (token->type == TOKEN_INT_LITERAL) {
    printf(" %lld", token->literal.int_value);
  } else if (token->type == TOKEN_FLOAT_LITERAL) {
    printf(" %f", token->literal.float_value);
  } else if (token->type == TOKEN_CHAR_LITERAL) {
    printf(" '%c'", token->literal.char_value);
  }

  printf("\n");
}
