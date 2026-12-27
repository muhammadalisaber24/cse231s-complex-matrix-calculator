#include "powmul.h"


bool powMat(const float aRe[MAX][MAX], const float aIm[MAX][MAX], int aRows, int aCols, int power,
    float outRe[MAX][MAX], float outIm[MAX][MAX], int& outRows, int& outCols)
{
	if (aRows != aCols || power < 0)   // Check if the matrix is square and power is non-negative
		return false;

	outRows = aRows;
	outCols = aCols;                  // Set the output dimensions to match the input matrix dimensions

	// Initialize the output matrix to the identity matrix
	float identityRe [MAX][MAX] = { 0 };
	float identityIm [MAX][MAX] = { 0 };

	for (int i = 0; i < aRows; ++i)   
	{
		for (int j = 0; j < aCols; ++j)
		{
			if (i == j)
				identityRe [i][j] = 1;
			else
				identityRe [i][j] = 0;
		}
	}
	if (power == 0)               // Any matrix raised to the power of 0 is the identity matrix
	{
		for (int i = 0; i < aRows; ++i)
		{
			for (int j = 0; j < aCols; ++j)
			{
				outRe[i][j] = identityRe[i][j];
				outIm[i][j] = identityIm[i][j];
			}
		}
		return true;
	}
	for (int p = 1; p <= power; p++)  // Multiply the matrix by itself 'power' times
	{
		mulMat(identityRe, identityIm, outRows, outCols, aRe, aIm, aRows, aCols, outRe, outIm, outRows, outCols);
        for (int i = 0; i < aRows; ++i)
		{
			for (int j = 0; j < aCols; ++j)
			{
				identityRe[i][j] = outRe[i][j];
				identityIm[i][j] = outIm[i][j];
			}
		}
	}
	return true;
}

