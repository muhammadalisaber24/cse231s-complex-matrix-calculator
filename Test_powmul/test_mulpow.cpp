#include <iostream>
using namespace std;
#include "powmul.h"

int main()
{
    float aRe[MAX][MAX] = { { 1, 2 },{ 3, 4 } };
    float aIm[MAX][MAX] = { { 1, 0 },{ 0, 1 } };
    float bRe[MAX][MAX] = { { 4, 0 },{ 3, 8 } };
    float bIm[MAX][MAX] = { { 3, 0 },{ 6, 1 } };
    float power_outRe[MAX][MAX], power_outIm[MAX][MAX];
    int power_outRows, power_outCols;
    float mult_outRe[MAX][MAX], mult_outIm[MAX][MAX];
    int mult_outRows, mult_outCols;
	int p = 2;

    if (!powMat(aRe, aIm, 2, 2, p, power_outRe, power_outIm, power_outRows, power_outCols))
    {
        cout << "Cannot calculate power" << endl;
        return 1;
    }
    for (int i = 0; i < power_outRows; ++i)
    {
        for (int j = 0; j < power_outCols; ++j)
            cout << power_outRe[i][j] << (power_outIm[i][j] < 0 ? "" : "+")
            << power_outIm[i][j] << "i\t";
        cout << endl;
    }
	cout << endl;

    if (!mulMat(aRe, aIm, 2, 2, bRe, bIm, 2, 2, mult_outRe, mult_outIm, mult_outRows, mult_outCols))
    {
        cout << "Cannot calculate multiplication" << endl;
        return 1;
    }

    for (int i = 0; i < mult_outRows; ++i)
    {
        for (int j = 0; j < mult_outCols; ++j)
            cout << mult_outRe[i][j] << (mult_outIm[i][j] < 0 ? "" : "+")
            << mult_outIm[i][j] << "i\t";
        cout << endl;
    }
    return 0;
}
