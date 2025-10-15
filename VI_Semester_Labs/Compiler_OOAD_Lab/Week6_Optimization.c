#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Dead code elimination
void deadCodeElimination() {
    printf("Dead Code Elimination:\n");
    printf("Before: x = 5; y = 10; z = x + y; a = 20; return z;\n");
    printf("After:  x = 5; y = 10; z = x + y; return z;\n");
    printf("(Variable 'a' is never used - eliminated)\n\n");
}

// Constant folding
void constantFolding() {
    printf("Constant Folding:\n");
    printf("Before: x = 2 + 3 * 4;\n");
    printf("After:  x = 14;\n");
    printf("(Expression evaluated at compile time)\n\n");
    
    // Demonstration
    int x_before = 2 + 3 * 4;
    int x_after = 14;
    printf("Result: %d (both produce same value)\n\n", x_before);
}

// Constant propagation
void constantPropagation() {
    printf("Constant Propagation:\n");
    printf("Before: x = 5; y = x + 10; z = y * 2;\n");
    printf("After:  x = 5; y = 15; z = 30;\n");
    printf("(Constants propagated through expressions)\n\n");
}

// Common subexpression elimination
void commonSubexpressionElimination() {
    printf("Common Subexpression Elimination:\n");
    printf("Before: a = b + c; d = b + c;\n");
    printf("After:  t = b + c; a = t; d = t;\n");
    printf("(b + c computed once and reused)\n\n");
    
    // Demonstration
    int b = 5, c = 10;
    int a_before = b + c;
    int d_before = b + c;  // Computed again
    
    int t = b + c;  // Computed once
    int a_after = t;
    int d_after = t;
    
    printf("Before: 2 additions\n");
    printf("After:  1 addition\n");
    printf("Results: a=%d, d=%d\n\n", a_after, d_after);
}

// Loop optimization - Loop unrolling
void loopUnrolling() {
    printf("Loop Unrolling:\n");
    printf("Before:\n");
    printf("for(i=0; i<4; i++) {\n");
    printf("    sum += arr[i];\n");
    printf("}\n\n");
    
    printf("After:\n");
    printf("sum += arr[0];\n");
    printf("sum += arr[1];\n");
    printf("sum += arr[2];\n");
    printf("sum += arr[3];\n\n");
    
    // Demonstration
    int arr[] = {10, 20, 30, 40};
    int sum_before = 0, sum_after = 0;
    
    // Before (with loop)
    for(int i = 0; i < 4; i++) {
        sum_before += arr[i];
    }
    
    // After (unrolled)
    sum_after += arr[0];
    sum_after += arr[1];
    sum_after += arr[2];
    sum_after += arr[3];
    
    printf("Result: sum=%d (reduces loop overhead)\n\n", sum_after);
}

// Strength reduction
void strengthReduction() {
    printf("Strength Reduction:\n");
    printf("Before: y = x * 2;\n");
    printf("After:  y = x << 1;\n");
    printf("(Multiplication replaced with bit shift)\n\n");
    
    // Demonstration
    int x = 15;
    int y_mul = x * 2;      // Multiplication
    int y_shift = x << 1;   // Bit shift (faster)
    
    printf("Result: %d (both produce same value)\n", y_shift);
    printf("Bit shift is faster than multiplication\n\n");
}

int main() {
    printf("=== Code Optimization Techniques ===\n\n");
    
    deadCodeElimination();
    constantFolding();
    constantPropagation();
    commonSubexpressionElimination();
    loopUnrolling();
    strengthReduction();
    
    printf("All optimizations demonstrated successfully!\n");
    
    return 0;
}

/*
Sample Output:
=== Code Optimization Techniques ===

Dead Code Elimination:
Before: x = 5; y = 10; z = x + y; a = 20; return z;
After:  x = 5; y = 10; z = x + y; return z;
(Variable 'a' is never used - eliminated)

Constant Folding:
Before: x = 2 + 3 * 4;
After:  x = 14;
(Expression evaluated at compile time)

Result: 14 (both produce same value)

Constant Propagation:
Before: x = 5; y = x + 10; z = y * 2;
After:  x = 5; y = 15; z = 30;
(Constants propagated through expressions)

Common Subexpression Elimination:
Before: a = b + c; d = b + c;
After:  t = b + c; a = t; d = t;
(b + c computed once and reused)

Before: 2 additions
After:  1 addition
Results: a=15, d=15

Loop Unrolling:
Before:
for(i=0; i<4; i++) {
    sum += arr[i];
}

After:
sum += arr[0];
sum += arr[1];
sum += arr[2];
sum += arr[3];

Result: sum=100 (reduces loop overhead)

Strength Reduction:
Before: y = x * 2;
After:  y = x << 1;
(Multiplication replaced with bit shift)

Result: 30 (both produce same value)
Bit shift is faster than multiplication

All optimizations demonstrated successfully!
*/
