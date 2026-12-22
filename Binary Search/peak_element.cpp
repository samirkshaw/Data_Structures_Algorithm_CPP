// Problem: Find Peak Element (LeetCode 162)
// Approach: Binary search on the slope; move toward a side that is guaranteed to contain a peak.
// Time: O(log N)
// Space: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter the array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    int low = 0;
    int high = n - 1;

    while (low < high) {
        int mid = low + (high - low) / 2;

        // An upward slope guarantees a peak to the right.
        if (nums[mid] < nums[mid + 1]) {
            low = mid + 1;
        } else {
            // A peak may be mid itself, so keep mid in the search range.
            high = mid;
        }
    }

    cout << "A peak element is at index " << low
         << " with value " << nums[low] << ".\n";

    return 0;
}
