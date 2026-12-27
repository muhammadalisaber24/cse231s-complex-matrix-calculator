#pragma once
const int MAX = 100;
extern float matReal[MAX][MAX];
extern float matImag[MAX][MAX];
void complexDiv(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm);
void complexMul(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm);
bool invertMatrix(int n);