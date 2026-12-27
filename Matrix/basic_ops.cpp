#include <iostream>
#include "basic_ops.h"
using namespace std;

bool addMat(
    float aReal[MAX][MAX], float aImag[MAX][MAX], int aRows, int aCols,
    float bReal[MAX][MAX], float bImag[MAX][MAX], int bRows, int bCols,
    float outReal[MAX][MAX], float outImag[MAX][MAX], int &outRows, int &outCols
)
{
    if (aRows == bRows && aCols == bCols) {
        for (int i = 0; i < aRows; i++) {
            outRows = aRows;
            outCols = bCols;

            for (int j = 0; j < aCols; j++) {
                outReal[i][j] = aReal[i][j] + bReal[i][j];
                outImag[i][j] = aImag[i][j] + bImag[i][j];
            }
        }
        return true;
    }
    else {
        return false;
    }
}

bool subMat(
    float aReal[MAX][MAX], float aImag[MAX][MAX], int aRows, int aCols,
    float bReal[MAX][MAX], float bImag[MAX][MAX], int bRows, int bCols,
    float outReal[MAX][MAX], float outImag[MAX][MAX], int &outRows, int &outCols
)
{
    if (aRows == bRows && aCols == bCols) {
        for (int i = 0; i < aRows; i++) {
            outRows = aRows;
            outCols = bCols;

            for (int j = 0; j < aCols; j++) {
                outReal[i][j] = aReal[i][j] - bReal[i][j];
                outImag[i][j] = aImag[i][j] - bImag[i][j];
            }
        }
        return true;
    }
    else {
        return false;
    }
}

void transMat(
    float aReal[MAX][MAX], float aImag[MAX][MAX], int aRows, int aCols,
    float outReal[MAX][MAX], float outImag[MAX][MAX], int &outRows, int &outCols
)
{
    outRows = aCols;
    outCols = aRows;
    for (int i = 0; i < aRows; i++) {
        for (int j = 0; j < aCols; j++) {
            outReal[j][i] = aReal[i][j];
            outImag[j][i] = aImag[i][j];
        }
    }
}