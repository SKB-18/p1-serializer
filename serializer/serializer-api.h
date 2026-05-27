#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>
#include <string.h>
#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <pthread.h>

struct psu_serializer {
    // add necessary members
    pthread_mutex_t lock;  // Mutex locking
    pthread_cond_t cond;
};
typedef struct psu_serializer serializer_t;

struct psu_crowd {
   int count;
   pthread_mutex_t lock;
   pthread_cond_t crowd_cond;
};
typedef struct psu_crowd crowd_t;



typedef struct queue_node {
    pthread_t thread;                 // The thread identifier
    struct queue_node *next;         // Pointer to the next node
} queue_node_t;

struct psu_queue {
    queue_node_t *front;             // Pointer to the front of the queue
    queue_node_t *rear;              // Pointer to the rear of the queue
    pthread_cond_t cond;             // Condition variable for signaling
    pthread_mutex_t lock;            // Mutex for protecting access
};
typedef struct psu_queue queue_t;




serializer_t *create_serializer();
void destroy_serializer(serializer_t *serial);
void enter_serializer(serializer_t *serial);
void exit_serializer(serializer_t *serial);

crowd_t *create_crowd(serializer_t *crowd);
void destroy_crowd(serializer_t *serial, crowd_t *crowd);
void join_crowd(serializer_t *serial, crowd_t *crowd, void (*body)(void *), void *body_args);
int crowd_count(serializer_t *serial, crowd_t *crowd);

queue_t *create_queue(serializer_t *serial);
void destroy_queue(serializer_t *serial, queue_t *queue);
void enqueue(serializer_t *serial, queue_t *queue, bool (*cond)(void *));

#endif

