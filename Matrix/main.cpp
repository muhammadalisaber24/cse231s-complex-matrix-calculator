#include <iostream>
#include <string>
#include "powmul.h"
#include "inv.h"
#include "div.h"
#include "basic_ops.h"

using namespace std;

// Declarations
void readMatrix(float real[MAX][MAX], float imag[MAX][MAX], int &rows, int &cols);
void printMatrix(float real[MAX][MAX], float imag[MAX][MAX], int rows, int cols);
void determinantMatrix(float a_real[MAX][MAX], float a_imag[MAX][MAX], int rows, float &det_real, float &det_imag);
string floatToString(float re, float im);

int main() {
    static float A_re[MAX][MAX], A_im[MAX][MAX];
    static float B_re[MAX][MAX], B_im[MAX][MAX];
    static float C_re[MAX][MAX], C_im[MAX][MAX];

    int rA = 0, cA = 0; // initializations of matrices
    int rB = 0, cB = 0;
    int rC = 0, cC = 0;
    string op;

    // first matrix A
    readMatrix(A_re, A_im, rA, cA);

    // operator
    if (!getline(cin, op)) {
        cout << "ERROR";
        return 0;
    }

    
    if (op == "*") {
        readMatrix(B_re, B_im, rB, cB);
        if (!mulMat(A_re, A_im, rA, cA, B_re, B_im, rB, cB, C_re, C_im, rC, cC)) {
            cout << "ERROR";
            return 0;
        }
        printMatrix(C_re, C_im, rC, cC);
    } 
    else if (op == "^") {
        int power = 0;
        if (!(cin >> power) || power <= 0 || rA != cA ||
            !powMat(A_re, A_im, rA, cA, power, C_re, C_im, rC, cC)) {
            cout << "ERROR";
            return 0;
        }
        printMatrix(C_re, C_im, rC, cC);
    } 
    else if (op == "I") {
        if (rA != cA) {
            cout << "ERROR";
            return 0;
        }
        for (int i = 0; i < rA; i++) {
            for (int j = 0; j < cA; j++) {
                matReal[i][j] = A_re[i][j];
                matImag[i][j] = A_im[i][j];
            }
        }
        if (!invertMatrix(rA)) {
            cout << "ERROR";
            return 0;
        }
        printMatrix(matReal, matImag, rA, cA);
    } 
    else if (op == "/") {
        readMatrix(B_re, B_im, rB, cB);
        if (!divideMatrix(A_re, A_im, rA, cA, B_re, B_im, rB, cB, C_re, C_im)) {
            cout << "ERROR";
            return 0;
        }
        printMatrix(C_re, C_im, rA, rB);
    } 
    else if (op == "D") {
    if (rA != cA) {
        cout << "ERROR";
        return 0;
    }
    float detRe = 0.0f, detIm = 0.0f;
    determinantMatrix(A_re, A_im, rA, detRe, detIm);
    cout << floatToString(detRe, detIm); 
   }  
   else if (op == "+") {
        readMatrix(B_re, B_im, rB, cB);
        if (!addMat(A_re, A_im, rA, cA, B_re, B_im, rB, cB, C_re, C_im, rC, cC)) {
            cout << "ERROR";
            return 0;
        }
        printMatrix(C_re, C_im, rC, cC);
    } 
    else if (op == "-") {
        readMatrix(B_re, B_im, rB, cB);
        if (!subMat(A_re, A_im, rA, cA, B_re, B_im, rB, cB, C_re, C_im, rC, cC)) {
            cout << "ERROR";
            return 0;
        }
        printMatrix(C_re, C_im, rC, cC);
    } 
    else if (op == "T") {
        transMat(A_re, A_im, rA, cA, C_re, C_im, rC, cC);
        printMatrix(C_re, C_im, rC, cC);
    }
    else {
        cout <<"ERROR"; 
    }    

    return 0;
}