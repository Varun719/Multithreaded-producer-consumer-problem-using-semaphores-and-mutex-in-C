#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 10

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

// Function to display the buffer state in the terminal
void draw_buffer() {
    printf("\nBuffer: ");
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (i >= out && i < in) {
            printf("[ %d ] ", buffer[i]);  // Display filled slots with values
        } else {
            printf("[  ] ");  // Display empty slots
        }
    }
    printf("\n");
}

void *producer(void *arg) {
    int item;
    for (int i = 0; i < 20; i++) {
        item = rand() % 100;  // Produce an item
        
        sem_wait(&empty);  // Wait for an empty slot
        pthread_mutex_lock(&mutex);  // Lock the buffer
        
        buffer[in] = item;
        printf("Producer produced item: %d at index %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;
        
        // Draw the buffer state
        draw_buffer();
        
        pthread_mutex_unlock(&mutex);  // Unlock the buffer
        sem_post(&full);  // Signal that there is a full slot
        
        sleep(1);  // Simulate time to produce
    }
    pthread_exit(NULL);
}

void *consumer(void *arg) {
    int item;
    for (int i = 0; i < 20; i++) {
        sem_wait(&full);  // Wait for a full slot
        pthread_mutex_lock(&mutex);  // Lock the buffer
        
        item = buffer[out];
        printf("Consumer consumed item: %d from index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;
        
        // Draw the buffer state
        draw_buffer();
        
        pthread_mutex_unlock(&mutex);  // Unlock the buffer
        sem_post(&empty);  // Signal that there is an empty slot
        
        sleep(1);  // Simulate time to consume
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t prod, cons;

    // Initialize semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create producer and consumer threads
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    // Wait for producer and consumer threads to finish
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    // Cleanup semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}
