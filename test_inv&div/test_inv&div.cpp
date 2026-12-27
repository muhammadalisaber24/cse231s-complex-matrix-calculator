#include <iostream>
#include "div.h"
void printMatrix(float real[MAX][MAX], float imag[MAX][MAX], int rows, int cols); // function to print the matrices
// testing the division and inversion matrix functions
using namespace std;

int main() {
    static float aReal[MAX][MAX]{}, aImag[MAX][MAX]{}; 
    static float bReal[MAX][MAX]{}, bImag[MAX][MAX]{};
    static float outReal[MAX][MAX]{}, outImag[MAX][MAX]{};

    int rA = 2, cA = 2; // defining size of matrix a bu example 5 in pdf
    aReal[0][0] = 1;   aReal[0][1] = -2.5;      aImag[0][0] = 0;  aImag[0][1] = 0;
                                                  
    aReal[1][0] = 4;   aReal[1][1] = 5.2;       aImag[1][0] = 0;  aImag[1][1] = 0;                       
                                                   
                        
    int rB = 2, cB = 2; // defining size of matrix b and maikng it identity matrix to make the devision equal to a
    bReal[0][0] = 1;        bReal[0][1] = 0;     bImag[0][0] = 0;  bImag[0][1] = 0;
    bReal[1][0] = 0;     bReal[1][1] = 1;      bImag[1][0] = 0;  bImag[1][1] = 0;

    char op; 
    cin >> op; // reading the operation character from user

    bool ok = false; // check if the operation was successful or not
    int outRows = 0, outCols = 0; // initialize outRows and outCols to 0, they will be set by the functions 

    if (op == 'I') {
        if (rA != cA) { // check if a is a square matrix for inversion
            ok = false;
        } else {
            for (int i = 0; i < rA; i++) {
                for (int j = 0; j < cA; j++) {
                    matReal[i][j] = aReal[i][j]; // copy matrix a into matReal and matImag for inversion
                    matImag[i][j] = aImag[i][j];
                }
            }
            ok = invertMatrix(rA); // calling matrix invertion function to invert a
            if (ok) { // if the inversion was ok, copy the result into outReal and outImag and set outRows and outCols to rA and cA
                outRows = rA;
                outCols = cA;
                for (int i = 0; i < outRows; i++) {
                    for (int j = 0; j < outCols; j++) {
                        outReal[i][j] = matReal[i][j];
                        outImag[i][j] = matImag[i][j]; 
                    }
                }
            }
        }
    } else if (op == '/') { // if the operation is division, call the divideMatrix function to divide a by b
        ok = divideMatrix(aReal, aImag, rA, cA, bReal, bImag, rB, cB, outReal, outImag);
        outRows = rA;
        outCols = cB;
    }

    if (ok) { // if the operation is ok, call the printMatrix function to print the result
    printMatrix(outReal, outImag, outRows, outCols);
    cout << "\n";
} else {
    cout << "ERROR\n";
}
    return 0;
}