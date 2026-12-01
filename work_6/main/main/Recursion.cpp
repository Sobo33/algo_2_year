#include "Recursion.h"
#include <iostream>

long long factorial(unsigned int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

long long fibonacci(unsigned int n) {
    if (n < 2) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

long long determinant(const int matrix[2][2], int column) {
    if (column == 2) return 0;
    long long term = 1LL * matrix[0][column] * matrix[1][1 - column];
    if (column == 1) term = -term;
    return term + determinant(matrix, column + 1);
}

int hanoi(int disks, char from, char to, char spare) {
    if (disks == 0) return 0;
    int moves = hanoi(disks - 1, from, spare, to);
    std::cout << "Disk " << disks << ": " << from << " -> " << to << '\n';
    return moves + 1 + hanoi(disks - 1, spare, to, from);
}