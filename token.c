/*
 ============================================================================
    File        : token.c / lexical functions
    Purpose     : Implements token recognition routines used by the lexical analyzer.
    Description :
        This module defines the functions responsible for recognizing and
        validating different types of tokens such as string literals,
        character literals, numbers (decimal, float, hex, octal, binary),
        identifiers, keywords, operators, and delimiters.

        Every handler function receives characters from the main scanner and
        processes the token until its completion. The global buffer[] array is
        used across all token functions to accumulate characters while building
        tokens.

        Strict validation is enforced to detect malformed literals and
        unexpected characters. All error messages are printed immediately,
        after which execution terminates.
 ============================================================================
*/

#include "token.h"
#include "lexical.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Global token buffer used to accumulate token characters
char buffer[100];

/*
 ============================================================================
    FUNCTION: handleStringLiteral()
    PURPOSE :
        Processes a string literal that begins with double quotes (").
        Continuously reads characters until a matching closing quote is found.
        Newlines and EOF inside string cause an immediate error.
 ============================================================================
*/
void handleStringLiteral(FILE *fp, char ch)
{
    memset(buffer, 0, sizeof(buffer));
    int index = 0;

    buffer[index++] = ch; // Store opening quote

    // Read characters until closing double-quote
    while((ch = fgetc(fp)) != EOF && ch != '"')
    {
        // Strings cannot span multiple lines
        if(ch == '\n')
        {
            printf("ERROR: Unterminated string literal\n");
            exit(EXIT_FAILURE);
        }

        // Store each character inside the string
        if(index < 99)
            buffer[index++] = ch;
    }

    // If EOF reached without finding closing quote
    if(ch == EOF)
    {
        printf("ERROR: Unterminated string literal\n");
        exit(EXIT_FAILURE);
    }

    // Append closing quote
    if(ch == '"')
        buffer[index++] = '"';

    buffer[index] = '\0';

    // Check for empty string ""
    if(buffer[0] == '"' && buffer[1] == '"')
    {
        printf("ERROR: Empty string literal\n");
        exit(EXIT_FAILURE);
    }

    printf("String Literal : %s\n", buffer);
}

/*
 ============================================================================
    FUNCTION: handleCharacterLiteral()
    PURPOSE :
        Processes character literals of the form 'a'.
        Ensures exactly one character is enclosed inside quotes.
 ============================================================================
*/
void handleCharacterLiteral(FILE *fp, char ch)
{
    memset(buffer, 0, sizeof(buffer));

    int index = 0;

    buffer[index++] = ch; // opening '

    ch = fgetc(fp); // read the actual character

    if(ch == '\n' || ch == EOF)
    {
        printf("ERROR: Unterminated character literal\n");
        exit(EXIT_FAILURE);
    }

    buffer[index++] = ch;

    // Expect closing '
    char closing = fgetc(fp);
    if(closing != '\'')
    {
        printf("ERROR: Invalid character literal\n");
        exit(EXIT_FAILURE);
    }

    buffer[index++] = closing;
    buffer[index] = '\0';

    printf("Character literal : %s\n", buffer);
}

/*
 ============================================================================
    FUNCTION: handleNumber()
    PURPOSE :
        Handles numeric constants including:
            - Decimal
            - Floating point
            - Octal
            - Hexadecimal
            - Binary
 ============================================================================
*/
void handleNumber(FILE *fp, char ch)
{
    memset(buffer, 0, sizeof(buffer));

    int index = 0;
    buffer[index++] = ch;

    // Number starts with '0' → may be hex, octal, binary
    if(ch == '0')
    {
        char next = fgetc(fp);

        // Hexadecimal: 0x or 0X
        if(next == 'x' || next == 'X')
        {
            buffer[index++] = next;
            ishexa(fp, buffer, &index);
            return;
        }

        // Binary: 0b or 0B
        if(next == 'b' || next == 'B')
        {
            buffer[index++] = next;
            isbinary(fp, buffer, &index);
            return;
        }

        // Octal
        if(isdigit(next))
        {
            buffer[index++] = next;
            isoctal(fp, buffer, &index);
            return;
        }

        // Just the number zero
        if(next != EOF)
            ungetc(next, fp);

        buffer[index] = '\0';
        printf("Zero constant : %s\n", buffer);
        return;
    }

    // Decimal or floating-point
    isdecimal(fp, buffer, &index);
}

/*
 ============================================================================
    FUNCTION: handleDelimiter()
    PURPOSE :
        Prints delimiters such as ; , ( ) { } [ ].
 ============================================================================
*/
void handleDelimiter(FILE *fp, char ch)
{
    switch(ch)
    {
        case '(' : leftpara++;
                   break;
        case ')' : rightpara++;
                   if(rightpara > leftpara)
                        printf("ERROR: Mismatched ')' - no matching '('\n");
                   break;
        case '[' : leftbracket++;
                   break;
        case ']' : rightbracket++;
                   if(rightbracket > leftbracket)
                        printf("ERROR: Mismatched ']' - no matching '['\n");
                   break;
        case '{' : leftbraces++;
                   break;
        case '}' : rightbraces++;
                   if(rightbraces > leftbraces)
                        printf("ERROR: Mismatched '}' - no matching '{'\n");
                   break;
    }
    printf("Delimeter : %c\n", ch);
}

/*
 ============================================================================
    FUNCTION: handleOperator()
    PURPOSE :
        Recognizes single and double-character operators.
 ============================================================================
*/
void handleOperator(FILE *fp, char ch)
{
    memset(buffer, 0, sizeof(buffer));

    int index = 0;
    buffer[index++] = ch;

    char next_char = fgetc(fp);

    if(next_char != EOF)
    {
        buffer[index++] = next_char;
        buffer[index] = '\0';

        // Check if it's a valid two-character operator (==, !=, <=, etc.)
        if(isdoubleoperator(doubleOperators, buffer))
        {
            printf("Operator : %s\n", buffer);
            return;
        }
        else
        {
            // Not a double operator → push back second character
            ungetc(next_char, fp);
            buffer[1] = '\0';
            printf("Operator : %s\n", buffer);
            return;
        }
    }
    else
    {
        buffer[1] = '\0';
        printf("Operator : %s\n", buffer);
    }
}

/*
 ============================================================================
    FUNCTION: handleIdentifier()
    PURPOSE :
        Recognizes identifiers and keywords.
 ============================================================================
*/
void handleIdentifier(FILE *fp, char ch)
{
    memset(buffer, 0, sizeof(buffer));

    int index = 0;

    buffer[index++] = ch;

    // Continue reading alphabets, digits, and underscores
    while((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '_'))
    {
        if(index < 99)
            buffer[index++] = ch;
    }

    if(ch != EOF)
        ungetc(ch, fp);

    buffer[index] = '\0';

    // Keyword check
    if(iskeyword(keywords, buffer))
        printf("Keyword : %s\n", buffer);

    // Identifier check
    else if(!(isdigit(buffer[0])))
        printf("Identifier : %s\n", buffer);
}

/*
 ============================================================================
    FUNCTION: ishexa()
    PURPOSE :
        Validates and prints hexadecimal constants.
 ============================================================================
*/
void ishexa(FILE *fp, char *buffer, int *index)
{
    char ch;
    int flag = 0;

    // Read hex digits
    while((ch = fgetc(fp)) != EOF && isxdigit(ch))
    {
        flag = 1;
        buffer[(*index)++] = ch;
    }

    // Hex must contain at least one digit
    if(flag == 0)
    {
        printf("ERROR : Invalid HEX (no digits after 0x)\n");
        exit(EXIT_FAILURE);
    }

    // Invalid trailing characters
    if(isalpha(ch) && !isxdigit(ch))
    {
        printf("ERROR : Invalid HEX number\n");
        exit(EXIT_FAILURE);
    }

    if(ch != EOF)
        ungetc(ch, fp);

    buffer[*index] = '\0';

    printf("Hexadecimal constant : %s\n", buffer);
}

/*
 ============================================================================
    FUNCTION: isoctal()
    PURPOSE :
        Validates octal constants (digits 0–7 only).
 ============================================================================
*/
void isoctal(FILE *fp, char *buffer, int *index)
{
    char ch;

    // Continue reading digits
    while((ch = fgetc(fp)) != EOF && isdigit(ch))
    {
        // 8 or 9 are invalid in octal
        if(ch == '8' || ch == '9')
        {
            printf("ERROR : Invalid octal literal\n");
            exit(EXIT_FAILURE);
        }
        else if(isalpha(ch))
        {
            printf("ERROR : Invalid octal format\n");
            exit(EXIT_FAILURE);
        }

        buffer[(*index)++] = ch;
    }

    if(ch != EOF)
        ungetc(ch, fp);

    buffer[*index] = '\0';

    printf("Octal constant : %s\n", buffer);
}

/*------------------------------------------------------------
 * Function : isbinary()
 * Purpose  : Reads and validates a binary constant (0bxxxx)
 * Arguments:
 *      fp      - File pointer to input source
 *      buffer  - Token buffer to store the binary literal
 *      index   - Current write index in buffer
 * Notes:
 *      - Accepts only digits '0' and '1'
 *      - Detects invalid trailing characters
 *------------------------------------------------------------*/
void isbinary(FILE *fp, char *buffer, int *index)
{
    char ch;
    int flag = 0;

    // Read binary digits (0 or 1)
    while((ch = fgetc(fp)) != EOF && (ch == '0' || ch == '1'))
    {
        flag = 1;
        buffer[(*index)++] = ch;
    }

    // Check if no digits were found after 0b
    if(flag == 0)
    {
        printf("ERROR : Invalid binary literal (no digits after 0b)\n");
        exit(EXIT_FAILURE);
    }

    // If alphabet or digit > '1', format is invalid
    if(isalpha(ch) || (isdigit(ch) && ch > '1'))
    {
        printf("ERROR : Invalid binary format\n");
        exit(EXIT_FAILURE);
    }

    // Put back the extra read character
    if(ch != EOF)
        ungetc(ch, fp);

    buffer[*index] = '\0';

    printf("Binary constant : %s\n", buffer);
}

/*------------------------------------------------------------
 * Function : isdecimal()
 * Purpose  : Reads decimal numbers (integer or floating)
 * Arguments:
 *      fp      - File pointer
 *      buffer  - Token buffer
 *      index   - Current write index
 * Notes:
 *      - Supports:
 *            • Integers        (123)
 *            • Floating        (12.34)
 *            • Scientific      (1.23e+10)
 *------------------------------------------------------------*/
void isdecimal(FILE *fp, char *buffer, int *index)
{
    char ch;

    // Read initial digits
    while((ch = fgetc(fp)) != EOF && isdigit(ch))
        buffer[(*index)++] = ch;

    // Check for decimal point
    if(ch == '.')
    {
        buffer[(*index)++] = ch;

        // Read digits after decimal
        while((ch = fgetc(fp)) != EOF && isdigit(ch))
            buffer[(*index)++] = ch;
    }

    // Check for exponent part (e/E)
    if(ch == 'e' || ch == 'E')
    {
        buffer[(*index)++] = ch;

        // Optional + or -
        char sign = fgetc(fp);
        if(sign == '+' || sign == '-')
            buffer[(*index)++] = sign;
        else
            ungetc(sign, fp);

        int flag = 0;

        // Exponent digits
        while((ch = fgetc(fp)) != EOF && isdigit(ch))
        {
            buffer[(*index)++] = ch;
            flag = 1;
        }

        // No digits after e/E → error
        if(flag == 0)
        {
            printf("ERROR : Invalid exponent format\n");
            exit(EXIT_FAILURE);
        }
    }

    // Put back last non-numeric character
    if(ch != EOF)
        ungetc(ch, fp);

    buffer[*index] = '\0';

    // Classification
    if(strchr(buffer, '.') || strchr(buffer, 'e') || strchr(buffer, 'E'))
        printf("Double constant : %s\n", buffer);
    else
        printf("Decimal constant : %s\n", buffer);
}

/*------------------------------------------------------------
 * Function : isfloat()
 * Purpose  : Handles float constants with exponent part
 * Arguments:
 *      fp      - File pointer
 *      buffer  - Token storage buffer
 *      index   - Current write index
 * Notes:
 *      - Supports float with exponent:
 *            1.23e+10f
 *            4.5e-2L
 *------------------------------------------------------------*/
void isfloat(FILE *fp, char *buffer, int *index)
{
    char ch;

    // Read exponent symbol (e/E already detected by caller)
    ch = fgetc(fp);
    buffer[(*index)++] = ch;

    // Optional sign after exponent
    ch = fgetc(fp);
    if (ch == '+' || ch == '-') {
        buffer[(*index)++] = ch;
    } else {
        ungetc(ch, fp);
    }

    // Exponent digits
    int flag = 0;
    while ((ch = fgetc(fp)) != EOF && isdigit(ch)) {
        buffer[(*index)++] = ch;
        flag = 1;
    }

    if (flag == 0) {
        printf("ERROR: Invalid float (no digits after exponent)\n");
        exit(EXIT_FAILURE);
    }

    // Put back character if needed
    if (ch != EOF)
        ungetc(ch, fp);

    // Check suffix f/F/L/l
    ch = fgetc(fp);
    if (ch == 'f' || ch == 'F') {
        buffer[(*index)++] = ch;
        buffer[*index] = '\0';
        printf("Float constant : %s\n", buffer);
        return;
    }
    else if (ch == 'l' || ch == 'L') {
        buffer[(*index)++] = ch;
        buffer[*index] = '\0';
        printf("Long double constant : %s\n", buffer);
        return;
    }
    else if (isalpha(ch)) {
        printf("ERROR: Invalid float (trailing letter)\n");
        exit(EXIT_FAILURE);
    }

    // No suffix → double
    if (ch != EOF)
        ungetc(ch, fp);

    buffer[*index] = '\0';
    printf("Double constant : %s\n", buffer);
}

void checkparanthesis()
{
    if(leftpara > rightpara)
        printf("ERROR: Unclosed '(' -> Missing %d ')'\n", leftpara - rightpara);
    if(leftbracket > rightbracket)
        printf("ERROR: Unclosed '[' -> Missing %d ']'\n", leftbracket - rightbracket);
    if(leftbraces > rightbraces)
       printf("ERROR: Unclosed '{' -> Missing %d '}'\n", leftbraces - rightbraces);
    
}