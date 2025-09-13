#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    double value;
    double weight;
    double ratio;
} Item;

int main() {
    int n, k;
    printf("Enter number of items: ");
    scanf("%d", &n);

    Item items[n];
    printf("Enter items (name value weight):\n");
    for(int i = 0; i < n; i++) {
        scanf("%s %lf %lf", items[i].name, &items[i].value, &items[i].weight);
        items[i].ratio = items[i].value / items[i].weight;
    }

    printf("Enter number of thieves: ");
    scanf("%d", &k);

    double W[k];
    printf("Enter capacities of thieves: ");
    for(int i = 0; i < k; i++) {
        scanf("%lf", &W[i]);
    }

    // Sort items by value/weight ratio in decreasing order (simple bubble sort)
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(items[j].ratio < items[j+1].ratio) {
                Item temp = items[j];
                items[j] = items[j+1];
                items[j+1] = temp;
            }
        }
    }

    double remainingWeight[n];
    for(int i = 0; i < n; i++) remainingWeight[i] = items[i].weight;

    int thievesUsed = 0;
    for(int i = 0; i < k; i++) {
        double capacity = W[i];
        double profit = 0.0;
        int itemTaken = 0;
        printf("Thief %d:\n", i+1);

        for(int j = 0; j < n; j++) {
            if(remainingWeight[j] > 0 && capacity > 0) {
                double take = (remainingWeight[j] < capacity) ? remainingWeight[j] : capacity;
                profit += take * items[j].ratio;
                remainingWeight[j] -= take;
                capacity -= take;
                printf("  Taking %s: %.1lf kg %.1lf taka\n", items[j].name, take, take*items[j].ratio);
                itemTaken = 1;
            }
        }

        if(itemTaken) {
            printf("Thief %d profit: %.1lf taka\n", i+1, profit);
            thievesUsed++;
        }
    }

    printf("Total %d thieves stole from the warehouse.\n", thievesUsed);

    int itemsLeft = 0;
    printf("Still following items are left\n");
    for(int i = 0; i < n; i++) {
        if(remainingWeight[i] > 0) {
            printf("%s %.1lf kg %.1lf taka\n", items[i].name, remainingWeight[i], remainingWeight[i]*items[i].ratio);
            itemsLeft = 1;
        }
    }
    if(!itemsLeft) printf("None\n");

    return 0;
}
