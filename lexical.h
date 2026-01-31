/**
 * lexical.h
 * ----------------------------------------------------------
 * Header file for lexical classification helper functions.
 *
 * These functions are used by the lexer to identify:
 *   - Keywords
 *   - Operators
 *   - Delimiters
 *   - Double-character operators
 *
 * Also contains external declarations for:
 *   - Global keyword list
 *   - Global double-operator list
 *   - Global shared token buffer
 * ----------------------------------------------------------
 */

#ifndef LEXICAL_H
#define LEXICAL_H

/*----------------------------------------------------------
 * Function: iskeyword
 * Purpose : Checks whether a string matches a C keyword
 * Params  : keywords[] — list of keywords
 *           buffer     — lexeme to check
 * Returns : 1 if keyword, else 0
 *----------------------------------------------------------*/
int iskeyword(char *keywords[], char *buffer);

/*----------------------------------------------------------
 * Function: isoperator
 * Purpose : Checks whether a character is a valid operator
 * Returns : 1 if operator, else 0
 *----------------------------------------------------------*/
int isoperator(char ch);

/*----------------------------------------------------------
 * Function: isdelimeter
 * Purpose : Checks whether a character is a delimiter
 * Returns : 1 if delimiter, else 0
 *----------------------------------------------------------*/
int isdelimeter(char ch);

/*----------------------------------------------------------
 * Function: isdoubleoperator
 * Purpose : Checks whether two characters form a valid
 *           double-character operator (example: <=, ==, ++)
 * Params  : doubleOperators[] — list of operators
 *           buffer            — holds two-character lexeme
 * Returns : 1 if valid operator, else 0
 *----------------------------------------------------------*/
int isdoubleoperator(char *doubleOperators[], char *buffer);

/*----------------------------------------------------------
 * External global arrays (defined in lexical.c)
 *----------------------------------------------------------*/
extern char *keywords[];          // List of C keywords
extern char *doubleOperators[];   // List of two-character operators

/*----------------------------------------------------------
 * Global token buffer used by token.c and main.c
 *----------------------------------------------------------*/
extern char buffer[100];


extern int leftpara,rightpara;
extern int leftbracket,rightbracket;
extern int leftbraces, rightbraces;

#endif
