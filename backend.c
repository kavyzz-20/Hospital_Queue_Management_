#include <stdio.h>
#include <stdlib.h>

#define MAX_PATIENTS 100

typedef struct {
    int id;
    char name[50];
    int age;
    char disease[100];
    int priority;
} Patient;

typedef struct {
    Patient patients[MAX_PATIENTS];
    int size;
} Queue;

void initQueue(Queue *q) {
    q->size = 0;
}

int isEmpty(Queue *q) {
    return q->size == 0;
}

int isFull(Queue *q) {
    return q->size == MAX_PATIENTS;
}

// ✅ Priority-based enqueue (fixed)
void enqueue(Queue *q, Patient p) {
    if (isFull(q)) {
        printf("\nQueue is FULL!\n");
        return;
    }

    int i = q->size - 1;

    // Shift lower priority patients
    while (i >= 0 && q->patients[i].priority > p.priority) {
        q->patients[i + 1] = q->patients[i];
        i--;
    }

    q->patients[i + 1] = p;
    q->size++;

    printf("\nPatient Added (ID: %d)\n", p.id);
}

Patient dequeue(Queue *q) {
    Patient p;

    if (isEmpty(q)) {
        printf("\nQueue is EMPTY!\n");
        p.id = -1;
        return p;
    }

    p = q->patients[0];

    // Shift all elements left
    for (int i = 1; i < q->size; i++) {
        q->patients[i - 1] = q->patients[i];
    }

    q->size--;

    return p;
}

void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("\nNo patients in queue.\n");
        return;
    }

    printf("\nID   Name                 Age   Disease              Priority\n");

    for (int i = 0; i < q->size; i++) {
        printf("%-4d %-20s %-5d %-20s %-10s\n",
               q->patients[i].id,
               q->patients[i].name,
               q->patients[i].age,
               q->patients[i].disease,
               (q->patients[i].priority == 1) ? "Emergency" :
               (q->patients[i].priority == 2) ? "Normal" : "Unknown");
    }
}

void addPatient(Queue *q, int *idCounter) {
    Patient p;

    p.id = ++(*idCounter);

    printf("Enter Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Disease: ");
    scanf(" %[^\n]", p.disease);

    printf("Priority (1=Emergency, 2=Normal): ");
    scanf("%d", &p.priority);

    enqueue(q, p);
}

void servePatient(Queue *q) {
    Patient p = dequeue(q);

    if (p.id != -1) {
        printf("\nNow Serving: %s (ID: %d)\n", p.name, p.id);
    }
}

int main() {
    Queue q;
    int choice;
    int idCounter = 0;

    initQueue(&q);

    while (1) {
        printf("\n1. Add Patient");
        printf("\n2. Serve Patient");
        printf("\n3. Display Queue");
        printf("\n4. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPatient(&q, &idCounter);
                break;
            case 2:
                servePatient(&q);
                break;
            case 3:
                displayQueue(&q);
                break;
            case 4:
                exit(0);
            default:
                printf("\nInvalid choice\n");
        }
    }

    return 0;
}