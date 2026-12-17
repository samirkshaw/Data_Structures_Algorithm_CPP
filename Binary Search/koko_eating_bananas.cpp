// Problem: Koko Eating Bananas
// Approach: Binary search for the minimum eating speed that allows Koko to finish within h hours.
// Time: O(N log M), where N is the number of piles and M is the maximum pile size
// Space: O(N) for storing the input array; O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cout << "Enter the number of piles: ";
    cin >> n;

    vector<int> piles(n);
    cout << "Enter the bananas in each pile: ";
    for (int i = 0; i < n; i++) {
        cin >> piles[i];
    }

    int h;
    cout << "Enter the number of hours: ";
    cin >> h;

    int low = 1;
    int high = *max_element(piles.begin(), piles.end());
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        long long hours = 0;

        for (int pile : piles) {
            hours += (pile + 1LL * mid - 1) / mid;

            // This speed is already invalid; no need to process more piles.
            if (hours > h) {
                break;
            }
        }

        if (hours <= h) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << "The minimum eating speed is " << ans << " bananas per hour.\n";

    return 0;
}
