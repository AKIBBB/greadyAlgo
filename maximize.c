#include <stdio.h>
#include <stdlib.h>

// Structure for each question
typedef struct {
    int index;
    double marks;
    double time;
    double ratio; // marks per minute
} Question;

// Comparison for sorting (descending by ratio)
int cmp(const void *a, const void *b) {
    Question *q1 = (Question*)a;
    Question *q2 = (Question*)b;
    if (q1->ratio < q2->ratio) return 1;
    if (q1->ratio > q2->ratio) return -1;
    return 0;
}

// Greedy function to compute max marks
double greedyExam(Question q[], int n, double T, int printDetails) {
    qsort(q, n, sizeof(Question), cmp);

    double totalMarks = 0.0;
    double remaining = T;

    for (int i = 0; i < n && remaining > 0; i++) {
        if (q[i].time <= remaining) {
            // Fully answer this question
            totalMarks += q[i].marks;
            if (printDetails) {
                printf("ques %d 100%% done -- %.0f marks\n", q[i].index, q[i].marks);
            }
            remaining -= q[i].time;
        } else {
            // Partial answer
            double fraction = remaining / q[i].time;
            double gained = q[i].marks * fraction;
            totalMarks += gained;
            if (printDetails) {
                printf("ques %d %.0f%% done -- %.0f marks\n",
                       q[i].index, fraction * 100, gained);
            }
            remaining = 0;
        }
    }
    return totalMarks;
}

int main() {
    int M, T, N;
    scanf("%d %d %d", &M, &T, &N);

    Question q[N];
    for (int i = 0; i < N; i++) {
        scanf("%lf %lf", &q[i].marks, &q[i].time);
        q[i].index = i + 1;
        q[i].ratio = q[i].marks / q[i].time;
    }

    // Copy questions array because qsort modifies it
    Question q1[N], q2[N];
    for (int i = 0; i < N; i++) {
        q1[i] = q[i];
        q2[i] = q[i];
    }

    // (a) Answering alone
    double bestAlone = greedyExam(q1, N, T, 1);
    printf("Maximum %.0f marks answering alone\n", bestAlone);

    // (b) Answering with a friend (2T time)
    double bestWithFriend = greedyExam(q2, N, 2.0 * T, 0);
    printf("Maximum %.0f marks answering with a friend\n", bestWithFriend);

    return 0;
}
