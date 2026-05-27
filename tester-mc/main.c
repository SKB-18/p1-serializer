#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdalign.h>
#include <stdarg.h>

#include "problem-monkey-crossing/monkey-crossing-api.h"
// #include "monkey-crossing.h"

// Data used only in tester
struct monkey_data {
    int tid;   // Thread ID for monkey
    char log[8192];  // Log to record crossing events
    char direction[16];  // Direction of crossing: "Eastbound" or "Westbound"
};
typedef struct monkey_data mdata_t;

// Log a message to logbuf with time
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

// Eastbound monkey function
void eastbound_func(void *arg) {
    mdata_t *md = (mdata_t *)arg;

    log_msg(md->log + strlen(md->log), "Monkey tid: %d, Eastbound start\n", md->tid);

    // Simulate crossing time
    struct timespec sleep_time = {1, 500000000L};
    nanosleep(&sleep_time, NULL);

    log_msg(md->log + strlen(md->log), "Monkey tid: %d, Eastbound end\n", md->tid);
}

// Westbound monkey function
void westbound_func(void *arg) {
    mdata_t *md = (mdata_t *)arg;

    log_msg(md->log + strlen(md->log), "Monkey tid: %d, Westbound start\n", md->tid);

    // Simulate crossing time
    struct timespec sleep_time = {1, 500000000L};
    nanosleep(&sleep_time, NULL);

    log_msg(md->log + strlen(md->log), "Monkey tid: %d, Westbound end\n", md->tid);
}

int main(int argc, char **argv) {
    //printf("Helooooooooooo\n");
    printf("%s: %s, start!\n", __func__, argv[0]);

    if (argc != 4) {
        fprintf(stderr, "Usage: ./out <n_eastbound> <n_westbound> <rope_capacity>\n");
        exit(EXIT_FAILURE);
    }

    int n_eastbound = atoi(argv[1]);
    int n_westbound = atoi(argv[2]);
    int rope_capacity = atoi(argv[3]);
    printf("%s: n_eastbound: %d, n_westbound: %d, rope_capacity: %d\n", __func__, n_eastbound, n_westbound, rope_capacity);

    // Initialize the monkey-crossing system with rope capacity
    init_monkey_crossing(rope_capacity);

    // Create arrays for threads and thread data
    pthread_t *eastbound_threads = (pthread_t *)malloc(sizeof(pthread_t) * n_eastbound);
    pthread_t *westbound_threads = (pthread_t *)malloc(sizeof(pthread_t) * n_westbound);
    tdata_t *eastbound_data = (tdata_t *)malloc(sizeof(tdata_t) * n_eastbound);
    tdata_t *westbound_data = (tdata_t *)malloc(sizeof(tdata_t) * n_westbound);

    // Launch eastbound monkeys
    for (int i = 0; i < n_eastbound; ++i) {
        mdata_t *temp = (mdata_t *)malloc(sizeof(mdata_t));
        memset(temp, 0, sizeof(mdata_t));
        temp->tid = i;
        strcpy(temp->direction, "Eastbound");

        memset(&eastbound_data[i], 0, sizeof(tdata_t));
        eastbound_data[i].tid = i;
        eastbound_data[i].type = 1; // Type 1 for eastbound
        eastbound_data[i].body = eastbound_func;
        eastbound_data[i].body_arg = temp;

        pthread_create(&eastbound_threads[i], NULL, eastbound_thread, &eastbound_data[i]);
    }

    // Launch westbound monkeys
    for (int i = 0; i < n_westbound; ++i) {
        mdata_t *temp = (mdata_t *)malloc(sizeof(mdata_t));
        memset(temp, 0, sizeof(mdata_t));
        temp->tid = i;
        strcpy(temp->direction, "Westbound");

        memset(&westbound_data[i], 0, sizeof(tdata_t));
        westbound_data[i].tid = i;
        westbound_data[i].type = 2; // Type 2 for westbound
        westbound_data[i].body = westbound_func;
        westbound_data[i].body_arg = temp;

        pthread_create(&westbound_threads[i], NULL, westbound_thread, &westbound_data[i]);
    }

    // Join eastbound threads
    for (int i = 0; i < n_eastbound; ++i) {
        pthread_join(eastbound_threads[i], NULL);
    }

    // Join westbound threads
    for (int i = 0; i < n_westbound; ++i) {
        pthread_join(westbound_threads[i], NULL);
    }

    // Finalize the monkey-crossing system
    finish_monkey_crossing();

    // Dump log
    printf("%s: tester-monkey-crossing done. Dumping data...\n", __func__);
    FILE *fp = fopen("tester-mc-dump.txt", "w");
    for (int i = 0; i < n_eastbound; ++i) {
        char *log = ((mdata_t *)eastbound_data[i].body_arg)->log;
        int ret = fwrite(log, sizeof(char), strlen(log), fp);
        if (ret != strlen(log)) {
            fprintf(stderr, "fwrite() failed.\n");
            exit(EXIT_FAILURE);
        }
    }
    for (int i = 0; i < n_westbound; ++i) {
        char *log = ((mdata_t *)westbound_data[i].body_arg)->log;
        int ret = fwrite(log, sizeof(char), strlen(log), fp);
        if (ret != strlen(log)) {
            fprintf(stderr, "fwrite() failed.\n");
            exit(EXIT_FAILURE);
        }
    }
    fprintf(fp, "\n");
    fclose(fp);

    // Sort log by time
    system("sort tester-mc-dump.txt >tester-mc-dump-sorted.txt 2>/dev/null");

    // Free memory
    for (int i = 0; i < n_eastbound; ++i) {
        free(eastbound_data[i].body_arg);
    }
    for (int i = 0; i < n_westbound; ++i) {
        free(westbound_data[i].body_arg);
    }
    free(eastbound_data);
    free(westbound_data);
    free(eastbound_threads);
    free(westbound_threads);

    printf("%s: bye!\n", __func__);
    return 0;
}

