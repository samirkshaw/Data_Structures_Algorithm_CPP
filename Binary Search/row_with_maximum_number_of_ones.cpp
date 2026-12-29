// Problem: Find the Row with Maximum Number of 1s (GFG)
// Approach: Binary search for the first 1 in each sorted row, then count the ones.
// Time: O(R * log C)
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int rowWithMax1s(vector<vector<int>>& mat) {
    int rows = mat.size();
    int cols = mat[0].size();

    int maxOnes = 0;
    int ans = -1;

    for (int i = 0; i < rows; i++) {
        int low = 0;
        int high = cols - 1;
        int firstOne = cols; // Handles a row containing no 1s.

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (mat[i][mid] == 1) {
                firstOne = mid;
                high = mid - 1; // Continue left to find the first 1.
            } else {
                low = mid + 1;
            }
        }

        int count = cols - firstOne;

        // Strict comparison preserves the smaller row index in a tie.
        if (count > maxOnes) {
            maxOnes = count;
            ans = i;
        }
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int rows, cols;

    cout << "Enter the number of rows and columns: ";
    cin >> rows >> cols;

    vector<vector<int>> mat(rows, vector<int>(cols));

    cout << "Enter the matrix row by row (each row sorted):\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
        }
    }

    int result = rowWithMax1s(mat);

    if (result == -1) {
        cout << "No 1 is present in the matrix.\n";
    } else {
        cout << "The row with the maximum number of 1s is: " << result << ".\n";
    }

    return 0;
}
