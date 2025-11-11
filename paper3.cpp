#include <bits/stdc++.h>
using namespace std;

struct Item {
    int profit, weight, family;
    int id; // to identify item
};

int main() {
    int nFamilies;
    cout << "Enter number of families: ";
    cin >> nFamilies;

    vector<int> setupCost(nFamilies + 1), setupCap(nFamilies + 1);
    vector<vector<Item>> families(nFamilies + 1);

    // Step 1: Input family data
    for (int i = 1; i <= nFamilies; i++) {
        cout << "\nEnter setup cost and setup capacity for Family " << i << ": ";
        cin >> setupCost[i] >> setupCap[i];
        int nItems;
        cout << "Enter number of items in Family " << i << ": ";
        cin >> nItems;
        cout << "Enter profit and weight for each item:\n";
        for (int j = 0; j < nItems; j++) {
            Item it;
            cin >> it.profit >> it.weight;
            it.family = i;
            it.id = j + 1;
            families[i].push_back(it);
        }
    }

    int capacity;
    cout << "\nEnter knapsack capacity: ";
    cin >> capacity;

    // Step 2: Flatten all items
    vector<Item> allItems;
    for (int i = 1; i <= nFamilies; i++) {
        for (auto it : families[i])
            allItems.push_back(it);
    }

    // Step 3: Try all family activation combinations (brute force exact)
    int maxProfit = 0;
    vector<int> bestFam;
    vector<Item> bestItems;

    int totalComb = 1 << nFamilies; // 2^n combinations of families

    for (int mask = 1; mask < totalComb; mask++) {
        int setupUsed = 0, setupCostUsed = 0;
        vector<Item> activeItems;
        vector<int> activeFamilies;

        for (int i = 0; i < nFamilies; i++) {
            if (mask & (1 << i)) {
                activeFamilies.push_back(i + 1);
                setupUsed += setupCap[i + 1];
                setupCostUsed += setupCost[i + 1];
                for (auto it : families[i + 1]) activeItems.push_back(it);
            }
        }

        if (setupUsed > capacity) continue; // cannot fit setup capacities

        int remainingCap = capacity - setupUsed;
        int m = activeItems.size();

        // Step 4: 0-1 Knapsack DP for active families
        vector<vector<int>> dp(m + 1, vector<int>(remainingCap + 1, 0));

        for (int i = 1; i <= m; i++) {
            for (int w = 0; w <= remainingCap; w++) {
                if (activeItems[i - 1].weight <= w) {
                    dp[i][w] = max(
                        activeItems[i - 1].profit + dp[i - 1][w - activeItems[i - 1].weight],
                        dp[i - 1][w]
                    );
                } else dp[i][w] = dp[i - 1][w];
            }
        }

        // Backtrack to find selected items
        int w = remainingCap;
        vector<Item> selected;
        for (int i = m; i > 0; i--) {
            if (dp[i][w] != dp[i - 1][w]) {
                selected.push_back(activeItems[i - 1]);
                w -= activeItems[i - 1].weight;
            }
        }

        int totalProfit = dp[m][remainingCap] - setupCostUsed;

        if (totalProfit > maxProfit) {
            maxProfit = totalProfit;
            bestFam = activeFamilies;
            bestItems = selected;
        }
    }

    // Step 5: Output results
    cout << "\n--------------------------------------------\n";
    cout << "Final Optimal Families Selected: ";
    for (int f : bestFam) cout << f << " ";
    cout << "\nMaximum Net Profit: " << maxProfit << endl;

    cout << "\nSelected Items (Profit, Weight, Family):\n";
    for (auto it : bestItems) {
        cout << "(P=" << it.profit << ", W=" << it.weight << ", F=" << it.family << ")\n";
    }

    cout << "--------------------------------------------\n";

    return 0;
}
