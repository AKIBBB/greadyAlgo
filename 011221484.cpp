#include <stdio.h>

void minStops(int D, int m, int n, int stations[]) {
    // Add destination as a "virtual station"
    stations[n] = D;
    n++;

    int curr = 0;   // current position (start at 0 miles)
    int lastStop = 0; // last stop index
    int i = 0;

    while (curr + m < D) {
        // Find the furthest station we can reach from current position
        int nextStop = lastStop;
        while (i < n && stations[i] <= curr + m) {
            nextStop = i;
            i++;
        }

        if (nextStop == lastStop) {
            printf("Cannot reach destination!\n");
            return;
        }

        if (stations[nextStop] < D) {
            printf("stop at gas station %d ( %d miles)\n", nextStop + 1, stations[nextStop]);
        }

        curr = stations[nextStop];
        lastStop = nextStop;
    }
}

int main() {
    int D, m, n;


    scanf("%d", &D); // Total distance
    scanf("%d", &m); // Full tank distance
    scanf("%d", &n); // Number of stations

    int stations[1000];
    for (int i = 0; i < n; i++) {
        scanf("%d", &stations[i]);
    }

    // Solve
    minStops(D, m, n, stations);

    return 0;
}
