#include <bits/stdc++.h>
using namespace std;

struct Event {
    string club;
    int start;
    int duration;
    int end; // calculated as start + duration
};

bool cmp(Event a, Event b) {
    return a.end < b.end; // sort by event ending time
}

int main() {
    int N;
    cout << "Enter number of booking requests: ";
    cin >> N;

    vector<Event> events(N);
    cout << "Enter booking requests (club_id start_time duration):\n";
    for(int i = 0; i < N; i++) {
        cin >> events[i].club >> events[i].start >> events[i].duration;
        events[i].end = events[i].start + events[i].duration;
    }

    int X;
    cout << "Enter cleanup time: ";
    cin >> X;

    // Sort events by end time
    sort(events.begin(), events.end(), cmp);

    vector<Event> selected;
    int lastEndTime = 0;

    for(auto &e : events) {
        if(e.start >= lastEndTime) { // no conflict
            selected.push_back(e);
            lastEndTime = e.end + X; // include cleanup time
        }
    }

    // Output selected events
    cout << selected.size() << "\n";
    for(auto &e : selected) {
        cout << e.club << " " << e.start << " " << e.duration << "\n";
    }

    return 0;
}
