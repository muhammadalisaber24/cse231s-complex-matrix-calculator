#include <iostream>
#include "basic_ops.h"

using namespace std;

int main() {
     float aReal[MAX][MAX]{}, aImag[MAX][MAX]{};
     float bReal[MAX][MAX]{}, bImag[MAX][MAX]{};
     float outReal[MAX][MAX]{}, outImag[MAX][MAX]{};

    int aRows = 2, aCols = 3;
    aReal[0][0] = 1; aReal[0][1] = 2; aReal[0][2] = 3;
    aReal[1][0] = 4; aReal[1][1] = 5; aReal[1][2] = 6;
    aImag[0][0] = 7; aImag[0][1] = 8; aImag[0][2] = 9;
    aImag[1][0] = 10; aImag[1][1] = 11; aImag[1][2] = 12;

    int bRows = 2, bCols = 3;
    bReal[0][0] = 1; bReal[0][1] = 2; bReal[0][2] = 3;
    bReal[1][0] = 4; bReal[1][1] = 5; bReal[1][2] = 6;
    bImag[0][0] = 7; bImag[0][1] = 8; bImag[0][2] = 9;
    bImag[1][0] = 10; bImag[1][1] = 11; bImag[1][2] = 12;

    char op;
    cin >> op;

    int outRows = 0, outCols = 0;
    bool ok = false;

    if (op == '+') {
        ok = addMat(aReal, aImag, aRows, aCols, bReal, bImag, bRows, bCols, outReal, outImag, outRows, outCols);
    } else if (op == '-') {
        ok = subMat(aReal, aImag, aRows, aCols, bReal, bImag, bRows, bCols, outReal, outImag, outRows, outCols);
    } else if (op == 'T') {
        transMat(aReal, aImag, aRows, aCols, outReal, outImag, outRows, outCols);
        ok = true;
    }

    if (ok) {
        for (int i = 0; i < outRows; i++) {
            for (int j = 0; j < outCols; j++) {
                cout << " " << outReal[i][j] << showpos << outImag[i][j] << noshowpos <<"i\t";
            }
            cout << "\n";
        }
    } else {
        cout << "Error\n";
    }
    return 0;
}