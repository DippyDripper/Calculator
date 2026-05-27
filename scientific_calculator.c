#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPR_LEN 100

typedef struct {
    double data[MAX_EXPR_LEN];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isFull(Stack *s) {
    return s->top == MAX_EXPR_LEN - 1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, double val) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->data[++(s->top)] = val;
}

double pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->data[(s->top)--];
}

double peek(Stack *s) {
    if (isEmpty(s)) {
        return 0;
    }
    return s->data[s->top];
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char op) {
    switch(op) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        case '^': return 3;
        default: return 0;
    }
}

double applyOp(double a, double b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                printf("Error: Division by zero\n");
                exit(1);
            }
            return a / b;
        case '^': return pow(a, b);
        default: return 0;
    }
}

double evaluate(char* expr) {
    Stack values, ops;
    initStack(&values);
    initStack(&ops);

    for (int i = 0; expr[i] != '\0'; i++) {
        if (expr[i] == ' ') continue;

        if (expr[i] == '(') {
            push(&ops, expr[i]);
        }
        else if (isdigit(expr[i]) || expr[i] == '.') {
            double val = 0, fraction = 1.0;
            int decimal = 0;

            while (expr[i] && (isdigit(expr[i]) || expr[i] == '.')) {
                if (expr[i] == '.') {
                    decimal = 1;
                    i++;
                    continue;
                }
                if (decimal) {
                    fraction /= 10.0;
                    val += (expr[i] - '0') * fraction;
                } else {
                    val = val * 10 + (expr[i] - '0');
                }
                i++;
            }
            i--;
            push(&values, val);
        }
        else if (expr[i] == ')') {
            while (!isEmpty(&ops) && peek(&ops) != '(') {
                double val2 = pop(&values);
                double val1 = pop(&values);
                char op = (char)pop(&ops);
                push(&values, applyOp(val1, val2, op));
            }
            if (!isEmpty(&ops)) pop(&ops); 
        }
        else if (isOperator(expr[i])) {
            while (!isEmpty(&ops) && precedence((char)peek(&ops)) >= precedence(expr[i])) {
                double val2 = pop(&values);
                double val1 = pop(&values);
                char op = (char)pop(&ops);
                push(&values, applyOp(val1, val2, op));
            }
            push(&ops, expr[i]);
        }
        else if (isalpha(expr[i])) {
            char func[10] = {0};
            int j = 0;
            while (isalpha(expr[i])) {
                func[j++] = expr[i++];
            }
            i--;

            int len = strlen(func);
            if (expr[i + 1] != '(') {
                printf("Error: Expected '(' after function\n");
                exit(1);
            }

            i += 2;
            char argExpr[MAX_EXPR_LEN] = {0};
            int parenCount = 1, k = 0;
            while (parenCount > 0 && expr[i] != '\0') {
                if (expr[i] == '(') parenCount++;
                if (expr[i] == ')') parenCount--;
                if (parenCount > 0) argExpr[k++] = expr[i];
                i++;
            }
            i--;

            double arg = evaluate(argExpr);

            if (strcmp(func, "sin") == 0) push(&values, sin(arg));
            else if (strcmp(func, "cos") == 0) push(&values, cos(arg));
            else if (strcmp(func, "tan") == 0) push(&values, tan(arg));
            else if (strcmp(func, "log") == 0) push(&values, log10(arg));
            else if (strcmp(func, "ln") == 0) push(&values, log(arg));
            else if (strcmp(func, "sqrt") == 0) push(&values, sqrt(arg));
            else {
                printf("Error: Unknown function '%s'\n", func);
                exit(1);
            }
        }
    }

    while (!isEmpty(&ops)) {
        double val2 = pop(&values);
        double val1 = pop(&values);
        char op = (char)pop(&ops);
        push(&values, applyOp(val1, val2, op));
    }

    return pop(&values);
}

double memory = 0;

void memoryAdd(double value) { memory += value; }
void memorySubtract(double value) { memory -= value; }
void memoryClear() { memory = 0; }
double memoryRecall() { return memory; }

void calculator() {
    printf("Scientific Calculator\n");
    printf("Operations: + - * / ^ ( )\n");
    printf("Functions: sin(), cos(), tan(), log(), ln(), sqrt()\n");
    printf("Memory: M+ (add to memory), M- (subtract), MR (recall), MC (clear)\n");
    printf("Enter 'exit' to quit\n\n");

    char input[MAX_EXPR_LEN * 2];
    while (1) {
        printf(">> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) break;
        else if (strcmp(input, "MC") == 0) {
            memoryClear();
            printf("Memory cleared\n");
        }
        else if (strcmp(input, "MR") == 0) {
            printf("Memory recall: %g\n", memoryRecall());
        }
        else if (strncmp(input, "M+", 2) == 0) {
            double value = evaluate(input + 2);
            memoryAdd(value);
            printf("Added %g to memory\n", value);
        }
        else if (strncmp(input, "M-", 2) == 0) {
            double value = evaluate(input + 2);
            memorySubtract(value);
            printf("Subtracted %g from memory\n", value);
        }
        else {
            double result = evaluate(input);
            printf("= %g\n", result);
        }
    }
}

int main() {
    calculator();
    return 0;
}
