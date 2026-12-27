#include "powmul.h"



bool mulMat(const float aRe[MAX][MAX], const float aIm[MAX][MAX], int aRows, int aCols,
    const float bRe[MAX][MAX], const float bIm[MAX][MAX], int bRows, int bCols,
    float outRe[MAX][MAX], float outIm[MAX][MAX], int& outRows, int& outCols)
{
	    if (aCols != bRows) 
				return false;

		outRows = aRows;
		outCols = bCols;

        for (int i = 0; i < aRows; ++i)
        {
            for (int j = 0; j < bCols; ++j)
            {
                float re = 0.0;
                float im = 0.0;

                for (int k = 0; k < aCols; ++k)
                {
                    re += aRe[i][k] * bRe[k][j] - aIm[i][k] * bIm[k][j];

                    im += aRe[i][k] * bIm[k][j] + aIm[i][k] * bRe[k][j];
                }

                outRe[i][j] = re;
                outIm[i][j] = im;
            }
        }
        return true;
    }