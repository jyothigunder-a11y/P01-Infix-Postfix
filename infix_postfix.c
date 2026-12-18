#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

char stack[50];
int top = -1;
int evalStack[50];
int evalTop = -1;

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }
void pushEval(int v) { evalStack[++evalTop] = v; }
int popEval() { return evalStack[evalTop--]; }

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int main() {
    char infix[50], postfix[50];
    int j = 0;
    printf("Enter infix expression: ");
    scanf("%s", infix);

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isalnum(c)) {
            postfix[j++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && stack[top] != '(') postfix[j++] = pop();
            pop();
        } else {
            while (top != -1 && stack[top] != '(' && precedence(stack[top]) >= precedence(c))
                postfix[j++] = pop();
            push(c);
        }
    }
    while (top != -1) postfix[j++] = pop();
    postfix[j] = '\0';

    printf("Postfix expression: %s\n", postfix);

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isdigit(c)) {
            pushEval(c - '0');
        } else {
            int b = popEval();
            int a = popEval();
            int res = 0;
            if (c == '+') res = a + b;
            else if (c == '-') res = a - b;
            else if (c == '*') res = a * b;
            else if (c == '/') res = a / b;
            else if (c == '%') res = a % b;
            else if (c == '^') res = (int)pow(a, b);
            pushEval(res);
        }
    }
    printf("Evaluated result: %d\n", popEval());
    return 0;
}