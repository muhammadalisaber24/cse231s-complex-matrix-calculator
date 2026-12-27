#pragma once
#include "powmul.h"
extern float matReal[MAX][MAX];
extern float matImag[MAX][MAX];
void complexDiv(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm);
void complexMul(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm);
bool invertMatrix(int n);