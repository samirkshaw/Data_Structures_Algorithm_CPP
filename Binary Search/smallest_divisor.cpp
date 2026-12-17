// Problem: Find the Smallest Divisor Given a Threshold
// Approach: Binary search for the smallest divisor whose ceiling-division sum is <= threshold.
// Time: O(N log M), where M is the maximum element in nums
// Space: O(N) for storing the input array; O(1) auxiliary space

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

    int threshold;
    cout << "Enter the threshold: ";
    cin >> threshold;

    int low = 1;
    int high = *max_element(nums.begin(), nums.end());
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        long long sum = 0;

        for (int i = 0; i < n; i++) {
            sum += (nums[i] + 1LL * mid - 1) / mid;
        }

        if (sum <= threshold) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << "The smallest divisor is " << ans << "\n";

    return 0;
}
