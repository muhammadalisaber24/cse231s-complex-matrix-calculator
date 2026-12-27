#include <iostream>
#include <string>
#include <sstream>
#include <cmath>

using namespace std;

const int MAX = 100;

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

// Calls determinantMatrix directly and prints the result (no size checks)
void runTest(const string &title, float a_real[MAX][MAX], float a_imag[MAX][MAX], int rows)
{
    float det_real = 0.0f, det_imag = 0.0f;
    determinantMatrix(a_real, a_imag, rows, det_real, det_imag);

    // Avoid printing -0 if a sign flip lands on zero
    if (det_real == 0.0f) det_real = 0.0f;
    if (det_imag == 0.0f) det_imag = 0.0f;

    cout << title << endl;
    cout << "Determinant = " << det_real;
    if (det_imag < 0.0f)
        cout << " - " << -det_imag << "i" << endl;
    else
        cout << " + " << det_imag << "i" << endl;
    cout << endl;
}

int main()
{
    // --- Non-zero determinants ---

    // 1. 2x2 Complex (no swap)
    float n1_r[MAX][MAX] = { {2, 1}, {1, 4} };
    float n1_i[MAX][MAX] = { {2, 3}, {1, -1} };
    runTest("1. 2x2 Complex (Expected: 12 + 2i)", n1_r, n1_i, 2);

    // 2. 3x3 Real-only (-4 beats 1 by magnitude, triggers row swap)
    float n2_r[MAX][MAX] = {
        {1, 2, 3},
        {-4, 2, 0},
        {2, 1, 5}
    };
    float n2_i[MAX][MAX] = { {0} };
    runTest("2. 3x3 Real, negative pivot (Expected: 26 + 0i)", n2_r, n2_i, 3);

    // 3. 4x4 Complex (row swap with 2i + elimination)
    float n3_r[MAX][MAX] = {
        {0, 2, 1, 0},
        {0, 0, 3, 1},
        {0, 0, 2, 1},
        {0, 0, 1, 3}
    };
    float n3_i[MAX][MAX] = {
        {0, 0, 0, 1},
        {2, 0, 0, 0},
        {0, 0, 0, 1},
        {0, 0, 1, 0}
    };
    runTest("3. 4x4 Complex (Expected: -8 - 24i)", n3_r, n3_i, 4);

    // --- Zero determinants (singular matrices) ---

    // 4. 3x3 All-zero first column (caught immediately at i = 0)
    float z1_r[MAX][MAX] = {
        {0, 2, 1},
        {0, 3, 4},
        {0, 1, 2}
    };
    float z1_i[MAX][MAX] = {
        {0, 0, 1},
        {0, -1, 0},
        {0, 0, -1}
    };
    runTest("4. 3x3 Zero Column (Expected: 0 + 0i)", z1_r, z1_i, 3);

    // 5. 3x3 Proportional rows: Row 1 = 2 * Row 0 (caught at i = 2)
    float z2_r[MAX][MAX] = {
        {1, 2, 3},
        {2, 4, 6},
        {1, 5, 2}
    };
    float z2_i[MAX][MAX] = {
        {1, 0, 0},
        {2, 0, 0},
        {0, 0, -1}
    };
    runTest("5. 3x3 Row 1 = 2 * Row 0 (Expected: 0 + 0i)", z2_r, z2_i, 3);

    // 6. 2x2 Complex multiple: Row 1 = i * Row 0 (caught at i = 1)
    float z3_r[MAX][MAX] = { {1, 3}, {-2, 1} };
    float z3_i[MAX][MAX] = { {2, -1}, {1, 3} };
    runTest("6. 2x2 Row 1 = i * Row 0 (Expected: 0 + 0i)", z3_r, z3_i, 2);

    return 0;
}