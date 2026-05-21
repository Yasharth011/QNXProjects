#include <stdio.h>
#include <pthread.h>

#define SIZE 16           // Total array size
#define NUM_THREADS 4     // Number of threads to create

int arr[SIZE];            // Array to process
int partial_sum[NUM_THREADS];  // Each thread stores its result here

// Structure to pass information to each thread
typedef struct {
    int thread_id;
    int start;
    int end;
} ThreadData;

// Thread function
void* process_array(void* arg) {
    ThreadData* data = (ThreadData*) arg;

    int tid = data->thread_id;
    int start = data->start;
    int end = data->end;

    int sum = 0;

    // Process assigned array portion
    for (int i = start; i < end; i++) {
        sum += arr[i];
    }

    // Store the partial sum
    partial_sum[tid] = sum;

    printf("Thread %d processed array[%d to %d], Partial Sum = %d\n",
           tid, start, end - 1, sum);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    // Initialize array with some values
    for (int i = 0; i < SIZE; i++) {
        arr[i] = i + 1;   // Example: 1,2,3,...16
    }

    int part = SIZE / NUM_THREADS;  // Portion size for each thread

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].thread_id = i;
        threadData[i].start = i * part;       // Start index
        threadData[i].end = (i + 1) * part;   // End index

        pthread_create(&threads[i], NULL, process_array, (void*)&threadData[i]);
    }

    // Main thread waits for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Combine all partial sums
    int total = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total += partial_sum[i];
    }

    printf("\nFinal Total Sum = %d\n", total);

    return 0;
}
