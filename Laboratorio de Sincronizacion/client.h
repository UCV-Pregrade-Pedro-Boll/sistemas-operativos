#ifndef __CLIENT_H
#define __CLIENT_H
#include <semaphore.h>
#include "lab7.h"

extern sem_t *client_notify_semaphore;
extern int *client_result;

typedef struct __client_info
{
	int client_id;
	char *file_name;
} client_info;

void *client_thread(void *);
#endif
