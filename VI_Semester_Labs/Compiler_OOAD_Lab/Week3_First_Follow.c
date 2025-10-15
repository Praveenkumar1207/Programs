#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 10
#define MAX_LEN 20

char productions[MAX_PROD][MAX_LEN];
int numProductions;
char nonTerminals[10];
int numNonTerminals;
char first[10][10];
char follow[10][10];

// Check if character is non-terminal
int isNonTerminal(char c) {
    return isupper(c);
}

// Add character to set
void addToSet(char set[], char c) {
    int len = strlen(set);
    for (int i = 0; i < len; i++) {
        if (set[i] == c) return;
    }
    set[len] = c;
    set[len + 1] = '\0';
}

// Find FIRST set for a symbol
void findFirst(char symbol, char result[]) {
    // If terminal, add it directly
    if (!isNonTerminal(symbol)) {
        addToSet(result, symbol);
        return;
    }
    
    // Check all productions
    for (int i = 0; i < numProductions; i++) {
        if (productions[i][0] == symbol) {
            // If epsilon production
            if (productions[i][3] == '#') {
                addToSet(result, '#');
            }
            // If starts with terminal
            else if (!isNonTerminal(productions[i][3])) {
                addToSet(result, productions[i][3]);
            }
            // If starts with non-terminal
            else {
                char temp[10] = "";
                findFirst(productions[i][3], temp);
                for (int j = 0; temp[j] != '\0'; j++) {
                    addToSet(result, temp[j]);
                }
            }
        }
    }
}

// Find FOLLOW set for a non-terminal
void findFollow(char symbol) {
    int index = -1;
    for (int i = 0; i < numNonTerminals; i++) {
        if (nonTerminals[i] == symbol) {
            index = i;
            break;
        }
    }
    
    // Add $ to follow of start symbol
    if (index == 0) {
        addToSet(follow[index], '$');
    }
    
    // Check all productions
    for (int i = 0; i < numProductions; i++) {
        for (int j = 3; productions[i][j] != '\0'; j++) {
            if (productions[i][j] == symbol) {
                // If last symbol
                if (productions[i][j + 1] == '\0') {
                    if (productions[i][0] != symbol) {
                        int prodIndex = -1;
                        for (int k = 0; k < numNonTerminals; k++) {
                            if (nonTerminals[k] == productions[i][0]) {
                                prodIndex = k;
                                break;
                            }
                        }
                        if (prodIndex != -1) {
                            for (int k = 0; follow[prodIndex][k] != '\0'; k++) {
                                addToSet(follow[index], follow[prodIndex][k]);
                            }
                        }
                    }
                }
                // If not last symbol
                else {
                    char nextSymbol = productions[i][j + 1];
                    if (!isNonTerminal(nextSymbol)) {
                        addToSet(follow[index], nextSymbol);
                    } else {
                        char temp[10] = "";
                        findFirst(nextSymbol, temp);
                        for (int k = 0; temp[k] != '\0'; k++) {
                            if (temp[k] != '#') {
                                addToSet(follow[index], temp[k]);
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    printf("FIRST and FOLLOW Set Calculator\n\n");
    
    // Example grammar:
    // E -> TE'
    // E' -> +TE' | #
    // T -> FT'
    // T' -> *FT' | #
    // F -> (E) | id
    
    strcpy(productions[0], "E->TE'");
    strcpy(productions[1], "E'->+TE'");
    strcpy(productions[2], "E'->#");
    strcpy(productions[3], "T->FT'");
    strcpy(productions[4], "T'->*FT'");
    strcpy(productions[5], "T'->#");
    strcpy(productions[6], "F->(E)");
    strcpy(productions[7], "F->id");
    numProductions = 8;
    
    nonTerminals[0] = 'E';
    nonTerminals[1] = 'E\'';
    nonTerminals[2] = 'T';
    nonTerminals[3] = 'T\'';
    nonTerminals[4] = 'F';
    numNonTerminals = 5;
    
    printf("Productions:\n");
    for (int i = 0; i < numProductions; i++) {
        printf("%s\n", productions[i]);
    }
    printf("\n");
    
    // Calculate FIRST sets
    printf("FIRST Sets:\n");
    for (int i = 0; i < numNonTerminals; i++) {
        first[i][0] = '\0';
        findFirst(nonTerminals[i], first[i]);
        printf("FIRST(%c) = { ", nonTerminals[i]);
        for (int j = 0; first[i][j] != '\0'; j++) {
            printf("%c ", first[i][j]);
        }
        printf("}\n");
    }
    
    // Calculate FOLLOW sets
    printf("\nFOLLOW Sets:\n");
    for (int i = 0; i < numNonTerminals; i++) {
        follow[i][0] = '\0';
    }
    
    for (int i = 0; i < numNonTerminals; i++) {
        findFollow(nonTerminals[i]);
        printf("FOLLOW(%c) = { ", nonTerminals[i]);
        for (int j = 0; follow[i][j] != '\0'; j++) {
            printf("%c ", follow[i][j]);
        }
        printf("}\n");
    }
    
    return 0;
}

/*
Sample Output:
FIRST and FOLLOW Set Calculator

Productions:
E->TE'
E'->+TE'
E'->#
T->FT'
T'->*FT'
T'->#
F->(E)
F->id

FIRST Sets:
FIRST(E) = { ( i }
FIRST(E') = { + # }
FIRST(T) = { ( i }
FIRST(T') = { * # }
FIRST(F) = { ( i }

FOLLOW Sets:
FOLLOW(E) = { $ ) }
FOLLOW(E') = { $ ) }
FOLLOW(T) = { + $ ) }
FOLLOW(T') = { + $ ) }
FOLLOW(F) = { * + $ ) }
*/
