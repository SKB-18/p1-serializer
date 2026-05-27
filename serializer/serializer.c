#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "serializer-api.h"
#include "serializer.h"

serializer_t *create_serializer() {
    serializer_t *serial = malloc(sizeof(serializer_t));
    if (!serial) {
        perror("Failed to allocate serializer");
        exit(EXIT_FAILURE);
    }
    pthread_mutex_init(&serial->lock, NULL);
    return serial;
}

void destroy_serializer(serializer_t *serial) {
    pthread_mutex_destroy(&serial->lock);
    free(serial);
}

void enter_serializer(serializer_t *serial) {
    pthread_mutex_lock(&serial->lock);
}

void exit_serializer(serializer_t *serial) {
    pthread_mutex_unlock(&serial->lock);
}

crowd_t *create_crowd(serializer_t *serial) {
    crowd_t *crowd = malloc(sizeof(crowd_t));
    if (!crowd) {
        perror("Failed to allocate crowd");
        exit(EXIT_FAILURE);
    }
    crowd->count = 0;
    pthread_cond_init(&crowd->crowd_cond, NULL);
    return crowd;
}

void destroy_crowd(serializer_t *serial, crowd_t *crowd) {
    pthread_cond_destroy(&crowd->crowd_cond);
    free(crowd);
}

void join_crowd(serializer_t *serial, crowd_t *crowd, void (*body)(void *), void *body_args) {
    
    pthread_cond_signal(&serial->cond);
    pthread_mutex_unlock(&serial->lock);

    pthread_mutex_lock(&crowd->lock);
    crowd->count++;
    pthread_mutex_unlock(&crowd->lock);

    body(body_args);

    pthread_mutex_lock(&serial->lock);
    pthread_mutex_lock(&crowd->lock);
    crowd->count--;
    pthread_mutex_unlock(&crowd->lock);
}

int crowd_count(serializer_t *serial, crowd_t *crowd) {
    return crowd->count;
}

queue_t *create_queue(serializer_t *serial) {
    queue_t *queue = malloc(sizeof(queue_t));
    if (!queue) {
        perror("Failed to allocate queue");
        exit(EXIT_FAILURE);
    }
    pthread_cond_init(&queue->cond, NULL);
    pthread_mutex_init(&queue->lock, NULL);
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

void destroy_queue(serializer_t *serial, queue_t *queue) {
    pthread_cond_destroy(&queue->cond);
    pthread_mutex_destroy(&queue->lock);
    free(queue);
}

void enqueue(serializer_t *serial, queue_t *queue, bool (*cond)(void *)) {
    
    queue_node_t *new_node = malloc(sizeof(queue_node_t));
    new_node->thread = pthread_self();
    new_node->next = NULL;
    pthread_mutex_lock(&queue->lock);
    if (queue->rear) {
        queue->rear->next = new_node;
    } else {
        queue->front = new_node;
    }
    queue->rear = new_node;
    pthread_mutex_unlock(&serial->lock);
    pthread_mutex_unlock(&queue->lock);

    pthread_mutex_lock(&queue->lock);
    while (queue->front->thread != pthread_self()) {
        pthread_cond_wait(&queue->cond, &queue->lock);
    }
    pthread_mutex_unlock(&queue->lock);

    while (!cond(NULL)) {
       // pthread_cond_wait(&serial->cond, &serial->lock);
    }
    pthread_mutex_lock(&serial->lock);

    queue_node_t *temp = queue->front;
    queue->front = queue->front->next;
    if (!queue->front) {
        queue->rear = NULL;
    }
    free(temp);
    pthread_cond_signal(&queue->cond);
}
