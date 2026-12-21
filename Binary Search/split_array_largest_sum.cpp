// Problem: Split Array Largest Sum (LeetCode 410)
// Approach: Binary search for the minimum possible largest subarray sum, using greedy partitioning to check feasibility.
// Time: O(N log S), where S is the sum of all array elements
// Space: O(1) auxiliary space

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

    int k;
    cout << "Enter the number of subarrays: ";
    cin >> k;

    int low = *max_element(nums.begin(), nums.end());
    int high = accumulate(nums.begin(), nums.end(), 0);
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        int subarrayCount = 1;
        int currentSum = 0;

        for (int x : nums) {
            // Start a new subarray only if adding x would exceed mid.
            if (currentSum + x > mid) {
                subarrayCount++;
                currentSum = x;
            } else {
                currentSum += x;
            }
        }

        if (subarrayCount <= k) {
            // This maximum sum is feasible; try to minimize it.
            ans = mid;
            high = mid - 1;
        } else {
            // Too many subarrays are needed; increase the allowed sum.
            low = mid + 1;
        }
    }

    cout << "The minimum possible largest subarray sum is " << ans << ".\n";

    return 0;
}
