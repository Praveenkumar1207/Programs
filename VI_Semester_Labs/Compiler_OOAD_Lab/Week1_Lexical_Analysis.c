#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Check if string is a keyword
int isKeyword(char *str) {
    char *keywords[] = {"int", "float", "if", "else", "while", "for", 
                       "return", "void", "char", "double"};
    int numKeywords = 10;
    
    for (int i = 0; i < numKeywords; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// Check if character is operator
int isOperator(char ch) {
    char operators[] = {'+', '-', '*', '/', '=', '<', '>', '!', '&', '|'};
    int numOperators = 10;
    
    for (int i = 0; i < numOperators; i++) {
        if (ch == operators[i])
            return 1;
    }
    return 0;
}

// Check if character is delimiter
int isDelimiter(char ch) {
    char delimiters[] = {';', ',', '(', ')', '{', '}', '[', ']', ' ', '\t', '\n'};
    int numDelimiters = 11;
    
    for (int i = 0; i < numDelimiters; i++) {
        if (ch == delimiters[i])
            return 1;
    }
    return 0;
}

// Main lexical analyzer function
void lexicalAnalyzer(char *input) {
    int i = 0, j = 0;
    int len = strlen(input);
    char buffer[100];
    
    printf("\n%-15s %-15s\n", "TOKEN", "TYPE");
    printf("-----------------------------------\n");
    
    while (i < len) {
        // Skip whitespace
        if (input[i] == ' ' || input[i] == '\t' || input[i] == '\n') {
            i++;
            continue;
        }
        
        // Check for operators
        if (isOperator(input[i])) {
            printf("%-15c %-15s\n", input[i], "OPERATOR");
            i++;
            continue;
        }
        
        // Check for delimiters
        if (isDelimiter(input[i])) {
            if (input[i] != ' ' && input[i] != '\t' && input[i] != '\n')
                printf("%-15c %-15s\n", input[i], "DELIMITER");
            i++;
            continue;
        }
        
        // Check for numbers
        if (isdigit(input[i])) {
            j = 0;
            while (i < len && (isdigit(input[i]) || input[i] == '.')) {
                buffer[j++] = input[i++];
            }
            buffer[j] = '\0';
            printf("%-15s %-15s\n", buffer, "NUMBER");
            continue;
        }
        
        // Check for identifiers and keywords
        if (isalpha(input[i]) || input[i] == '_') {
            j = 0;
            while (i < len && (isalnum(input[i]) || input[i] == '_')) {
                buffer[j++] = input[i++];
            }
            buffer[j] = '\0';
            
            if (isKeyword(buffer))
                printf("%-15s %-15s\n", buffer, "KEYWORD");
            else
                printf("%-15s %-15s\n", buffer, "IDENTIFIER");
            continue;
        }
        
        i++;
    }
}

int main() {
    char input[] = "int main() { int x = 10; float y = 20.5; return 0; }";
    
    printf("Lexical Analyzer\n");
    printf("Input: %s\n", input);
    
    lexicalAnalyzer(input);
    
    return 0;
}

/*
Sample Output:
Lexical Analyzer
Input: int main() { int x = 10; float y = 20.5; return 0; }

TOKEN           TYPE           
-----------------------------------
int             KEYWORD        
main            IDENTIFIER     
(               DELIMITER      
)               DELIMITER      
{               DELIMITER      
int             KEYWORD        
x               IDENTIFIER     
=               OPERATOR       
10              NUMBER         
;               DELIMITER      
float           KEYWORD        
y               IDENTIFIER     
=               OPERATOR       
20.5            NUMBER         
;               DELIMITER      
return          KEYWORD        
0               NUMBER         
;               DELIMITER      
}               DELIMITER      
*/
