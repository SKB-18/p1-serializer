
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdalign.h>
#include <stdarg.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#include "problem-child-care/child-care-api.h"
#include "problem-child-care/child-care.h"

// Data used only in tester
struct resource_data {
    int tid;  // Thread ID
    char log[8192];  // Log buffer
};
typedef struct resource_data rdata_t;

// // Mutex and condition variables
// pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
// pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
// int arrival_count = 0;
// int total_arrivals = 0;

// Log a message to the log buffer with a timestamp
void log_msg(char *logbuf, const char *format, ...) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    int64_t ns = (ts.tv_sec * 1000000000UL) + ts.tv_nsec;

    int ret = sprintf(logbuf, "%ld: ", ns);
    va_list args;
    va_start(args, format);
    ret = vsprintf(logbuf + ret, format, args);
    va_end(args);
}

// Function to sleep using nanosleep
void do_sleep(double duration_in_sec) {
    struct timespec sleep_time;
    sleep_time.tv_sec = (time_t)duration_in_sec;  // Whole seconds
    sleep_time.tv_nsec = (long)((duration_in_sec - sleep_time.tv_sec) * 1e9);  // Nanoseconds for remaining fraction
    nanosleep(&sleep_time, NULL);
}

// Caregiver arrival function that writes to the log
void caregiver_arrive_func(void *arg) {
    rdata_t *rd = (rdata_t *)arg;
    // log_msg(rd->log + strlen(rd->log), "tid: %d, caregiver arriving ..\n", rd->tid);
    log_msg(rd->log + strlen(rd->log), "tid: %d, caregiver arrived\n", rd->tid);

    // Simulate caregiver work time with a random sleep
    unsigned int seed = (unsigned int)time(NULL) + rd->tid;
    double random_time = rand_r(&seed) / (RAND_MAX + 1.0) * 2.0;  // Random time between 0 to 2 seconds
    do_sleep(random_time);
    // log_msg(rd->log + strlen(rd->log), "tid: %d, caregiver arrived\n", rd->tid);

    // pthread_mutex_lock(&mutex);
    // arrival_count++;
    // if (arrival_count == total_arrivals) {
    //     pthread_cond_broadcast(&cond);  // Notify departure threads to start
    // }
    // pthread_mutex_unlock(&mutex);
}

// Caregiver departure function that writes to the log
void caregiver_depart_func(void *arg) {
    rdata_t *rd = (rdata_t *)arg;

    // Wait for all arrivals to complete
    // pthread_mutex_lock(&mutex);
    // while (arrival_count < total_arrivals) {
    //     pthread_cond_wait(&cond, &mutex);
    // }
    // pthread_mutex_unlock(&mutex);

    // log_msg(rd->log + strlen(rd->log), "tid: %d, caregiver leaving ..\n", rd->tid);

    // Simulate caregiver departure time with a random sleep
    unsigned int seed = (unsigned int)time(NULL) + rd->tid;
    double random_time = rand_r(&seed) / (RAND_MAX + 1.0) * 2.0;  // Random time between 0 to 2 seconds
    do_sleep(random_time);

    log_msg(rd->log + strlen(rd->log), "tid: %d, caregiver left\n", rd->tid);
}

// Child arrival function that writes to the log
void child_arrive_func(void *arg) {
    rdata_t *rd = (rdata_t *)arg;
    // log_msg(rd->log + strlen(rd->log), "tid: %d, child arriving ..\n", rd->tid);
    log_msg(rd->log + strlen(rd->log), "tid: %d, child arrived\n", rd->tid);

    // Simulate child presence with a random sleep
    unsigned int seed = (unsigned int)time(NULL) + rd->tid;
    double random_time = rand_r(&seed) / (RAND_MAX + 1.0) * 2.0;  // Random time between 0 to 2 seconds
    do_sleep(random_time);
    // log_msg(rd->log + strlen(rd->log), "tid: %d, child arrived\n", rd->tid);

    // pthread_mutex_lock(&mutex);
    // arrival_count++;
    // if (arrival_count == total_arrivals) {
    //     pthread_cond_broadcast(&cond);  // Notify departure threads to start
    // }
    // pthread_mutex_unlock(&mutex);
}

// Child departure function that writes to the log
void child_depart_func(void *arg) {
    rdata_t *rd = (rdata_t *)arg;

    // Wait for all arrivals to complete
    // pthread_mutex_lock(&mutex);
    // while (arrival_count < total_arrivals) {
    //     pthread_cond_wait(&cond, &mutex);
    // }
    // pthread_mutex_unlock(&mutex);

    // log_msg(rd->log + strlen(rd->log), "tid: %d, child leaving ..\n", rd->tid);

    // Simulate child departure time with a random sleep
    unsigned int seed = (unsigned int)time(NULL) + rd->tid;
    double random_time = rand_r(&seed) / (RAND_MAX + 1.0) * 2.0;  // Random time between 0 to 2 seconds
    do_sleep(random_time);

    log_msg(rd->log + strlen(rd->log), "tid: %d, child left\n", rd->tid);
}

int main(int argc, char **argv) {
    printf("%s: %s, start!\n", __func__, argv[0]);

    if (argc != 3) {
        fprintf(stderr, "Usage: ./out <n_caregivers> <n_children>\n");
        exit(EXIT_FAILURE);
    }

    int n_caregivers = atoi(argv[1]);
    int n_children = atoi(argv[2]);
    // total_arrivals = n_caregivers + n_children;  // Total number of arrival threads

    printf("%s: n_caregivers: %d, n_children: %d\n", __func__, n_caregivers, n_children);

    pthread_t *caregivers_a = (pthread_t *)malloc(sizeof(pthread_t) * n_caregivers);
    pthread_t *caregivers_d = (pthread_t *)malloc(sizeof(pthread_t) * n_caregivers);

    pthread_t *children_a = (pthread_t *)malloc(sizeof(pthread_t) * n_children);
    pthread_t *children_d = (pthread_t *)malloc(sizeof(pthread_t) * n_children);

    tdata_t *caregivers_data_a = (tdata_t *)malloc(sizeof(tdata_t) * n_caregivers);
    tdata_t *caregivers_data_d = (tdata_t *)malloc(sizeof(tdata_t) * n_caregivers);

    tdata_t *children_data_a = (tdata_t *)malloc(sizeof(tdata_t) * n_children);
    tdata_t *children_data_d = (tdata_t *)malloc(sizeof(tdata_t) * n_children);

    init_child_care();

    // Launch caregiver arrival threads
    printf("%s: launching caregivers ans children arrival threads...\n", __func__);


    // Launch child arrival threads
    // printf("%s: launching child arrival threads...\n", __func__);
    for (int i = 0; i < n_children; ++i) {
        rdata_t *temp = (rdata_t *)malloc(sizeof(rdata_t));
        memset(temp, 0, sizeof(rdata_t));
        temp->tid = i;

        memset(&children_data_a[i], 0, sizeof(tdata_t));
        children_data_a[i].tid = i;
        children_data_a[i].type = 2;
        children_data_a[i].body = child_arrive_func;
        children_data_a[i].body_arg = temp;

        pthread_create(&children_a[i], NULL, child_arrive_thread, &children_data_a[i]);
    }

    for (int i = 0; i < n_caregivers; ++i) {
        rdata_t *temp = (rdata_t *)malloc(sizeof(rdata_t));
        memset(temp, 0, sizeof(rdata_t));
        temp->tid = i;

        memset(&caregivers_data_a[i], 0, sizeof(tdata_t));
        caregivers_data_a[i].tid = i;
        caregivers_data_a[i].type = 1;
        caregivers_data_a[i].body = caregiver_arrive_func;
        caregivers_data_a[i].body_arg = temp;

        pthread_create(&caregivers_a[i], NULL, caregiver_arrive_thread, &caregivers_data_a[i]);
    }

    


    // Launch caregiver departure threads
    // printf("%s: launching caregiver departure threads...\n", __func__);
    for (int i = 0; i < n_caregivers; ++i) {
        rdata_t *temp = (rdata_t *)malloc(sizeof(rdata_t));
        memset(temp, 0, sizeof(rdata_t));
        temp->tid = i;

        memset(&caregivers_data_d[i], 0, sizeof(tdata_t));
        caregivers_data_d[i].tid = i;
        caregivers_data_d[i].type = 1;
        caregivers_data_d[i].body = caregiver_depart_func;
        caregivers_data_d[i].body_arg = temp;

        pthread_create(&caregivers_d[i], NULL, caregiver_depart_thread, &caregivers_data_d[i]);
    }

    // Launch child departure threads
    // printf("%s: launching child departure threads...\n", __func__);
    for (int i = 0; i < n_children; ++i) {
        rdata_t *temp = (rdata_t *)malloc(sizeof(rdata_t));
        memset(temp, 0, sizeof(rdata_t));
        temp->tid = i;

        memset(&children_data_d[i], 0, sizeof(tdata_t));
        children_data_d[i].tid = i;
        children_data_d[i].type = 2;
        children_data_d[i].body = child_depart_func;
        children_data_d[i].body_arg = temp;

        pthread_create(&children_d[i], NULL, child_depart_thread, &children_data_d[i]);
    }

    

    // Join child arrival threads
    for (int i = 0; i < n_children; ++i) {
        pthread_join(children_a[i], NULL);
    }

    // Join caregiver arrival threads
    for (int i = 0; i < n_caregivers; ++i) {
        pthread_join(caregivers_a[i], NULL);
    }
    
    // Join caregiver departure threads
    for (int i = 0; i < n_caregivers; ++i) {
        pthread_join(caregivers_d[i], NULL);
    }

    // Join child departure threads
    for (int i = 0; i < n_children; ++i) {
        pthread_join(children_d[i], NULL);
    }

    // printf("Helooooooo ..\n");
    finish_child_care();
    // printf("Helooooooo ..\n");
    // Dump log data
    printf("%s: Dumping log data...\n", __func__);
    FILE *fp = fopen("child-care-log.txt", "w");
    if (fp == NULL) {
        fprintf(stderr, "Error opening log file.\n");
        exit(EXIT_FAILURE);
    }

    // Write caregiver logs
    for (int i = 0; i < n_caregivers; ++i) {
        char *log = ((rdata_t *)caregivers_data_a[i].body_arg)->log;
        int ret = fwrite(log, sizeof(char), strlen(log), fp);
        if (ret != strlen(log)) {
            fprintf(stderr, "Error writing caregiver log.\n");
            exit(EXIT_FAILURE);
        }
    }

    // Write child logs
    for (int i = 0; i < n_children; ++i) {
        char *log = ((rdata_t *)children_data_a[i].body_arg)->log;
        int ret = fwrite(log, sizeof(char), strlen(log), fp);
        if (ret != strlen(log)) {
            fprintf(stderr, "Error writing child log.\n");
            exit(EXIT_FAILURE);
        }
    }

    // Write caregiver logs
    for (int i = 0; i < n_caregivers; ++i) {
        char *log = ((rdata_t *)caregivers_data_d[i].body_arg)->log;
        int ret = fwrite(log, sizeof(char), strlen(log), fp);
        if (ret != strlen(log)) {
            fprintf(stderr, "Error writing caregiver log.\n");
            exit(EXIT_FAILURE);
        }
    }

    // Write child logs
    for (int i = 0; i < n_children; ++i) {
        char *log = ((rdata_t *)children_data_d[i].body_arg)->log;
        int ret = fwrite(log, sizeof(char), strlen(log), fp);
        if (ret != strlen(log)) {
            fprintf(stderr, "Error writing child log.\n");
            exit(EXIT_FAILURE);
        }
    }

    fprintf(fp, "\n");
    fclose(fp);

    // Sort log by time
    system("sort child-care-log.txt > child-care-log-sorted.txt 2>/dev/null");

    // Free memory
    for (int i = 0; i < n_caregivers; ++i) {
        free(caregivers_data_a[i].body_arg);
        free(caregivers_data_d[i].body_arg);
    }
    for (int i = 0; i < n_children; ++i) {
        free(children_data_a[i].body_arg);
        free(children_data_d[i].body_arg);
    }

    free(caregivers_data_a);
    free(caregivers_data_d);
    free(children_data_a);
    free(children_data_d);
    free(caregivers_a);
    free(caregivers_d);
    free(children_a);
    free(children_d);

    printf("%s: end.\n", __func__);
    return 0;
}

