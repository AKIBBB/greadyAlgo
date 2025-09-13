#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int index;
    double weight;
    double value;
    double ratio;
} Item;

int cmp(const void *a, const void *b) {
    Item *i1 = (Item*)a;
    Item *i2 = (Item*)b;
    if (i1->ratio < i2->ratio) return 1;
    if (i1->ratio > i2->ratio) return -1;
    return 0;
}

void fractionalKnapsack(Item items[], int n, double W) {
    qsort(items, n, sizeof(Item), cmp);

    double profit = 0.0;
    double remaining = W;

    for (int i = 0; i < n && remaining > 0; i++) {
        if (items[i].weight <= remaining) {
            printf("item %d: %.1f kg %.1f taka\n",
                   items[i].index, items[i].weight, items[i].value);
            remaining -= items[i].weight;
            profit += items[i].value;
        } else {

            double fraction = remaining / items[i].weight;
            printf("item %d: %.1f kg %.1f taka\n",
                   items[i].index, items[i].weight * fraction, items[i].value * fraction);
            profit += items[i].value * fraction;
            remaining = 0;
        }
    }
    printf("profit: %.0f taka\n", profit);
}

int main() {
    int n;
    scanf("%d", &n);

    Item items[n];
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &items[i].weight, &items[i].value);
        items[i].index = i + 1;
        items[i].ratio = items[i].value / items[i].weight;
    }

    double W;
    scanf("%lf", &W);

    fractionalKnapsack(items, n, W);

    return 0;
}
