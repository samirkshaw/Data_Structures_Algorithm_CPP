// Problem: Minimum Number of Days to Make m Bouquets
// Approach: Binary search for the earliest day on which at least m bouquets can be made.
// Time: O(N log D), where D = max(bloomDay) - min(bloomDay) + 1
// Space: O(N) for storing the input array; O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cout << "Enter the number of flowers: ";
    cin >> n;

    vector<int> bloomDay(n);
    cout << "Enter the bloom day of each flower: ";
    for (int i = 0; i < n; i++) {
        cin >> bloomDay[i];
    }

    int m, k;
    cout << "Enter the number of bouquets required: ";
    cin >> m;
    cout << "Enter the number of adjacent flowers per bouquet: ";
    cin >> k;

    if (m > n / k) {
        cout << "It is impossible to make the required bouquets.\n";
        return 0;
    }

    int low = *min_element(bloomDay.begin(), bloomDay.end());
    int high = *max_element(bloomDay.begin(), bloomDay.end());
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        int bouquets = 0;
        int consecutive = 0;

        for (int day : bloomDay) {
            if (day <= mid) {
                consecutive++;

                if (consecutive == k) {
                    bouquets++;
                    consecutive = 0;
                }
            } else {
                consecutive = 0;
            }

            if (bouquets >= m) {
                break;
            }
        }

        if (bouquets >= m) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << "The minimum number of days required is " << ans << ".\n";

    return 0;
}
