#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <cmath>

using namespace std;

const int MAX = 100;

bool parseComplexNumber(string number, float &re, float &im)
{
    if (number.empty())
        return false;

    // Check if the number contains 'i'
    int iPos = -1;
    for (int k = 0; k < (int)number.size(); k++)
    {
        if (number[k] == 'i')
        {
            if (iPos != -1)
                return false; // two 'i's is invalid
            iPos = k;
        }
    }

    // Pure real number (no 'i')
    if (iPos == -1)
    {
        re = atof(number.c_str());
        return true;
    }

    // 'i' must be at the end of the number
    if (iPos != (int)number.size() - 1)
        return false;

    string beforeI = number.substr(0, iPos);

    // Find a '+' or '-' that splits real and imaginary parts
    int splitPos = -1;
    for (int k = 1; k < (int)beforeI.size(); k++)
    {
        if (beforeI[k] == '+' || beforeI[k] == '-')
            splitPos = k;
    }

    // Pure imaginary: "i", "3.5i", "-2i"
    if (splitPos == -1)
    {
        if (beforeI == "")
            im = 1.0f;
        else if (beforeI == "-")
            im = -1.0f;
        else
            im = atof(beforeI.c_str());
        return true;
    }
    // Both real and imaginary parts: "2+3i", "-1.5-2.5i"
    else
    {
        string realStr = beforeI.substr(0, splitPos);
        string imagStr = beforeI.substr(splitPos);

        re = atof(realStr.c_str());

        if (imagStr == "+")
            im = 1.0f;
        else if (imagStr == "-")
            im = -1.0f;
        else
            im = atof(imagStr.c_str());
        return true;
    }
}

bool parseMatrix(string line, float real[MAX][MAX], float imag[MAX][MAX], int &rows, int &cols)
{
    // Check if the string starts with '[' and ends with ']'
    if (line.size() < 3 || line[0] != '[' || line[line.size() - 1] != ']')
        return false;

    // Extract the inner content without the brackets
    string inner = line.substr(1, line.size() - 2);

    rows = 0;
    cols = -1;

    stringstream rowStream(inner);
    string rowStr;

    // Split by ';'
    while (getline(rowStream, rowStr, ';'))
    {
        if (rowStr.empty())
            return false;

        if (rows >= MAX)
            return false;

        stringstream colStream(rowStr);
        string number;
        int currentCols = 0;

        while (colStream >> number)
        {
            if (currentCols >= MAX)
                return false;
            float re = 0.0f, im = 0.0f;
            if (!parseComplexNumber(number, re, im))
                return false;
            real[rows][currentCols] = re;
            imag[rows][currentCols] = im;
            currentCols++;
        }

        if (currentCols == 0)
            return false;
        if (cols == -1) // to initialize cols with the first row's column count
            cols = currentCols;
        else if (currentCols != cols)
            return false; // inconsistent column count

        rows++;
    }

    // Check for trailing semicolon like "[1 2;]" as it must be in the middle of the string not at the end
    if (inner[inner.size() - 1] == ';')
        return false;

    return (rows > 0 && cols > 0);
}

string floatToString(float re, float im)
{
    // Handle small values close to zero
    if (fabs(re) < 1e-5f)
        re = 0.0f;
    if (fabs(im) < 1e-5f)
        im = 0.0f;

    // Pure real
    if (im == 0.0f)
    {
        string str; // to convert float to string
        ostringstream ss;
        ss << re;
        str = ss.str();
        return str;
    }
    // Pure imaginary
    if (re == 0.0f)
    {
        string str;
        ostringstream ss;
        ss << im;
        str = ss.str();
        return str + "i";
    }
    // Complex number
    string res;
    ostringstream ss;
    ss << re;
    res = ss.str();
    // Handle the positive imaginary part
    if (im > 0.0f)
    {
        res += "+"; // add positive to imaginary number
        ss.str("");
        ss.clear(); // to remove the real part
        ss << im;
        res += ss.str() + "i";
    }
    // Handle the negative imaginary part
    else
    {
        ss.str("");
        ss.clear();
        ss << im;
        res += ss.str() + "i";
    }
    return res;
}

void printMatrix(float real[MAX][MAX], float imag[MAX][MAX], int rows, int cols)
{
    cout << "[";
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << floatToString(real[i][j], imag[i][j]); // to put corresponding real and imaginary parts together to make 3+4i
            if (j < cols - 1)                              // we reached the last column so we don't want to print a space after it
                cout << " ";
        }
        if (i < rows - 1)
            cout << ";";
    }
    cout << "]";
}

void readMatrix(float real[MAX][MAX], float imag[MAX][MAX], int &rows, int &cols)
{
    string line;
    if (!getline(cin, line))
    {
        cout << "ERROR";
        exit(0);
    }
    if (!parseMatrix(line, real, imag, rows, cols))
    {
        cout << "ERROR";
        exit(0);
    }
}

int main()
{
    static float A_real[MAX][MAX], A_imag[MAX][MAX];
    static float B_real[MAX][MAX], B_imag[MAX][MAX];
    static float C_real[MAX][MAX], C_imag[MAX][MAX];

    string op;
    int rows1 = 0, cols1 = 0, row2 = 0, cols2 = 0;

    readMatrix(A_real, A_imag, rows1, cols1);
    getline(cin, op);

   }