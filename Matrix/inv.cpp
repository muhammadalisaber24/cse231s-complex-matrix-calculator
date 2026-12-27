#include<iostream>
#include<algorithm>
#include "inv.h"
using namespace std;
float matReal[MAX][MAX];
float matImag[MAX][MAX];
void complexDiv(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm)
{ //(a1+a2i / b1+b2i) = (a1*b1+a2*b2) / (b1*b1+b2*b2)  +  i * (a2*b1-a1*b2) / (b1*b1+b2*b2) for easy math 
    float denom = bRe * bRe + bIm * bIm;
    outRe = (aRe * bRe + aIm * bIm) / denom;
    outIm = (aIm * bRe - aRe * bIm) / denom;
}
void complexMul(float aRe, float aIm, float bRe, float bIm, float& outRe, float& outIm)
{ //(a1+a2i)*(b1+b2i)  =(a1*b1 - a2*b2) +i(a1*b2 + a2*b1) for easy math
    outRe = aRe * bRe - aIm * bIm;
    outIm = aRe * bIm + aIm * bRe;
}

bool invertMatrix(int n) // n>>dimensions
{
    float invImag[MAX][MAX]={0}; // initialization of imag matrix of all 0
    float invReal[MAX][MAX];
    if(n<=0 || n>MAX) return false;   
    
    for(int i=0;i<n; i++) // making the inverse matrix first an identity matrix
    {
        for(int j=0; j<n;j++)
        {
            if(i==j) invReal[i][j]=1;
            else invReal[i][j]=0;
        }
    }
    for(int col=0; col<n; col++)
    {
        int pivotRow = col; // determining the greatest row in magnitude, first assume the 1st is the greatest 
        float bestMag2 = matReal[col][col] * matReal[col][col] + matImag[col][col] * matImag[col][col]; // squared form
        for(int r=col+1;r<n;r++) // the rows after the first row
        {
        float mag2 = matReal[r][col]*matReal[r][col] + matImag[r][col]*matImag[r][col]; // squared form
        if(mag2>bestMag2) // if the row after it is greater make it the pivot row
        {
            bestMag2 = mag2;
            pivotRow=r;
        }
        }
        if (bestMag2<=1e-7f) return false; // if the magnitude nearly=0 it is singular matirx >> no inverse
        if(pivotRow!=col) // swapping       
         {
            for (int j = 0; j < n; j++) 
        {
        swap(matReal[col][j], matReal[pivotRow][j]);
        swap(matImag[col][j], matImag[pivotRow][j]);
        swap(invReal[col][j], invReal[pivotRow][j]);
        swap(invImag[col][j], invImag[pivotRow][j]);
        }
        }

        float pivRe = matReal[col][col];
        float pivIm = matImag[col][col];
        for(int j=0;j<n;j++)
        {
            float outRe, outIm;
            complexDiv(matReal[col][j], matImag[col][j], pivRe, pivIm, outRe, outIm);
            matReal[col][j]=outRe;
            matImag[col][j]=outIm;
            complexDiv(invReal[col][j], invImag[col][j], pivRe, pivIm, outRe, outIm);
            invReal[col][j]=outRe;
            invImag[col][j]=outIm;
        }

        for(int row=0; row<n; row++)
        {
            if(row==col) continue;
            float facRe = matReal[row][col];
            float facIm = matImag[row][col];
            for(int j=0; j<n;j++)
            {
            float prodRe, prodIm;
            complexMul(facRe, facIm, matReal[col][j], matImag[col][j], prodRe, prodIm);
            matReal[row][j]-=prodRe;
            matImag[row][j]-=prodIm;
            complexMul(facRe, facIm, invReal[col][j], invImag[col][j], prodRe, prodIm);
            invReal[row][j]-=prodRe;
            invImag[row][j]-=prodIm;
            }

        }


    }

     for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        matReal[i][j] = invReal[i][j];
        matImag[i][j] = invImag[i][j];
      }
    }
             
      return true;



   
}

