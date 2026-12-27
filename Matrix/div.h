#pragma once
#include "inv.h"



bool divideMatrix(
    const float aReal[MAX][MAX], const float aImag[MAX][MAX], int rA, int cA,
    const float bReal[MAX][MAX], const float bImag[MAX][MAX], int rB, int cB,
    float outReal[MAX][MAX], float outImag[MAX][MAX]
);