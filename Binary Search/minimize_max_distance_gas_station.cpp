// Problem: Minimize Max Distance to Gas Station
// Approach: Binary search on the answer (maximum allowed gap), counting the minimum
// number of new stations required to make every existing gap no larger than mid.
// Time: O(N * I), where I is the number of binary-search iterations (100 here)
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;

    cout << "Enter the number of existing gas stations: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter the station positions in sorted order: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Enter the number of new stations: ";
    cin >> k;

    long double low = 0.0L;
    long double high = 0.0L;

    // The largest existing gap is a valid upper bound.
    for (int i = 1; i < n; i++) {
        high = max(high, (long double)(arr[i] - arr[i - 1]));
    }

    // Fixed iterations provide sufficient precision for the required 1e-6 tolerance.
    for (int iteration = 0; iteration < 100; iteration++) {
        long double mid = low + (high - low) / 2.0L;

        long long required = 0;

        // Count the new stations needed in every existing gap.
        for (int i = 1; i < n; i++) {
            long double gap = arr[i] - arr[i - 1];

            // Subtract a tiny tolerance to avoid overcounting near exact integer ratios.
            long long needed = (long long)ceill(gap / mid - 1e-12L) - 1;
            required += needed;

            if (required > k) {
                break;
            }
        }

        if (required <= k) {
            // Feasible: try to minimize the maximum distance further.
            high = mid;
        } else {
            // Infeasible: allow a larger maximum distance.
            low = mid;
        }
    }

    cout << fixed << setprecision(6);
    cout << "Minimum possible maximum distance: " << high << '\n';

    return 0;
}
