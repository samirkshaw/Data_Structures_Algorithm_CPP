// Problem: Book Allocation (GFG)
// Approach: Binary search for the minimum feasible maximum page limit, using greedy contiguous allocation.
// Time: O(N log S), where S is the sum of all pages
// Space: O(1) auxiliary space

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cout << "Enter the number of books: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter the pages in each book: ";
    for (int i = 0; i < n; i++) {
        cin >> pages[i];
    }

    int m;
    cout << "Enter the number of students: ";
    cin >> m;

    // Every student must receive at least one book.
    if (m > n || m <= 0) {
        cout << "Allocation is not possible.\n";
        return 0;
    }

    long long low = *max_element(pages.begin(), pages.end());
    long long high = accumulate(pages.begin(), pages.end(), 0LL);
    long long ans = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;

        int studentsNeeded = 1;
        long long currentPages = 0;

        // Greedily give each student the longest contiguous group
        // that does not exceed the candidate page limit.
        for (int pageCount : pages) {
            if (currentPages + pageCount > mid) {
                studentsNeeded++;
                currentPages = pageCount;
            } else {
                currentPages += pageCount;
            }
        }

        if (studentsNeeded <= m) {
            // This limit is feasible; try to minimize it.
            ans = mid;
            high = mid - 1;
        } else {
            // Too many students are needed; increase the page limit.
            low = mid + 1;
        }
    }

    cout << "The minimum possible maximum pages allocated to a student is "
         << ans << ".\n";

    return 0;
}
