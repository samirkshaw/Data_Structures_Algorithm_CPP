// Problem: Aggressive Cows
// Approach: Binary search for the maximum minimum distance, using greedy placement to check feasibility.
// Time: O(N log N + N log D), where D = max(stalls) - min(stalls)
// Space: O(1) auxiliary space, excluding sorting overhead

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;

    cout << "Enter the number of stalls: ";
    cin >> n;

    vector<int> stalls(n);
    cout << "Enter the stall positions: ";
    for (int i = 0; i < n; i++) {
        cin >> stalls[i];
    }

    cout << "Enter the number of cows: ";
    cin >> k;

    sort(stalls.begin(), stalls.end());

    int low = 1;
    int high = stalls.back() - stalls.front();
    int ans = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        // Greedily place each next cow at the earliest stall
        // that is at least 'mid' distance from the last placed cow.
        int cows = 1;
        int lastPlaced = stalls[0];

        for (int i = 1; i < n; i++) {
            if (stalls[i] - lastPlaced >= mid) {
                cows++;
                lastPlaced = stalls[i];
            }

            if (cows >= k) {
                break;
            }
        }

        if (cows >= k) {
            // This distance is feasible; try a larger minimum distance.
            ans = mid;
            low = mid + 1;
        } else {
            // Cannot place all cows; reduce the required distance.
            high = mid - 1;
        }
    }

    cout << "The maximum possible minimum distance is " << ans << ".\n";

    return 0;
}
