#pragma once

#include "serializer/serializer-api.h"

// Monkey-crossing problem data structures
serializer_t *ser;
crowd_t *east_crowd, *west_crowd;
queue_t *monkey_queue;
int rope_capacity;
