#pragma once
#include <string>

const int MAX = 100;





// Member 4: Multiply & Power
bool mulMat(const float aRe[MAX][MAX], const float aIm[MAX][MAX], int aRows, int aCols,
    const float bRe[MAX][MAX], const float bIm[MAX][MAX], int bRows, int bCols,
    float outRe[MAX][MAX], float outIm[MAX][MAX], int& outRows, int& outCols);
bool powMat(const float aRe[MAX][MAX], const float aIm[MAX][MAX], int aRows, int aCols, int power,
    float outRe[MAX][MAX], float outIm[MAX][MAX], int& outRows, int& outCols);

