#include <iostream>
#include <algorithm>
#include "inv.h"
using namespace std;

float matReal[MAX][MAX];
float matImag[MAX][MAX];

void complexDiv(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm)
{//(a1+a2i / b1+b2i) = (a1*b1+a2*b2) / (b1*b1+b2*b2)  +  i * (a2*b1-a1*b2) / (b1*b1+b2*b2) for easy math
    float denom = bRe * bRe + bIm * bIm;
    outRe = (aRe * bRe + aIm * bIm) / denom;
    outIm = (aIm * bRe - aRe * bIm) / denom;
}

void complexMul(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm)
{//(a1+a2i)*(b1+b2i)  =(a1*b1 - a2*b2) +i(a1*b2 + a2*b1) for easy math
    outRe = aRe * bRe - aIm * bIm;
    outIm = aRe * bIm + aIm * bRe;
}

bool invertMatrix(int n)
{
    float invImag[MAX][MAX] = {0}; // initialization of imag matrix to be zero
    float invReal[MAX][MAX]; // the real part of inverse matrix
    if (n <= 0 || n > MAX) return false; // check valid size of matrix

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j) invReal[i][j] = 1;
            else invReal[i][j] = 0; // making the inverse matrix first as identity matrix for gauss elimination
        }
    }

    for (int col = 0; col < n; col++)
    {
        int pivotRow = col; //to determine the greatesr row in magnitude, first assume the 1st is the greatest
        float bestMag2 = matReal[col][col] * matReal[col][col] + matImag[col][col] * matImag[col][col]; // squared form 
        for (int r = col + 1; r < n; r++)
        {
            float mag2 = matReal[r][col] * matReal[r][col] + matImag[r][col] * matImag[r][col]; // squared form of the next row
            if (mag2 > bestMag2)
            {
                bestMag2 = mag2;
                pivotRow = r; // if the row after it is greater make it the pivot row
            }
        }
        if (bestMag2 <= 1e-7f) return false; // if the magnitude nearly=0, it is singular matrix >> no inverse
        if (pivotRow != col) // if the pivot row not the row of the current column, swap it with the current row 
        {
            for (int j = 0; j < n; j++)
            {
                swap(matReal[col][j], matReal[pivotRow][j]);
                swap(matImag[col][j], matImag[pivotRow][j]);
                swap(invReal[col][j], invReal[pivotRow][j]);
                swap(invImag[col][j], invImag[pivotRow][j]);  
            }
        }

        float pivRe = matReal[col][col]; // pivot element 
        float pivIm = matImag[col][col]; 
        for (int j = 0; j < n; j++) // divide all elements of all rows by the pivot row to make the pivot element =1
        {
            float outRe, outIm;
            complexDiv(matReal[col][j], matImag[col][j], pivRe, pivIm, outRe, outIm);
            matReal[col][j] = outRe;
            matImag[col][j] = outIm;
            complexDiv(invReal[col][j], invImag[col][j], pivRe, pivIm, outRe, outIm);
            invReal[col][j] = outRe;
            invImag[col][j] = outIm;
        }

        for (int row = 0; row < n; row++) // eliminate all other rows to makethe pivot column=0 except the pivot row
        {
            if (row == col) continue; // skip the pivot row
            float facRe = matReal[row][col]; // factor to eliminate the pivot column of the current row
            float facIm = matImag[row][col];
            for (int j = 0; j < n; j++) // eliminate the current row by subtracting from it the pivot row(1) multiplied by the factor(current row)
            {
                float prodRe, prodIm;
                complexMul(facRe, facIm, matReal[col][j], matImag[col][j], prodRe, prodIm);
                matReal[row][j] -= prodRe; // example: 2 - 1*2 = 0, the pivot column now =0 except the pivot row =1
                matImag[row][j] -= prodIm;
                complexMul(facRe, facIm, invReal[col][j], invImag[col][j], prodRe, prodIm);
                invReal[row][j] -= prodRe;
                invImag[row][j] -= prodIm; // it loops through all rows and columns therefore the right side of the matrix become the inverse
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            matReal[i][j] = invReal[i][j];
            matImag[i][j] = invImag[i][j];// copy the inverse matrix to the original matrix
        }
    }

    return true;
}