#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    char data[MAX];
    int top;
} Stack;

void push(Stack *s, char c) {
    s->data[++(s->top)] = c;
}

char pop(Stack *s) {
    return s->data[(s->top)--];
}

char peek(Stack *s) {
    return s->data[s->top];
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

// Simple shift-reduce parser
// Grammar: E -> E+E | E*E | (E) | id
void shiftReduceParser(char *input) {
    Stack stack;
    stack.top = -1;
    
    int i = 0;
    int len = strlen(input);
    
    printf("\n%-15s %-15s %-15s\n", "STACK", "INPUT", "ACTION");
    printf("-----------------------------------------------\n");
    
    push(&stack, '$');
    
    while (i <= len) {
        // Print current state
        printf("%-15s", "");
        for (int j = 0; j <= stack.top; j++) {
            printf("%c", stack.data[j]);
        }
        printf("%15s", &input[i]);
        
        // Check for reduce operations
        if (stack.top >= 1 && stack.data[stack.top] == 'd' && 
            stack.data[stack.top-1] == 'i') {
            // Reduce: id -> E
            pop(&stack);
            pop(&stack);
            push(&stack, 'E');
            printf("%15s\n", "REDUCE id->E");
        }
        else if (stack.top >= 2 && stack.data[stack.top] == ')' && 
                 stack.data[stack.top-1] == 'E' && 
                 stack.data[stack.top-2] == '(') {
            // Reduce: (E) -> E
            pop(&stack);
            pop(&stack);
            pop(&stack);
            push(&stack, 'E');
            printf("%15s\n", "REDUCE (E)->E");
        }
        else if (stack.top >= 2 && stack.data[stack.top-1] == '+' && 
                 stack.data[stack.top] == 'E' && 
                 stack.data[stack.top-2] == 'E') {
            // Reduce: E+E -> E
            pop(&stack);
            pop(&stack);
            pop(&stack);
            push(&stack, 'E');
            printf("%15s\n", "REDUCE E+E->E");
        }
        else if (stack.top >= 2 && stack.data[stack.top-1] == '*' && 
                 stack.data[stack.top] == 'E' && 
                 stack.data[stack.top-2] == 'E') {
            // Reduce: E*E -> E
            pop(&stack);
            pop(&stack);
            pop(&stack);
            push(&stack, 'E');
            printf("%15s\n", "REDUCE E*E->E");
        }
        else if (input[i] != '\0') {
            // Shift
            push(&stack, input[i]);
            i++;
            printf("%15s\n", "SHIFT");
        }
        else if (stack.top == 1 && stack.data[stack.top] == 'E' && 
                 stack.data[0] == '$') {
            printf("%15s\n", "ACCEPT");
            break;
        }
        else {
            printf("%15s\n", "ERROR");
            break;
        }
    }
}

int main() {
    char input[MAX];
    
    printf("Bottom-Up Shift-Reduce Parser\n");
    printf("Grammar: E -> E+E | E*E | (E) | id\n\n");
    
    strcpy(input, "id+id*id");
    printf("Input: %s\n", input);
    
    shiftReduceParser(input);
    
    return 0;
}

/*
Sample Output:
Bottom-Up Shift-Reduce Parser
Grammar: E -> E+E | E*E | (E) | id

Input: id+id*id

STACK           INPUT           ACTION         
-----------------------------------------------
$                     id+id*id          SHIFT
$i                     d+id*id          SHIFT
$id                      +id*id   REDUCE id->E
$E                       +id*id          SHIFT
$E+                       id*id          SHIFT
$E+i                       d*id          SHIFT
$E+id                        *id   REDUCE id->E
$E+E                         *id   REDUCE E+E->E
$E                           *id          SHIFT
$E*                           id          SHIFT
$E*i                           d          SHIFT
$E*id                                REDUCE id->E
$E*E                              REDUCE E*E->E
$E                                     ACCEPT
*/
