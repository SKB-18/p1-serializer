#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "monkey-crossing-api.h"
#include "monkey-crossing.h"

void init_monkey_crossing(int capacity) {
    rope_capacity = capacity;
    ser = create_serializer();

    east_crowd = create_crowd(ser);
    west_crowd = create_crowd(ser);

    monkey_queue = create_queue(ser);
    //queue = create_queue(ser);
}

void finish_monkey_crossing() {
    // destroy_queue(ser, east_queue);
    destroy_queue(ser, monkey_queue);
    destroy_crowd(ser, east_crowd);
    destroy_crowd(ser, west_crowd);
    destroy_serializer(ser);
}

bool eastbound_cond(void *arg) {
    return (crowd_count(ser, west_crowd) == 0) && (crowd_count(ser, east_crowd) < rope_capacity);
}

bool westbound_cond(void *arg) {
    return (crowd_count(ser, east_crowd) == 0) && (crowd_count(ser, west_crowd) < rope_capacity);
}

void *eastbound_thread(void *arg) {
    tdata_t *td = (tdata_t *)arg;

    enter_serializer(ser);
    
    enqueue(ser, monkey_queue, eastbound_cond);
    join_crowd(ser, east_crowd, td->body, td->body_arg);

    exit_serializer(ser);
    pthread_exit(NULL);
}

void *westbound_thread(void *arg) {
    tdata_t *td = (tdata_t *)arg;

    enter_serializer(ser);

    enqueue(ser, monkey_queue, westbound_cond);
    join_crowd(ser, west_crowd, td->body, td->body_arg);

    exit_serializer(ser);
    pthread_exit(NULL);
}

