/**
 * lexical.c
 * ----------------------------------------------
 * Contains helper functions for lexical analysis:
 *  - Keyword checking
 *  - Operator checking
 *  - Delimiter checking
 *  - Double-operator checking
 *
 * These functions are used by the main lexer (token.c)
 * to classify tokens while scanning the input source file.
 * ----------------------------------------------
 */

#include <stdio.h>
#include "lexical.h"
#include <string.h>
#include <ctype.h>

/*------------------------------------------------------------
 * List of all C language keywords (32 keywords)
 *------------------------------------------------------------*/
char *keywords[] = {
    "auto", "double", "int", "struct",
    "break", "else", "long", "switch",
    "case", "enum", "register", "typedef",
    "char", "extern", "return", "union",
    "const", "float", "short", "unsigned",
    "continue", "for", "signed", "void",
    "default", "goto", "sizeof", "volatile",
    "do", "if", "static", "while"
};

/*------------------------------------------------------------
 * List of single-character operators
 *------------------------------------------------------------*/
char Operators[] = {
    '+', '-', '*', '/', '%',
    '>', '<', '!', '&', '|',
    '^', '~', '=', '?', ':', ','
};

/*------------------------------------------------------------
 * List of double-character operators
 *------------------------------------------------------------*/
char *doubleOperators[] = {
    "++", "--", "==", "!=",
    "<=", ">=", "+=", "-=",
    "*=", "/=", "%=", "&&",
    "||", "<<", ">>", "&=",
    "|=", "^="
};

/*------------------------------------------------------------
 * List of delimiter characters
 *------------------------------------------------------------*/
char delimiters[] = {
    ';', '{', '}', '(', ')',
    '[', ']', ',', '.', ':',
    '"', '\'', '#', '\\'
};

/*------------------------------------------------------------
 * Function: iskeyword
 * Purpose : Checks if a given string matches a C keyword
 * Return  : 1 if keyword, otherwise 0
 *------------------------------------------------------------*/
int iskeyword(char *keywords[], char *buffer)
{
    for (int i = 0; i < 32; i++)
    {
        if (strcmp(keywords[i], buffer) == 0)
            return 1;
    }
    return 0;
}

/*------------------------------------------------------------
 * Function: isoperator
 * Purpose : Checks if a character is an operator
 * Return  : 1 if operator, otherwise 0
 *------------------------------------------------------------*/
int isoperator(char ch)
{
    return (strchr(Operators, ch) != NULL);
}

/*------------------------------------------------------------
 * Function: isdelimeter
 * Purpose : Checks if a character is a delimiter
 * Return  : 1 if delimiter, otherwise 0
 *------------------------------------------------------------*/
int isdelimeter(char ch)
{
    return (strchr(delimiters, ch) != NULL);
}

/*------------------------------------------------------------
 * Function: isdoubleoperator
 * Purpose : Checks if a two-character string is a valid operator
 * Return  : 1 if double operator, otherwise 0
 *------------------------------------------------------------*/
int isdoubleoperator(char *doubleOperators[], char *buffer)
{
    for (int i = 0; i < 18; i++)
    {
        if (strcmp(doubleOperators[i], buffer) == 0)
            return 1;
    }
    return 0;
}
