// Problem: Median of Two Sorted Arrays (LeetCode 4)
// Approach: Binary search on the partition of the smaller array; derive the other partition from the required left-half size.
// Time: O(log(min(M, N)))
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    // Binary search must run on the smaller array.
    if (nums1.size() > nums2.size()) {
        return findMedianSortedArrays(nums2, nums1);
    }

    int m = nums1.size();
    int n = nums2.size();

    int low = 0;
    int high = m;
    int half = (m + n + 1) / 2;

    while (low <= high) {
        int cut1 = low + (high - low) / 2;
        int cut2 = half - cut1;

        int left1 = (cut1 == 0) ? INT_MIN : nums1[cut1 - 1];
        int right1 = (cut1 == m) ? INT_MAX : nums1[cut1];

        int left2 = (cut2 == 0) ? INT_MIN : nums2[cut2 - 1];
        int right2 = (cut2 == n) ? INT_MAX : nums2[cut2];

        // Both cross-boundary conditions must hold.
        if (left1 <= right2 && left2 <= right1) {
            if ((m + n) % 2 == 1) {
                return max(left1, left2);
            }

            // Cast before addition to avoid integer overflow.
            return (static_cast<double>(max(left1, left2)) +
                    min(right1, right2)) / 2.0;
        }

        if (left1 > right2) {
            // Too many elements were taken from nums1.
            high = cut1 - 1;
        } else {
            // Too few elements were taken from nums1.
            low = cut1 + 1;
        }
    }

    return 0.0; // Unreachable for valid sorted-array inputs.
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m, n;

    cout << "Enter the number of elements in the first array: ";
    cin >> m;

    vector<int> nums1(m);
    cout << "Enter the first sorted array: ";
    for (int i = 0; i < m; i++) {
        cin >> nums1[i];
    }

    cout << "Enter the number of elements in the second array: ";
    cin >> n;

    vector<int> nums2(n);
    cout << "Enter the second sorted array: ";
    for (int i = 0; i < n; i++) {
        cin >> nums2[i];
    }

    cout << fixed << setprecision(2);
    cout << "The median is " << findMedianSortedArrays(nums1, nums2) << ".\n";

    return 0;
}
