#include <stdio.h>
#include <string.h>
#include <ctype.h>

char input[100];
int pos = 0;

// Grammar: E -> E + T | T, T -> T * F | F, F -> (E) | id
// Converted to: E -> TE', E' -> +TE' | ε, T -> FT', T' -> *FT' | ε, F -> (E) | id

// Match current character
int match(char expected) {
    if (input[pos] == expected) {
        pos++;
        return 1;
    }
    return 0;
}

// Forward declarations
void E();
void Eprime();
void T();
void Tprime();
void F();

// E -> TE'
void E() {
    printf("E -> TE'\n");
    T();
    Eprime();
}

// E' -> +TE' | ε
void Eprime() {
    if (input[pos] == '+') {
        printf("E' -> +TE'\n");
        match('+');
        T();
        Eprime();
    } else {
        printf("E' -> ε\n");
    }
}

// T -> FT'
void T() {
    printf("T -> FT'\n");
    F();
    Tprime();
}

// T' -> *FT' | ε
void Tprime() {
    if (input[pos] == '*') {
        printf("T' -> *FT'\n");
        match('*');
        F();
        Tprime();
    } else {
        printf("T' -> ε\n");
    }
}

// F -> (E) | id
void F() {
    if (input[pos] == '(') {
        printf("F -> (E)\n");
        match('(');
        E();
        match(')');
    } else if (isalpha(input[pos])) {
        printf("F -> id\n");
        while (isalnum(input[pos])) pos++;
    }
}

int main() {
    printf("Recursive Descent Parser\n");
    printf("Grammar:\n");
    printf("E -> TE'\n");
    printf("E' -> +TE' | ε\n");
    printf("T -> FT'\n");
    printf("T' -> *FT' | ε\n");
    printf("F -> (E) | id\n\n");
    
    strcpy(input, "id+id*id");
    printf("Input: %s\n\n", input);
    printf("Parse Steps:\n");
    
    pos = 0;
    E();
    
    if (pos == strlen(input)) {
        printf("\nParsing successful!\n");
    } else {
        printf("\nParsing failed at position %d\n", pos);
    }
    
    return 0;
}

/*
Sample Output:
Recursive Descent Parser
Grammar:
E -> TE'
E' -> +TE' | ε
T -> FT'
T' -> *FT' | ε
F -> (E) | id

Input: id+id*id

Parse Steps:
E -> TE'
T -> FT'
F -> id
T' -> ε
E' -> +TE'
T -> FT'
F -> id
T' -> *FT'
F -> id
T' -> ε
E' -> ε

Parsing successful!
*/
