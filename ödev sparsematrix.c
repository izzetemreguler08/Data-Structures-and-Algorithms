#include <stdio.h>

#define MAX_TERMS 100 


typedef struct {
    int row;    
    int col;    
    int value; 
} SparseElement;

int main() {
    
    int denseMatrix[5][6] = {
        {0, 0, 0, 0, 9, 0},
        {0, 8, 0, 0, 0, 0},
        {4, 0, 0, 2, 0, 0},
        {0, 0, 0, 0, 0, 5},
        {0, 0, 2, 0, 0, 0}
    };

    int rows = 5;
    int cols = 6;
    
    
    SparseElement sparseMatrix[MAX_TERMS];
    
    
    int count = 0; 

    // ---> DÖNÜÞÜM ÝÞLEMÝ BAÞLANGICI <---
    
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (denseMatrix[i][j] != 0) {
                
                sparseMatrix[count].row = i;
                sparseMatrix[count].col = j;
                sparseMatrix[count].value = denseMatrix[i][j];
                count++;
            }
        }
    }
    // ---> DÖNÜÞÜM ÝÞLEMÝ BÝTÝÞÝ <---

    
    printf("Toplam 0 Olmayan Eleman Sayisi: %d\n\n", count);
    printf("Seyrek Matris Gosterimi (Satir, Sutun, Deger):\n");
    printf("---------------------------------------------\n");
    printf("| Satir | Sutun | Deger |\n");
    printf("---------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("|   %d   |   %d   |   %d   |\n", 
               sparseMatrix[i].row, 
               sparseMatrix[i].col, 
               sparseMatrix[i].value);
    }
    printf("---------------------------------------------\n");

    return 0;
}
