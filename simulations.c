#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_QUEUE 1000

typedef struct {
    double arrival_time[MAX_QUEUE];
    int front, rear;
    int size;
} Queue;

void enqueue(Queue *q, double t) {
    if (q->size < MAX_QUEUE) {
        q->arrival_time[q->rear] = t;
        q->rear = (q->rear + 1) % MAX_QUEUE;
        q->size++;
    } else {
        printf("Queue full! Cannot add more customers.\n");
    }
}

double dequeue(Queue *q) {
    if (q->size == 0) return -1;
    double t = q->arrival_time[q->front];
    q->front = (q->front + 1) % MAX_QUEUE;
    q->size--;
    return t;
}

double exponential(double rate) {
    double u = (double)rand() / RAND_MAX;
    return -log(1 - u) / rate;
}

int main() {
    srand(time(NULL));

    double lambda = 0.7;
    double mu = 1.0;
    int max_customers = 2000;

    double time_now = 0.0;
    double next_arrival = exponential(lambda);
    double next_departure = INFINITY;

    int num_in_system = 0;
    int served = 0;

    Queue q = {{0}, 0, 0, 0};

    double last_event_time = 0.0;
    double area_num_in_system = 0.0;
    double total_wait_time = 0.0;

    char command;

    while (1) {
        double time_next = (next_arrival < next_departure) ? next_arrival : next_departure;
        area_num_in_system += num_in_system * (time_next - last_event_time);
        last_event_time = time_next;
        time_now = time_next;

        if (time_now == next_arrival) {
            num_in_system++;
            next_arrival = time_now + exponential(lambda);

            if (num_in_system == 1) {
                next_departure = time_now + exponential(mu);
            } else {
                enqueue(&q, time_now);
            }
        } else {
            num_in_system--;
            served++;

            if (q.size > 0) {
                double arrival_time = dequeue(&q);
                total_wait_time += time_now - arrival_time;
                next_departure = time_now + exponential(mu);
            } else {
                next_departure = INFINITY;
            }
        }

        printf("Time: %.2f | In system: %d | Queue length: %d\n", 
               time_now, num_in_system, q.size);
        printf("Commands: [a]dd customer, [d]elete front, [q]uit, [Enter] continue: ");
        command = getchar();
        getchar();

        if (command == 'q') break;
        if (command == 'a') {
            printf("Adding customer manually.\n");
            num_in_system++;
            if (num_in_system > 1) enqueue(&q, time_now);
        }
        if (command == 'd' && q.size > 0) {
            printf("Deleting customer from front of queue.\n");
            dequeue(&q);
            num_in_system--;
        }
    }

    double avg_L = area_num_in_system / time_now;
    double avg_Wq = total_wait_time / (served > 0 ? served : 1);
    double utilization = lambda / mu;

    printf("\n---- Simulation Summary ----\n");
    printf("Average number in system (L): %.4f\n", avg_L);
    printf("Average wait in queue (Wq): %.4f\n", avg_Wq);
    printf("Server utilization (rho): %.4f\n", utilization);

    return 0;
}
  