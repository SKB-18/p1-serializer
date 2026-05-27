#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>

#include "child-care-api.h"
#include "child-care.h"

// Global counters and mutexes
int caregiver_count = 0;
int child_count = 0;

pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t caregiver_cond = PTHREAD_COND_INITIALIZER;
pthread_cond_t child_cond = PTHREAD_COND_INITIALIZER;




// Condition to check if caregivers can depart
bool caregiver_depart_cond(void *arg) {
    return (crowd_count(ser, arrival_caregiver_c) > 1 || crowd_count(ser, arrival_child_c) == 0);
}

// Condition to check if children can arrive
bool child_arrival_cond(void *arg) {
    return (crowd_count(ser, arrival_caregiver_c) > 0);  // At least one caregiver must be present
}

// Condition to check if caregivers can arrive
bool caregiver_arrival_cond(void *arg) {
    return true;
}

// Condition to check if children can depart
bool child_depart_cond(void *arg) {
    return true;//(crowd_count(ser, departure_caregiver_c) > 0);
}



void init_child_care() {
    // Initialize the arrival serializer and its crowds and queues
    ser = create_serializer();
    arrival_caregiver_c = create_crowd(ser);
    arrival_child_c = create_crowd(ser);
    arrival_caregiver_q = create_queue(ser);
    arrival_child_q = create_queue(ser);

    // Initialize the departure serializer and its crowds and queues
    departure_caregiver_c = create_crowd(ser);
    departure_child_c = create_crowd(ser);
    departure_caregiver_q = create_queue(ser);
    departure_child_q = create_queue(ser);
}

void finish_child_care() {
    // Clean up for arrival and departure serializers
    destroy_queue(ser, arrival_caregiver_q);
    destroy_queue(ser, arrival_child_q);
    destroy_crowd(ser, arrival_caregiver_c);
    destroy_crowd(ser, arrival_child_c);
    destroy_queue(ser, departure_caregiver_q);
    destroy_queue(ser, departure_child_q);
    destroy_crowd(ser, departure_caregiver_c);
    destroy_crowd(ser, departure_child_c);
    destroy_serializer(ser);
}

// Caregiver arrival thread
void *caregiver_arrive_thread(void *arg) {
    tdata_t *td = (tdata_t *)arg;

    pthread_mutex_lock(&count_mutex);
    caregiver_count++;
    pthread_cond_broadcast(&caregiver_cond);  // Notify waiting children that a caregiver has arrived
    pthread_mutex_unlock(&count_mutex);

    enter_serializer(ser);
    enqueue(ser, arrival_caregiver_q, caregiver_arrival_cond);
    join_crowd(ser, arrival_caregiver_c, td->body, td->body_arg);
    exit_serializer(ser);

    pthread_exit(NULL);
}

// Caregiver departure thread
void *caregiver_depart_thread(void *arg) {
    tdata_t *td = (tdata_t *)arg;

    pthread_mutex_lock(&count_mutex);
    while (caregiver_count <= 1 && child_count > 0) {
        pthread_cond_wait(&caregiver_cond, &count_mutex);  // Wait until it's safe to depart
    }
    caregiver_count--;
    pthread_mutex_unlock(&count_mutex);

    enter_serializer(ser);
    enqueue(ser, departure_caregiver_q, caregiver_depart_cond);
    join_crowd(ser, departure_caregiver_c, td->body, td->body_arg);
    exit_serializer(ser);

    pthread_exit(NULL);
}

// Child arrival thread
void *child_arrive_thread(void *arg) {
    tdata_t *td = (tdata_t *)arg;

    pthread_mutex_lock(&count_mutex);
    while (caregiver_count == 0) {
        pthread_cond_wait(&caregiver_cond, &count_mutex);  // Wait until a caregiver is available
    }
    child_count++;
    pthread_mutex_unlock(&count_mutex);

    enter_serializer(ser);
    enqueue(ser, arrival_child_q, child_arrival_cond);
    join_crowd(ser, arrival_child_c, td->body, td->body_arg);
    exit_serializer(ser);

    pthread_exit(NULL);
}

// Child departure thread
void *child_depart_thread(void *arg) {
    tdata_t *td = (tdata_t *)arg;

    pthread_mutex_lock(&count_mutex);
    child_count--;
    pthread_cond_broadcast(&caregiver_cond);  // Notify caregivers that a child has left
    pthread_mutex_unlock(&count_mutex);

    enter_serializer(ser);
    enqueue(ser, departure_child_q, child_depart_cond);
    join_crowd(ser, departure_child_c, td->body, td->body_arg);
    exit_serializer(ser);

    pthread_exit(NULL);
}

