#pragma once


const int MAX = 100;

bool addMat(
    float aReal[MAX][MAX], float aImag[MAX][MAX], int aRows, int aCols,
    float bReal[MAX][MAX], float bImag[MAX][MAX], int bRows, int bCols,
    float outReal[MAX][MAX], float outImag[MAX][MAX], int& outRows, int& outCols
);

bool subMat(
    float aReal[MAX][MAX], float aImag[MAX][MAX], int aRows, int aCols,
    float bReal[MAX][MAX], float bImag[MAX][MAX], int bRows, int bCols,
    float outReal[MAX][MAX], float outImag[MAX][MAX], int& outRows, int& outCols
);

void transMat(
    float aReal[MAX][MAX], float aImag[MAX][MAX], int aRows, int aCols,
    float outReal[MAX][MAX], float outImag[MAX][MAX], int& outRows, int& outCols
);