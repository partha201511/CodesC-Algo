#include <iostream>
#include <cmath>   // for abs()
using namespace std;

const int MAX = 20;  // maximum size of chessboard
int x[MAX];          // x[k] will store column position of queen in row k

// Function to check if queen can be placed at (row k, column i)
bool Place(int k, int i) {
    // Check previous rows (1 to k-1)
    for (int j = 1; j <= k - 1; j++) {
        // 1. Same column check -> x[j] == i
        // 2. Same diagonal check -> abs(x[j] - i) == abs(j - k)
        if (x[j] == i || abs(x[j] - i) == abs(j - k)) {
            return false; 
        }
    }
    return true;
}

// Recursive function to place queens row by row
void NQueens(int k, int n) {
    // Try placing queen in each column of row k
    for (int i = 1; i <= n; i++) {
        if (Place(k, i)) {
            x[k] = i;  // Place queen at column i in row k
            
            if (k == n) {
                // ✅ Found a solution: print arrangement
                for (int j = 1; j <= n; j++) {
                    cout << x[j] << " ";
                }
                cout << endl;
            }
            else {
                // Try placing queen in next row
                NQueens(k + 1, n);
            }
        }
    }
}

int main() {
    int n;
    cout << "Enter number of queens (n): ";
    cin >> n;

    cout << "Solutions (each number = column position of queen in that row):\n";
    NQueens(1, n);   // Start from row 1

    return 0;
}
