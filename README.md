CSE231s Complex Matrix Calculator Submitted by Team Leader: Muhammad Ali Saber (2500565)

This repository contains the complete C++ Complex Matrix Calculator project with the individual test folders used by each team member.

Repository Structure

1. Full Project

Matrix/ — Contains the complete, integrated project source files and headers (main.cpp, basic_ops.cpp, basic_ops.h, det.cpp, div.cpp, div.h, inv.cpp, inv.h, mul.cpp, parse.cpp, pow.cpp, powmul.h).

2. Individual Member Test Folders

Each team member's standalone test files and test main() are organized in their own folder below:

Test_D/ — Determinant testing files and test main.

Test_parse&print/ — Matrix parsing and printing testing files and test main.

Test_powmul/ — Matrix multiplication and power testing files (multiply.cpp, power.cpp, powmul.h, test_mulpow.cpp).

test_basicOps/ — Matrix addition, subtraction, and transpose testing files (basic_ops.cpp, basic_ops.h, testBasicOps.cpp).

test_inv&div/ — Matrix inversion and division testing files and test main.

How to Compile & Run (PowerShell / Terminal)

Because this is a multi-file C++ project, compile all .cpp files together using g++ rather than a single-file run button.

Full Project (Matrix/)

cd Matrix
g++ -std=c++17 main.cpp basic_ops.cpp det.cpp div.cpp inv.cpp mul.cpp parse.cpp pow.cpp -I. -o app.exe
.\app.exe


Individual Test Folders

Test_powmul/:

cd Test_powmul
g++ -std=c++17 multiply.cpp power.cpp test_mulpow.cpp -I. -o test_powmul.exe
.\test_powmul.exe


test_basicOps/:

cd test_basicOps
g++ -std=c++17 basic_ops.cpp testBasicOps.cpp -I. -o testBasicOps.exe
.\testBasicOps.exe

test_inv&div/:

cd "test_inv&div"
g++ -std=c++17 *.cpp -I. -o test_inv_div.exe
.\test_inv_div.exe



Test_D/:

it is a single file run




Test_parse&print/:
  
it is a single file run
g++ -std=c++17 *.cpp -I. -o test_parse_print.exe
.\test_parse_print.exe
