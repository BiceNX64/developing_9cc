#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// token kind
typedef enum{
  TK_RESERVED,
  TK_NUM,
  TK_EOF,
} TokenKind;

// token type
typedef struct Token Token;
struct Token{
  TokenKind kind; // tokenkind
  Token *next;    // next token
  int val;        // if kind is TK_NUM, it's value
  char *str;      // Token string
  int len;        // Token length
};

// input program
extern char *user_input;

// current token
extern Token *token;

// error reporting
void error(char *fmt, ...);
void error_at(char *loc, char *fmt, ...);

// tokenizer
Token *tokenize();

// AST node
typedef enum{
  ND_ADD, // +
  ND_SUB, // -
  ND_MUL, // *
  ND_DIV, // /
  ND_EQ,  // ==
  ND_NE,  // !=
  ND_LT,  // <
  ND_LE,  // <=
  ND_NUM, // integer
} NodeKind;

typedef struct Node Node;
struct Node{
  NodeKind kind; // Node kind
  Node *lhs;     // left-hand side
  Node *rhs;     // right-hand side
  int val;       // used if kind == ND_NUM
};

// parser
Node *expr();

// code generator
void gen(Node *node);
