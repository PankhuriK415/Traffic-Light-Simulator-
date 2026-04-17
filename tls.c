#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 

#define MAX 100

struct Queue {
    int items[MAX];
    int front, rear;
};

void initQueue(struct Queue *q) {
    q->front = q->rear = -1;
}

int isEmpty(struct Queue *q) {
    return q->front == -1;
}

int isFull(struct Queue *q) {
    return q->rear == MAX - 1;
}

void enqueue(struct Queue *q, int car) {
    if (isFull(q)) {
        printf("Lane is full!\n");
        return;
    }
    if (isEmpty(q))
        q->front = 0;
    q->rear++;
    q->items[q->rear] = car;
}

int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        return -1;
    }
    int car = q->items[q->front];
    if (q->front >= q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return car;
}

void displayLane(struct Queue *q, char *laneName) {
    printf("%s Lane: ", laneName);
    if (isEmpty(q)) {
        printf("Empty\n");
        return;
    }
    for (int i = q->front; i <= q->rear; i++) {
        printf("Car%d ", q->items[i]);
    }
    printf("\n");
}

void trafficSignal(struct Queue *lanes[], char *names[]) {
    int cycle = 0;

    while (cycle < 10) { // run 10 cycles
        for (int i = 0; i < 4; i++) {
            printf("\n=================================\n");
            printf("Signal GREEN for %s lane\n", names[i]);

            for (int j = 0; j < 4; j++) {
                displayLane(lanes[j], names[j]);
            }

            int carsPassed = 0;
            while (!isEmpty(lanes[i]) && carsPassed < 2) {
                int car = dequeue(lanes[i]);
                printf("Car%d passed from %s lane\n", car, names[i]);
                carsPassed++;
                sleep(1);
            }

            printf("Signal YELLOW for %s lane\n", names[i]);
            sleep(1);

            printf("Signal RED for %s lane\n", names[i]);
            sleep(1);
        }
        cycle++;
    }
}

int main() {
    struct Queue north, south, east, west;

    initQueue(&north);
    initQueue(&south);
    initQueue(&east);
    initQueue(&west);

    struct Queue *lanes[4] = {&north, &east, &south, &west};
    char *names[4] = {"North", "East", "South", "West"};

    // Add some cars initially
    for (int i = 1; i <= 5; i++) enqueue(&north, i);
    for (int i = 6; i <= 10; i++) enqueue(&east, i);
    for (int i = 11; i <= 15; i++) enqueue(&south, i);
    for (int i = 16; i <= 20; i++) enqueue(&west, i);

    trafficSignal(lanes, names);

    return 0;
}