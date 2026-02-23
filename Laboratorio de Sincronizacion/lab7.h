#ifndef __LAB7_H
#define __LAB7_H
#include <semaphore.h>

#include "queue.h"

extern sem_t queue_semaphore;
extern queue_t *queue;

typedef struct __queue_element {
    char *message;
    int client_id;
} queue_element;
#endif
