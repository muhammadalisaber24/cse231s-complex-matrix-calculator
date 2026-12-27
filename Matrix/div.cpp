#include "div.h"
#include "powmul.h"

using namespace std;

bool divideMatrix(
    const float aReal[MAX][MAX], const float aImag[MAX][MAX], int rA, int cA,
    const float bReal[MAX][MAX], const float bImag[MAX][MAX], int rB, int cB,
    float outReal[MAX][MAX], float outImag[MAX][MAX]
) {
    if (rB <= 0 || rB != cB || rB > MAX) {
        return false;
    }
    if (rA <= 0 || cA <= 0 || rA > MAX || cA != rB) {
        return false;
    }

   
    for (int i = 0; i < rB; i++) {
        for (int j = 0; j < rB; j++) {
            matReal[i][j] = bReal[i][j];
            matImag[i][j] = bImag[i][j];
        }
    }

   
    if (!invertMatrix(rB)) {
        return false;
    }

   
    int outRows = 0;
    int outCols = 0;
    return mulMat(
        aReal, aImag, rA, cA,
        matReal, matImag, rB, rB,
        outReal, outImag, outRows, outCols
    );
}