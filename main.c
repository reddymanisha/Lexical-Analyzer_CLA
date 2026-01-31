/*
 ============================================================================
    File        : main.c
    Purpose     : Driver program for the Lexical Analyzer
    Description :
        This module reads characters sequentially from the input source file
        (file.txt) and classifies them into tokens such as identifiers,
        keywords, numeric constants, string literals, character literals,
        operators, and delimiters.

        For each detected token, the program calls the appropriate handler
        function defined in lexical.h. Strict error checking is performed for
        malformed literals and unknown symbols.

        The program continues scanning until EOF and prints the tokens in the
        order they are detected.

    Author      : GADDAM MANISHA
 ============================================================================
*/

#include <stdio.h>
#include "lexical.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "token.h"

// Global buffer declared in token.c and used across lexical functions
extern char buffer[100];

int leftpara = 0,rightpara = 0;
int leftbracket = 0,rightbracket = 0;
int leftbraces = 0, rightbraces = 0;


int main()
{
    // Open the source file for lexical analysis
    FILE *fp = fopen("file.txt", "r");
    if(fp == NULL)
    {
        printf("Could not open file.txt\n");
        return 0;
    }

    char ch;

    // Read the input file character by character until end-of-file
    while((ch = fgetc(fp)) != EOF)
    {
        /*---------------------------------------------------------
            STRING LITERAL  →  "example"
          ---------------------------------------------------------*/
        if(ch == '"')
        {
            handleStringLiteral(fp, ch);
        }

        /*---------------------------------------------------------
            CHARACTER LITERAL  →  'a'
          ---------------------------------------------------------*/
        else if(ch == '\'')
        {
            handleCharacterLiteral(fp, ch);
        }

        /*---------------------------------------------------------
            NUMBERS (Decimal, Float, Hex, Octal, Binary)
            Starts with a digit
          ---------------------------------------------------------*/
        else if(isdigit(ch))
        {
            handleNumber(fp, ch);
        }

        /*---------------------------------------------------------
            DELIMITERS → ; , ( ) { } [ ]
            Checked using isdelimeter()
          ---------------------------------------------------------*/
        else if(isdelimeter(ch))
        {
            handleDelimiter(fp, ch);
        }

        /*---------------------------------------------------------
            OPERATORS  →  + - * / == != || <= >=
            Also contains a fix for exponent forms like 3.4e+5
          ---------------------------------------------------------*/
        else if(isoperator(ch))
        {
            
            // Example: 1.23e+5  → '+' must NOT be taken as operator
            if ((ch == '+' || ch == '-') && buffer[0] != '\0')
            {
                int len = strlen(buffer);

                // If previous token ended with 'e' or 'E', it's exponent
                if (len > 0 && (buffer[len - 1] == 'e' || buffer[len - 1] == 'E'))
                {
                    // Push back the char to be handled by number parser
                    ungetc(ch, fp);
                    continue;
                }
            }

            handleOperator(fp, ch);
        }

        /*---------------------------------------------------------
            IDENTIFIER or KEYWORD
            Starts with alphabet or underscore
          ---------------------------------------------------------*/
        else if(isalpha(ch) || ch == '_')
        {
            handleIdentifier(fp, ch);
        }

        /*---------------------------------------------------------
            UNKNOWN SYMBOLS
            Anything not alphanumeric, operator, delimiter, or whitespace
          ---------------------------------------------------------*/
        else if(!isspace(ch))  // Ignore spaces, tabs, and newlines
        {
            printf("ERROR: Unknown symbol '%c'\n", ch);
            exit(EXIT_FAILURE);
        }
    } // End of while loop scanning characters



    // Close input file
    fclose(fp);

    checkparanthesis();

    return 0;
}