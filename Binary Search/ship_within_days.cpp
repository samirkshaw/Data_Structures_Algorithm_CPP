// Problem: Capacity To Ship Packages Within D Days
// Approach: Binary search for the minimum ship capacity that ships packages in at most the allowed days.
// Time: O(N log S), where S is the sum of all package weights
// Space: O(N) for storing the input array; O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cout << "Enter the number of packages: ";
    cin >> n;

    vector<int> weights(n);
    cout << "Enter the weight of each package in conveyor-belt order: ";
    for (int i = 0; i < n; i++) {
        cin >> weights[i];
    }

    int days;
    cout << "Enter the number of days available: ";
    cin >> days;

    int low = *max_element(weights.begin(), weights.end());
    int high = accumulate(weights.begin(), weights.end(), 0);
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        int requiredDays = 1;
        int currentLoad = 0;

        for (int weight : weights) {
            if (currentLoad + weight <= mid) {
                currentLoad += weight;
            } else {
                requiredDays++;
                currentLoad = weight;
            }
        }

        if (requiredDays <= days) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << "The minimum ship capacity is " << ans << ".\n";

    return 0;
}
