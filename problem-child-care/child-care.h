#pragma once

#include "serializer/serializer-api.h"

// Child-care problem data structures
serializer_t *ser;  // Serializer for departure

// Crowds and queues for both arrival and departure
crowd_t *arrival_caregiver_c;
crowd_t *arrival_child_c;
queue_t *arrival_caregiver_q;
queue_t *arrival_child_q;

crowd_t *departure_caregiver_c;
crowd_t *departure_child_c;
queue_t *departure_caregiver_q;
queue_t *departure_child_q;
