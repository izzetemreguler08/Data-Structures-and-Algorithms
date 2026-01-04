#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// ---> YIÐIN (STACK) YAPISI <---
struct Stack {
    int top;
    char items[MAX];
};

// Yýðýn iþlemleri
void push(struct Stack* s, char val) {
    if (s->top >= MAX - 1) {
        printf("Yigin dolu!\n");
    } else {
        s->items[++(s->top)] = val;
    }
}

char pop(struct Stack* s) {
    if (s->top == -1) {
        return -1;
    } else {
        return s->items[(s->top)--];
    }
}

char peek(struct Stack* s) {
    if (s->top == -1) return -1;
    return s->items[s->top];
}

int isEmpty(struct Stack* s) {
    return s->top == -1;
}




int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^');
}


int getPrecedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*': 
        case '/': return 2;
        case '+': 
        case '-': return 1;
        default: return 0;
    }
}

// ---> ANA ALGORÝTMA: Shunting Yard <---
void infixToPostfix(char* infix, char* postfix) {
    struct Stack stack;
    stack.top = -1; 
    
    int i = 0, j = 0;
    char token;
    
    while ((token = infix[i++]) != '\0') {
        // 1. Eðer iþlenen (operand) ise (A, B, 1, 2 vb.) direk çýktýya ekle
        if (isalnum(token)) {
            postfix[j++] = token;
        }
        // 2. Açýk parantez ise yýðýna at
        else if (token == '(') {
            push(&stack, token);
        }
        // 3. Kapalý parantez ise, açýk parantezi görene kadar yýðýný boþalt
        else if (token == ')') {
            while (!isEmpty(&stack) && peek(&stack) != '(') {
                postfix[j++] = pop(&stack);
            }
            pop(&stack); 
        }
        // 4. Operatör ise
        else if (isOperator(token)) {
            
            while (!isEmpty(&stack) && getPrecedence(peek(&stack)) >= getPrecedence(token)) {
                postfix[j++] = pop(&stack);
            }
            
            push(&stack, token);
        }
    }

    // 5. Ýfade bitti, yýðýnda kalan tüm operatörleri sýrayla çýkar
    while (!isEmpty(&stack)) {
        postfix[j++] = pop(&stack);
    }

    postfix[j] = '\0';
}

int main() {
    
    char infix[] = "A*(B+C)-D/E"; 
    char postfix[MAX];

    printf("Infix Ifade:   %s\n", infix);

    infixToPostfix(infix, postfix);

    printf("Postfix Ifade: %s\n", postfix);

    return 0;
}
