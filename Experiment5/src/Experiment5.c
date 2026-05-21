#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5     // Size of circular buffer
#define PRODUCERS 3       // Number of producer threads
#define CONSUMERS 3       // Number of consumer threads

int buffer[BUFFER_SIZE];  // The circular queue
int in = 0;               // Points to next empty slot
int out = 0;              // Points to next full slot
int count = 0;            // Number of items in buffer

pthread_mutex_t lock;          // Mutex for critical section
pthread_cond_t not_full;       // Condition variable for producer
pthread_cond_t not_empty;      // Condition variable for consumer

// Insert item into circular buffer
void buffer_insert(int item) {
    buffer[in] = item;
    in = (in + 1) % BUFFER_SIZE;
    count++;
}

// Remove item from circular buffer
int buffer_remove() {
    int item = buffer[out];
    out = (out + 1) % BUFFER_SIZE;
    count--;
    return item;
}

// Producer thread function
void* producer(void* arg) {
    int id = *(int*)arg;

    while (1) {
        int item = rand() % 100 + 1; // Produce an item

        // Enter critical section
        pthread_mutex_lock(&lock);

        // If buffer full → wait
        while (count == BUFFER_SIZE) {
            printf("Producer %d waiting... Buffer FULL.\n", id);
            pthread_cond_wait(&not_full, &lock);
        }

        // Insert item
        buffer_insert(item);
        printf("Producer %d produced %d → Buffer Count: %d\n", id, item, count);

        // Signal consumers that buffer is NOT empty now
        pthread_cond_signal(&not_empty);

        pthread_mutex_unlock(&lock);

        usleep(100000); // Slow down production
    }
}

// Consumer thread function
void* consumer(void* arg) {
    int id = *(int*)arg;

    while (1) {
        // Enter critical section
        pthread_mutex_lock(&lock);

        // If buffer empty → wait
        while (count == 0) {
            printf("Consumer %d waiting... Buffer EMPTY.\n", id);
            pthread_cond_wait(&not_empty, &lock);
        }

        // Remove item
        int item = buffer_remove();
        printf("Consumer %d consumed %d ← Buffer Count: %d\n", id, item, count);

        // Signal producers that buffer is NOT full now
        pthread_cond_signal(&not_full);

        pthread_mutex_unlock(&lock);

        usleep(150000); // Slow down consumption
    }
}

int main() {
    pthread_t prod_threads[PRODUCERS], cons_threads[CONSUMERS];
    int prod_ids[PRODUCERS], cons_ids[CONSUMERS];

    // Initialize mutex and condition variables
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&not_empty, NULL);
    pthread_cond_init(&not_full, NULL);

    // Create producer threads
    for (int i = 0; i < PRODUCERS; i++) {
        prod_ids[i] = i + 1;
        pthread_create(&prod_threads[i], NULL, producer, &prod_ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < CONSUMERS; i++) {
        cons_ids[i] = i + 1;
        pthread_create(&cons_threads[i], NULL, consumer, &cons_ids[i]);
    }

    // Join all threads
    for (int i = 0; i < PRODUCERS; i++)
        pthread_join(prod_threads[i], NULL);

    for (int i = 0; i < CONSUMERS; i++)
        pthread_join(cons_threads[i], NULL);

    // Destroy mutex & conditions (not reached here)
    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);

    return 0;
}
