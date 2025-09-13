#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cout << "Enter number of points: ";
    cin >> n;

    vector<double> points(n);
    cout << "Enter points in increasing order:\n";
    for(int i = 0; i < n; i++) cin >> points[i];

    vector<pair<double, double>> intervals;

    int i = 0;
    while(i < n) {
        double start = points[i];          // leftmost uncovered point
        double end = start + 1.0;          // unit-length interval
        intervals.push_back({start, end});

        // move i to the first point not covered by this interval
        while(i < n && points[i] <= end) i++;
    }

    cout << "Minimum number of intervals: " << intervals.size() << "\n";
    cout << "Intervals:\n";
    for(auto &it : intervals) {
        cout << it.first << " " << it.second << "\n";
    }

    return 0;
}
