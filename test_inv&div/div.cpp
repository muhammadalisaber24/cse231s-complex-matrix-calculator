#include "div.h"
#include "powmul.h"
 // A / B = A * B^-1, therefore we need to invert B first then multiply it by A
bool divideMatrix(
    const float aReal[MAX][MAX], const float aImag[MAX][MAX], int rA, int cA,
    const float bReal[MAX][MAX], const float bImag[MAX][MAX], int rB, int cB,
    float outReal[MAX][MAX], float outImag[MAX][MAX]
) {
    if (rB <= 0 || rB != cB || rB > MAX) { // check if b is a square matrix for inversion
        return false;
    }
    if (rA <= 0 || cA <= 0 || rA > MAX || cA != rB) { // check if a is a valid matrix and number of columns a = rows of b for multiplication
        return false;
    }

    for (int i = 0; i < rB; i++) { // copy matrix b into matReal and matIamg for inversion 
        for (int j = 0; j < rB; j++) {
            matReal[i][j] = bReal[i][j];
            matImag[i][j] = bImag[i][j];
        }
    }

    if (!invertMatrix(rB)) { // calling the invertMatrix function to invert b 
        return false;
    }

    int outRows = 0;  // initialize outRows to 0, it will be set by mulMat function
    int outCols = 0;
    return mulMat( // calling the mulMat function to multiply a by the inverse of b
        aReal, aImag, rA, cA,
        matReal, matImag, rB, rB,
        outReal, outImag, outRows, outCols
    );
}