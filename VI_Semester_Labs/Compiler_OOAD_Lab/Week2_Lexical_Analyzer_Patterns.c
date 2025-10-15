#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Token types
typedef enum {
    KEYWORD, IDENTIFIER, NUMBER, OPERATOR, DELIMITER, STRING_LITERAL, COMMENT, INVALID
} TokenType;

// Token structure
typedef struct {
    char lexeme[100];
    TokenType type;
} Token;

// Check if string matches keyword pattern
int matchKeyword(char *str) {
    char *keywords[] = {"int", "float", "char", "if", "else", "while", 
                       "for", "return", "void", "break", "continue"};
    for (int i = 0; i < 11; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// Check if string matches identifier pattern [a-zA-Z_][a-zA-Z0-9_]*
int matchIdentifier(char *str) {
    if (!isalpha(str[0]) && str[0] != '_')
        return 0;
    
    for (int i = 1; str[i] != '\0'; i++) {
        if (!isalnum(str[i]) && str[i] != '_')
            return 0;
    }
    return 1;
}

// Check if string matches number pattern [0-9]+(\.[0-9]+)?
int matchNumber(char *str) {
    int dotCount = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '.') {
            dotCount++;
            if (dotCount > 1) return 0;
        } else if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Get token type based on pattern
TokenType getTokenType(char *lexeme) {
    if (matchKeyword(lexeme))
        return KEYWORD;
    else if (matchNumber(lexeme))
        return NUMBER;
    else if (matchIdentifier(lexeme))
        return IDENTIFIER;
    else
        return INVALID;
}

// Tokenize input
int tokenize(char *input, Token tokens[]) {
    int i = 0, j = 0, tokenCount = 0;
    int len = strlen(input);
    char buffer[100];
    
    while (i < len) {
        // Skip whitespace
        if (isspace(input[i])) {
            i++;
            continue;
        }
        
        // String literals
        if (input[i] == '"') {
            j = 0;
            buffer[j++] = input[i++];
            while (i < len && input[i] != '"') {
                buffer[j++] = input[i++];
            }
            if (i < len) buffer[j++] = input[i++];
            buffer[j] = '\0';
            strcpy(tokens[tokenCount].lexeme, buffer);
            tokens[tokenCount++].type = STRING_LITERAL;
            continue;
        }
        
        // Single character tokens
        if (strchr("+-*/=<>!&|;,(){}[]", input[i])) {
            sprintf(tokens[tokenCount].lexeme, "%c", input[i]);
            tokens[tokenCount++].type = (strchr(";,(){}[]", input[i]) ? 
                                        DELIMITER : OPERATOR);
            i++;
            continue;
        }
        
        // Multi-character tokens
        j = 0;
        while (i < len && !isspace(input[i]) && 
               !strchr("+-*/=<>!&|;,(){}[]\"", input[i])) {
            buffer[j++] = input[i++];
        }
        buffer[j] = '\0';
        
        if (j > 0) {
            strcpy(tokens[tokenCount].lexeme, buffer);
            tokens[tokenCount++].type = getTokenType(buffer);
        }
    }
    
    return tokenCount;
}

// Print token type
void printTokenType(TokenType type) {
    char *types[] = {"KEYWORD", "IDENTIFIER", "NUMBER", "OPERATOR", 
                    "DELIMITER", "STRING_LITERAL", "COMMENT", "INVALID"};
    printf("%-15s", types[type]);
}

int main() {
    char input[] = "int main() { int x = 42; char str = \"Hello\"; return 0; }";
    Token tokens[100];
    
    printf("Pattern-based Lexical Analyzer\n");
    printf("Input: %s\n\n", input);
    
    int tokenCount = tokenize(input, tokens);
    
    printf("%-20s %-15s\n", "LEXEME", "TOKEN TYPE");
    printf("---------------------------------------\n");
    
    for (int i = 0; i < tokenCount; i++) {
        printf("%-20s ", tokens[i].lexeme);
        printTokenType(tokens[i].type);
        printf("\n");
    }
    
    return 0;
}

/*
Sample Output:
Pattern-based Lexical Analyzer
Input: int main() { int x = 42; char str = "Hello"; return 0; }

LEXEME               TOKEN TYPE     
---------------------------------------
int                  KEYWORD        
main                 IDENTIFIER     
(                    DELIMITER      
)                    DELIMITER      
{                    DELIMITER      
int                  KEYWORD        
x                    IDENTIFIER     
=                    OPERATOR       
42                   NUMBER         
;                    DELIMITER      
char                 KEYWORD        
str                  IDENTIFIER     
=                    OPERATOR       
"Hello"              STRING_LITERAL 
;                    DELIMITER      
return               KEYWORD        
0                    NUMBER         
;                    DELIMITER      
}                    DELIMITER      
*/
