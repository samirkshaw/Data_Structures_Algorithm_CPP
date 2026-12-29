// Problem: Search a 2D Matrix II (LeetCode 240)
// Approach: Start at the top-right corner; eliminate one row or column per comparison.
// Time: O(R + C)
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int rows = matrix.size();
    int cols = matrix[0].size();

    int row = 0;
    int col = cols - 1;

    while (row < rows && col >= 0) {
        int current = matrix[row][col];

        if (current == target) {
            return true;
        } else if (current > target) {
            // Everything below current in this column is even larger.
            col--;
        } else {
            // Everything to the left of current in this row is even smaller.
            row++;
        }
    }

    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int rows, cols, target;

    cout << "Enter the number of rows and columns: ";
    cin >> rows >> cols;

    vector<vector<int>> matrix(rows, vector<int>(cols));

    cout << "Enter the matrix elements row by row: \n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    cout << "Enter the target: ";
    cin >> target;

    if (searchMatrix(matrix, target)) {
        cout << target << " is present in the matrix.\n";
    } else {
        cout << target << " is not present in the matrix.\n";
    }

    return 0;
}
