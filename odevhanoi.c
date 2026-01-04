#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <limits.h>


struct Stack {
    int capacity;
    int top;
    int *array;
};

// Yýðýn oluþturma
struct Stack* createStack(int capacity) {
    struct Stack* stack = (struct Stack*)malloc(sizeof(struct Stack));
    stack->capacity = capacity;
    stack->top = -1;
    stack->array = (int*)malloc(stack->capacity * sizeof(int));
    return stack;
}

// Yýðýn dolu mu?
int isFull(struct Stack* stack) {
    return (stack->top == stack->capacity - 1);
}

// Yýðýn boþ mu?
int isEmpty(struct Stack* stack) {
    return (stack->top == -1);
}

// Eleman ekle
void push(struct Stack* stack, int item) {
    if (isFull(stack)) return;
    stack->array[++stack->top] = item;
}

// Eleman çýkar
int pop(struct Stack* stack) {
    if (isEmpty(stack)) return INT_MIN;
    return stack->array[stack->top--];
}


void moveDisksBetweenTwoPoles(struct Stack *src, struct Stack *dest, char s, char d) {
    int pole1TopDisk = pop(src);
    int pole2TopDisk = pop(dest);

    // Durum 1: Kaynak çubuk boþ
    if (pole1TopDisk == INT_MIN) {
        push(src, pole2TopDisk);
        printf("Disk %d tasindi: %c -> %c\n", pole2TopDisk, d, s);
    }
    // Durum 2: Hedef çubuk boþ
    else if (pole2TopDisk == INT_MIN) {
        push(dest, pole1TopDisk);
        printf("Disk %d tasindi: %c -> %c\n", pole1TopDisk, s, d);
    }
    // Durum 3: Kaynak diski daha büyük (Büyük küçüðün üstüne konamaz)
    else if (pole1TopDisk > pole2TopDisk) {
        push(src, pole1TopDisk);
        push(src, pole2TopDisk);
        printf("Disk %d tasindi: %c -> %c\n", pole2TopDisk, d, s);
    }
    // Durum 4: Hedef diski daha büyük (Normal hamle)
    else {
        push(dest, pole2TopDisk);
        push(dest, pole1TopDisk);
        printf("Disk %d tasindi: %c -> %c\n", pole1TopDisk, s, d);
    }
}

int main() {
    int num_of_disks = 3; // Disk sayýsý
    
    
    int total_moves = pow(2, num_of_disks) - 1;
    
    struct Stack *src, *dest, *aux;
    
    
    src = createStack(num_of_disks);
    aux = createStack(num_of_disks);
    dest = createStack(num_of_disks);

    char s = 'A', d = 'C', a = 'B';

    
    if (num_of_disks % 2 == 0) {
        char temp = d;
        d = a;
        a = temp;
    }

    
    for (int i = num_of_disks; i >= 1; i--)
        push(src, i);

    printf("Iteratif Hanoi Cozumu (Disk Sayisi: %d)\n", num_of_disks);
    printf("---------------------------------------\n");

    // DÖNGÜ BAÞLIYOR (Recursion yok)
    for (int i = 1; i <= total_moves; i++) {
        
        if (i % 3 == 1)
            moveDisksBetweenTwoPoles(src, dest, s, d);
        
        else if (i % 3 == 2)
            moveDisksBetweenTwoPoles(src, aux, s, a);
        
        else if (i % 3 == 0)
            moveDisksBetweenTwoPoles(aux, dest, a, d);
    }
    

    free(src->array); free(src);
    free(aux->array); free(aux);
    free(dest->array); free(dest);

    return 0;
}
