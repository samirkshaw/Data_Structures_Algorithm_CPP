// Problem: Search a 2D Matrix (LeetCode 74)
// Approach: Treat the matrix as a virtual sorted 1D array and map each index to row and column.
// Time: O(log(R * C))
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int rows = matrix.size();
    int cols = matrix[0].size();

    int low = 0;
    int high = rows * cols - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        // Convert the virtual 1D index into 2D coordinates.
        int row = mid / cols;
        int col = mid % cols;

        if (matrix[row][col] == target) {
            return true;
        } else if (matrix[row][col] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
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
