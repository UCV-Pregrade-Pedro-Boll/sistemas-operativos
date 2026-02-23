#ifndef __SERVER_H
#define __SERVER_H
#include <semaphore.h>

#include "queue.h"

extern sem_t server_notify_semaphore;

void *server_thread(void *);
#endif
