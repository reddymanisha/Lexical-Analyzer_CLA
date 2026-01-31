#ifndef TOKEN_H
#define TOKEN_H

#include <stdio.h>

/*------------------------------------------------------------
 * Function Prototypes for Token Handling
 *
 * These functions are used by the lexical analyzer to detect
 * and classify different types of tokens such as identifiers,
 * string literals, numbers, operators, and delimiters.
 *------------------------------------------------------------*/

/* Handles string literals such as "Hello" */
void handleStringLiteral(FILE *fp, char ch);

/* Handles character literals such as 'A', '\n' */
void handleCharacterLiteral(FILE *fp, char ch);

/* Handles identifiers and keywords */
void handleIdentifier(FILE *fp, char ch);

/* Handles all kinds of numeric literals (decimal/octal/hex/bin/float) */
void handleNumber(FILE *fp, char ch);

/* Handles delimiters like ; , ( ) [ ] { } */
void handleDelimiter(FILE *fp, char ch);

/* Handles operators like + - * / % && || == etc. */
void handleOperator(FILE *fp, char ch);

/* Reads and classifies decimal or floating-point values */
void isdecimal(FILE *fp, char *buffer, int *index);

/* Reads octal constants such as 0755 */
void isoctal(FILE *fp, char *buffer, int *index);

/* Reads hexadecimal constants such as 0x1A3F */
void ishexa(FILE *fp, char *buffer, int *index);

/* Reads binary constants such as 0b10101 */
void isbinary(FILE *fp, char *buffer, int *index);

/* Handles floating numbers with exponent and suffix */
void isfloat(FILE *fp, char *buffer, int *index);

void checkparanthesis();



#endif
