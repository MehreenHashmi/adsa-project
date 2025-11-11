#include <bits/stdc++.h>
using namespace std;

struct Item {
    int id;
    double profit, weight, ratio, eta, irp;
};

// Function to sort by ratio (profit/weight)
bool cmpRatio(const Item &a, const Item &b) {
    return a.ratio > b.ratio;
}

int main() {
    int n;
    double M; // Knapsack capacity
    cout << "Enter number of items: ";
    cin >> n;

    vector<Item> items(n);

    cout << "Enter profits of items:\n";
    for (int i = 0; i < n; i++) {
        cin >> items[i].profit;
        items[i].id = i + 1;
    }

    cout << "Enter weights of items:\n";
    for (int i = 0; i < n; i++)
        cin >> items[i].weight;

    cout << "Enter knapsack capacity: ";
    cin >> M;

    // Step 1: Compute ratio r_i = p_i / w_i
    for (auto &it : items)
        it.ratio = it.profit / it.weight;

    sort(items.begin(), items.end(), cmpRatio);

    cout << "\nSorted by Profit/Weight Ratio:\n";
    for (auto &it : items)
        cout << "Item " << it.id << " -> Ratio: " << fixed << setprecision(4) << it.ratio << "\n";

    // Step 2: Threshold determination
    int m = n / 2;
    double wq = 0, pq = 0;
    for (int i = 0; i < m; i++) {
        wq += items[i].weight;
        pq += items[i].profit;
    }

    double phi = wq / M;
    cout << "\nStep 1- Threshold determination:\n";
    cout << "m = " << m << ", wq = " << wq << ", phi = " << fixed << setprecision(3) << phi << "\n";

    vector<int> selectedEE(n, 0), selectedIRP(n, 0);
    double W_EE = wq, P_EE = pq;
    double W_IRP = wq, P_IRP = pq;

    cout << "Initially selected first " << m << " items by greedy (1...m)\n";

    // Step 3: Expectation Efficiency (EE)
    cout << "\nStep 2- Expectation Efficiency (EE) Evaluation:\n";
    for (int i = m; i < n; i++) {
        items[i].eta = items[i].ratio / items[i - 1].ratio;
    }

    vector<Item> remainingEE(items.begin() + m, items.end());
    sort(remainingEE.begin(), remainingEE.end(),
         [](Item &a, Item &b) { return a.eta > b.eta; });

    for (auto &it : remainingEE)
        cout << "Item " << it.id << " -> η: " << fixed << setprecision(4) << it.eta << "\n";

    for (auto &it : remainingEE) {
        if (W_EE + it.weight <= M) {
            W_EE += it.weight;
            P_EE += it.profit;
            selectedEE[it.id - 1] = 1;
        }
    }

    for (int i = 0; i < m; i++)
        selectedEE[items[i].id - 1] = 1;

    cout << "\nSelected by EE: ";
    for (int i = 0; i < n; i++)
        cout << selectedEE[i] << " ";
    cout << "\nTotal Profit (EE) = " << P_EE << ", Weight = " << W_EE << "\n";

    // Step 4: Increasing Rate of Profit (IRP)
    cout << "\nStep 3- Increasing Rate of Profit (IRP) Evaluation:\n";
    double cumulativeProfit = pq;
    vector<Item> remainingIRP(items.begin() + m, items.end());
    for (int i = 0; i < remainingIRP.size(); i++) {
        cumulativeProfit += remainingIRP[i].profit;
        remainingIRP[i].irp = remainingIRP[i].profit / cumulativeProfit;
    }

    sort(remainingIRP.begin(), remainingIRP.end(),
         [](Item &a, Item &b) { return a.irp > b.irp; });

    for (auto &it : remainingIRP)
        cout << "Item " << it.id << " -> IRP: " << fixed << setprecision(4) << it.irp << "\n";

    for (auto &it : remainingIRP) {
        if (W_IRP + it.weight <= M) {
            W_IRP += it.weight;
            P_IRP += it.profit;
            selectedIRP[it.id - 1] = 1;
        }
    }

    for (int i = 0; i < m; i++)
        selectedIRP[items[i].id - 1] = 1;

    cout << "\nSelected by IRP: ";
    for (int i = 0; i < n; i++)
        cout << selectedIRP[i] << " ";
    cout << "\nTotal Profit (IRP) = " << P_IRP << ", Weight = " << W_IRP << "\n";

    // Step 5: Compare results
    cout << "\nFinal Comparison:\n";
    cout << "EE Profit = " << P_EE << ", IRP Profit = " << P_IRP << "\n";
    if (P_EE >= P_IRP) {
        cout << "\n✅ Final Selected Items (EE): ";
        for (int i = 0; i < n; i++)
            if (selectedEE[i]) cout << i + 1 << " ";
        cout << "\nTotal Profit = " << P_EE << "\n";
    } else {
        cout << "\n✅ Final Selected Items (IRP): ";
        for (int i = 0; i < n; i++)
            if (selectedIRP[i]) cout << i + 1 << " ";
        cout << "\nTotal Profit = " << P_IRP << "\n";
    }

    return 0;
}
