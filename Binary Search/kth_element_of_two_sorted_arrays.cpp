// Problem: Kth Element of Two Sorted Arrays (GFG)
// Approach: Binary search on the partition of the smaller array; the total number
// of elements in the left partition is exactly k.
// Time: O(log(min(M, N)))
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int kthElement(vector<int>& a, vector<int>& b, int k) {
    // Always binary search on the smaller array.
    if (a.size() > b.size()) {
        return kthElement(b, a, k);
    }

    int m = a.size();
    int n = b.size();

    // cut1 + cut2 = k, and both cuts must stay within their arrays.
    int low = max(0, k - n);
    int high = min(k, m);

    while (low <= high) {
        int cut1 = low + (high - low) / 2;
        int cut2 = k - cut1;

        int left1 = (cut1 == 0) ? INT_MIN : a[cut1 - 1];
        int right1 = (cut1 == m) ? INT_MAX : a[cut1];

        int left2 = (cut2 == 0) ? INT_MIN : b[cut2 - 1];
        int right2 = (cut2 == n) ? INT_MAX : b[cut2];

        // A valid partition has every left element <= every right element.
        if (left1 <= right2 && left2 <= right1) {
            // The kth element is the largest element on the left.
            return max(left1, left2);
        }

        if (left1 > right2) {
            // Too many elements were taken from a.
            high = cut1 - 1;
        } else {
            // Too few elements were taken from a.
            low = cut1 + 1;
        }
    }

    return -1; // Unreachable when k is valid and both arrays are sorted.
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m, n, k;

    cout << "Enter the number of elements in the first array: ";
    cin >> m;

    vector<int> a(m);
    cout << "Enter the first sorted array: ";
    for (int i = 0; i < m; i++) {
        cin >> a[i];
    }

    cout << "Enter the number of elements in the second array: ";
    cin >> n;

    vector<int> b(n);
    cout << "Enter the second sorted array: ";
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    cout << "Enter k (1-indexed): ";
    cin >> k;

    cout << "The " << k << "th element is " << kthElement(a, b, k) << ".\n";

    return 0;
}
