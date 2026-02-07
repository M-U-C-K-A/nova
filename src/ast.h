/**
 * Nova Programming Language - Abstract Syntax Tree
 */

#ifndef NOVA_AST_H
#define NOVA_AST_H

#include "lexer.h"
#include <stdbool.h>
#include <stddef.h>

// ============================================================================
// Forward Declarations
// ============================================================================

typedef struct ASTNode ASTNode;
typedef struct ASTExpr ASTExpr;
typedef struct ASTStmt ASTStmt;
typedef struct ASTDecl ASTDecl;
typedef struct ASTType ASTType;

// ============================================================================
// Type Representation
// ============================================================================

typedef enum {
  TYPE_INT,
  TYPE_FLOAT,
  TYPE_BOOL,
  TYPE_CHAR,
  TYPE_STRING,
  TYPE_VOID,
  TYPE_ARRAY,
  TYPE_NULLABLE,
  TYPE_CLASS,
  TYPE_FUNCTION,
} TypeKind;

struct ASTType {
  TypeKind kind;
  char *name;            // For class types
  ASTType *element_type; // For arrays and nullable
  ASTType **param_types; // For function types
  int param_count;
  ASTType *return_type; // For function types
  int bit_size; // For sized integers: int[64] = 64, int[8] = 8, 0 = default
  int line;
  int column;
};

// ============================================================================
// Expression Nodes
// ============================================================================

typedef enum {
  EXPR_INT_LITERAL,
  EXPR_FLOAT_LITERAL,
  EXPR_STRING_LITERAL,
  EXPR_CHAR_LITERAL,
  EXPR_BOOL_LITERAL,
  EXPR_NULL_LITERAL,
  EXPR_IDENTIFIER,
  EXPR_BINARY,      // a + b
  EXPR_UNARY,       // -x, !x
  EXPR_CALL,        // foo(x, y)
  EXPR_METHOD_CALL, // obj.method(x)
  EXPR_INDEX,       // arr[i]
  EXPR_MEMBER,      // obj.field
  EXPR_ASSIGN,      // x = y
  EXPR_NEW,         // new Class(args)
  EXPR_ARRAY,       // [1, 2, 3]
  EXPR_LAMBDA,      // (x) -> x * 2
  EXPR_TERNARY,     // cond ? a : b
  EXPR_CAST,        // (int)x
} ExprKind;

typedef enum {
  BINOP_ADD,
  BINOP_SUB,
  BINOP_MUL,
  BINOP_DIV,
  BINOP_MOD,
  BINOP_EQ,
  BINOP_NE,
  BINOP_LT,
  BINOP_LE,
  BINOP_GT,
  BINOP_GE,
  BINOP_AND,
  BINOP_OR,
  BINOP_BIT_AND,
  BINOP_BIT_OR,
  BINOP_BIT_XOR,
} BinaryOp;

typedef enum {
  UNOP_NEG,      // -x
  UNOP_NOT,      // !x
  UNOP_BIT_NOT,  // ~x
  UNOP_PRE_INC,  // ++x
  UNOP_PRE_DEC,  // --x
  UNOP_POST_INC, // x++
  UNOP_POST_DEC, // x--
} UnaryOp;

struct ASTExpr {
  ExprKind kind;
  ASTType *resolved_type; // Filled during semantic analysis
  int line;
  int column;

  union {
    // Literals
    long long int_value;
    double float_value;
    char *string_value;
    char char_value;
    bool bool_value;

    // Identifier
    struct {
      char *name;
    } identifier;

    // Binary expression
    struct {
      BinaryOp op;
      ASTExpr *left;
      ASTExpr *right;
    } binary;

    // Unary expression
    struct {
      UnaryOp op;
      ASTExpr *operand;
    } unary;

    // Function call
    struct {
      ASTExpr *callee;
      ASTExpr **args;
      int arg_count;
    } call;

    // Method call
    struct {
      ASTExpr *object;
      char *method_name;
      ASTExpr **args;
      int arg_count;
    } method_call;

    // Array index
    struct {
      ASTExpr *array;
      ASTExpr *index;
    } index;

    // Member access
    struct {
      ASTExpr *object;
      char *member_name;
    } member;

    // Assignment
    struct {
      ASTExpr *target;
      ASTExpr *value;
    } assign;

    // New expression
    struct {
      char *class_name;
      ASTExpr **args;
      int arg_count;
    } new_expr;

    // Array literal
    struct {
      ASTExpr **elements;
      int element_count;
    } array;

    // Lambda
    struct {
      char **param_names;
      ASTType **param_types;
      int param_count;
      ASTType *return_type;
      ASTStmt *body;
    } lambda;

    // Ternary
    struct {
      ASTExpr *condition;
      ASTExpr *then_expr;
      ASTExpr *else_expr;
    } ternary;

    // Cast
    struct {
      ASTType *target_type;
      ASTExpr *expr;
    } cast;
  } as;
};

// ============================================================================
// Statement Nodes
// ============================================================================

typedef enum {
  STMT_EXPR,     // expression;
  STMT_VAR,      // var x = expr;
  STMT_BLOCK,    // { ... }
  STMT_IF,       // if (cond) { ... } else { ... }
  STMT_WHILE,    // while (cond) { ... }
  STMT_FOR,      // for (init; cond; update) { ... }
  STMT_SWITCH,   // switch (expr) { case val: ... default: ... }
  STMT_RETURN,   // return expr;
  STMT_BREAK,    // break;
  STMT_CONTINUE, // continue;
} StmtKind;

struct ASTStmt {
  StmtKind kind;
  int line;
  int column;

  union {
    // Expression statement
    struct {
      ASTExpr *expr;
    } expr;

    // Variable declaration
    struct {
      char *name;
      ASTType *type;        // Can be NULL for type inference
      ASTExpr *initializer; // Can be NULL
      bool is_const;
    } var;

    // Block
    struct {
      ASTStmt **statements;
      int statement_count;
    } block;

    // If statement
    struct {
      ASTExpr *condition;
      ASTStmt *then_branch;
      ASTStmt *else_branch; // Can be NULL
    } if_stmt;

    // While loop
    struct {
      ASTExpr *condition;
      ASTStmt *body;
    } while_stmt;

    // For loop
    struct {
      ASTStmt *initializer; // Can be NULL
      ASTExpr *condition;   // Can be NULL (infinite loop)
      ASTExpr *update;      // Can be NULL
      ASTStmt *body;
    } for_stmt;

    // Switch statement
    struct {
      ASTExpr *expr;         // switch(expr)
      ASTExpr **case_values; // case value:
      ASTStmt **case_bodies; // statements for each case
      int case_count;
      ASTStmt *default_body; // default: (can be NULL)
    } switch_stmt;

    // Return statement
    struct {
      ASTExpr *value; // Can be NULL
    } return_stmt;
  } as;
};

// ============================================================================
// Declaration Nodes
// ============================================================================

typedef enum {
  DECL_FUNCTION,
  DECL_CLASS,
  DECL_INTERFACE,
  DECL_IMPORT,
} DeclKind;

typedef struct {
  char *name;
  ASTType *type;
  bool is_public;
} Field;

typedef struct {
  char *name;
  char **param_names;
  ASTType **param_types;
  int param_count;
  ASTType *return_type;
  ASTStmt *body;
  bool is_public;
  bool is_static;
} Method;

struct ASTDecl {
  DeclKind kind;
  int line;
  int column;

  union {
    // Function declaration
    struct {
      char *name;
      char **param_names;
      ASTType **param_types;
      int param_count;
      ASTType *return_type;
      ASTStmt *body;
      bool is_public;
    } function;

    // Class declaration
    struct {
      char *name;
      char *parent_name;      // Can be NULL
      char **interface_names; // Can be NULL
      int interface_count;
      Field *fields;
      int field_count;
      Method *methods;
      int method_count;
    } class_decl;

    // Interface declaration
    struct {
      char *name;
      Method *methods; // Method signatures only (no body)
      int method_count;
    } interface_decl;

    // Import declaration
    struct {
      char *module_path; // e.g., "std.io"
    } import;
  } as;
};

// ============================================================================
// Program (Root Node)
// ============================================================================

typedef struct {
  ASTDecl **declarations;
  int declaration_count;
  char *filename;
} ASTProgram;

// ============================================================================
// AST Construction Functions
// ============================================================================

// Types
ASTType *ast_type_primitive(TypeKind kind, int line, int column);
ASTType *ast_type_class(const char *name, int line, int column);
ASTType *ast_type_array(ASTType *element_type, int line, int column);
ASTType *ast_type_nullable(ASTType *inner_type, int line, int column);
void ast_type_free(ASTType *type);

// Expressions
ASTExpr *ast_expr_int(long long value, int line, int column);
ASTExpr *ast_expr_float(double value, int line, int column);
ASTExpr *ast_expr_string(const char *value, int line, int column);
ASTExpr *ast_expr_char(char value, int line, int column);
ASTExpr *ast_expr_bool(bool value, int line, int column);
ASTExpr *ast_expr_null(int line, int column);
ASTExpr *ast_expr_identifier(const char *name, int line, int column);
ASTExpr *ast_expr_binary(BinaryOp op, ASTExpr *left, ASTExpr *right, int line,
                         int column);
ASTExpr *ast_expr_unary(UnaryOp op, ASTExpr *operand, int line, int column);
ASTExpr *ast_expr_call(ASTExpr *callee, ASTExpr **args, int arg_count, int line,
                       int column);
ASTExpr *ast_expr_new(const char *class_name, ASTExpr **args, int arg_count,
                      int line, int column);
ASTExpr *ast_expr_new_instance(const char *class_name, ASTExpr **args,
                               int arg_count, int line, int column);
void ast_expr_free(ASTExpr *expr);

// Statements
ASTStmt *ast_stmt_expr(ASTExpr *expr, int line, int column);
ASTStmt *ast_stmt_var(const char *name, ASTType *type, ASTExpr *init,
                      bool is_const, int line, int column);
ASTStmt *ast_stmt_block(ASTStmt **statements, int count, int line, int column);
ASTStmt *ast_stmt_if(ASTExpr *cond, ASTStmt *then_br, ASTStmt *else_br,
                     int line, int column);
ASTStmt *ast_stmt_while(ASTExpr *cond, ASTStmt *body, int line, int column);
ASTStmt *ast_stmt_for(ASTStmt *init, ASTExpr *cond, ASTExpr *update,
                      ASTStmt *body, int line, int column);
ASTStmt *ast_stmt_return(ASTExpr *value, int line, int column);
ASTStmt *ast_stmt_break(int line, int column);
ASTStmt *ast_stmt_continue(int line, int column);
ASTStmt *ast_stmt_switch(ASTExpr *expr, ASTExpr **case_values,
                         ASTStmt **case_bodies, int case_count,
                         ASTStmt *default_body, int line, int column);
void ast_stmt_free(ASTStmt *stmt);

// Declarations
ASTDecl *ast_decl_function(const char *name, char **param_names,
                           ASTType **param_types, int param_count,
                           ASTType *return_type, ASTStmt *body, bool is_public,
                           int line, int column);
ASTDecl *ast_decl_import(const char *module_path, int line, int column);
void ast_decl_free(ASTDecl *decl);

// Program
ASTProgram *ast_program_new(const char *filename);
void ast_program_add_decl(ASTProgram *program, ASTDecl *decl);
void ast_program_free(ASTProgram *program);

// Utilities
void ast_print(ASTProgram *program);

#endif // NOVA_AST_H
