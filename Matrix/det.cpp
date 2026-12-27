#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include "powmul.h"

using namespace std;



// B = A
void copyMatrix(float a_real[MAX][MAX], float a_imag[MAX][MAX], float b_real[MAX][MAX], float b_imag[MAX][MAX],
                int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            b_real[i][j] = a_real[i][j];
            b_imag[i][j] = a_imag[i][j];
        }
    }
}

// Determinant using Gaussian Elimination
void determinantMatrix(float a_real[MAX][MAX], float a_imag[MAX][MAX], int rows, float &det_real, float &det_imag)
{
    float temp_real[MAX][MAX], temp_imag[MAX][MAX];
    copyMatrix(a_real, a_imag, temp_real, temp_imag, rows, rows);

    det_real = 1.0f;
    det_imag = 0.0f;

    for (int i = 0; i < rows; i++)
    {
        // Find pivot with largest magnitude in column i
        int pivotRow = i;
        float maxMag = temp_real[i][i] * temp_real[i][i] + temp_imag[i][i] * temp_imag[i][i];
        for (int k = i + 1; k < rows; k++)
        {
            float mag = temp_real[k][i] * temp_real[k][i] + temp_imag[k][i] * temp_imag[k][i];
            if (mag > maxMag)
            {
                maxMag = mag;
                pivotRow = k;
            }
        }

        // Singular matrix check
        if (maxMag < 3e-5f)
        {
            det_real = 0.0f;
            det_imag = 0.0f;
            return;
        }

        // Swap rows if needed (flips sign of determinant)
        if (pivotRow != i)
        {
            for (int j = 0; j < rows; j++)
            {
                swap(temp_real[i][j], temp_real[pivotRow][j]);
                swap(temp_imag[i][j], temp_imag[pivotRow][j]);
            }
            det_real = -det_real;
            det_imag = -det_imag;
        }

        // Multiply det by pivot element
        float newDetReal, newDetImag;
        newDetReal = det_real * temp_real[i][i] - det_imag * temp_imag[i][i];
        newDetImag = det_real * temp_imag[i][i] + det_imag * temp_real[i][i];
        det_real = newDetReal;
        det_imag = newDetImag;

        // Eliminate entries below pivot
        for (int k = i + 1; k < rows; k++)
        {
            float factor_real, factor_imag;
            float denom = temp_real[i][i] * temp_real[i][i] + temp_imag[i][i] * temp_imag[i][i];
            factor_real = (temp_real[k][i] * temp_real[i][i] + temp_imag[k][i] * temp_imag[i][i]) / denom;
            factor_imag = (temp_imag[k][i] * temp_real[i][i] - temp_real[k][i] * temp_imag[i][i]) / denom;

            for (int j = i; j < rows; j++)
            {
                float product_real, product_imag;
                product_real = factor_real * temp_real[i][j] - factor_imag * temp_imag[i][j];
                product_imag = factor_real * temp_imag[i][j] + factor_imag * temp_real[i][j];
                temp_real[k][j] -= product_real;
                temp_imag[k][j] -= product_imag;
            }
        }
    }
}