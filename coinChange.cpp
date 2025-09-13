#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, d;
    cout << "Enter amount N: ";
    cin >> N;

    cout << "Enter number of coin types: ";
    cin >> d;

    vector<int> coins(d);
    cout << "Enter coin denominations:\n";
    for(int i = 0; i < d; i++) {
        cin >> coins[i];
    }

    // Sort coins in descending order for greedy approach
    sort(coins.rbegin(), coins.rend());

    int remaining = N;
    int totalCoins = 0;

    cout << "Change for " << N << " cents:\n";

    for(int i = 0; i < d; i++) {
        int count = remaining / coins[i];
        if(count > 0) {
            cout << coins[i] << " cents --- " << count << "\n";
            totalCoins += count;
            remaining -= count * coins[i];
        }
    }

    cout << "Total " << totalCoins << " coins\n";

    return 0;
}
