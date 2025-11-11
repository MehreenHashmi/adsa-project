#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Improved DP for 0-1 Knapsack (Pferschy 1999)
int main() {
    int n, capacity;
    cout << "Enter number of items: ";
    cin >> n;
    vector<int> weight(n + 1), profit(n + 1);

    cout << "Enter weights of items:\n";
    for (int i = 1; i <= n; i++) cin >> weight[i];
    cout << "Enter profits of items:\n";
    for (int i = 1; i <= n; i++) cin >> profit[i];
    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    vector<int> dp(capacity + 1, 0);

    cout << "\n=== Step-wise DP Table Update ===\n";
    for (int i = 1; i <= n; i++) {
        cout << "\nProcessing item " << i << " (Weight = " << weight[i]
             << ", Profit = " << profit[i] << "):\n";
        for (int w = capacity; w >= weight[i]; w--) {
            int old = dp[w];
            dp[w] = max(dp[w], dp[w - weight[i]] + profit[i]);
            cout << "Capacity " << w << ": Max(" << old << ", "
                 << dp[w - weight[i]] + profit[i] << ") = " << dp[w] << endl;
        }
    }

    cout << "\nMaximum Profit = " << dp[capacity] << endl;
    return 0;
}
