
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "server.h"
#include "client.h"
#include "lab7.h"

sem_t server_notify_semaphore;
static queue_t *notice_queue = NULL;

static void free_notice_memory(void);
static void print_notice(void);
static int char_count(void);

typedef struct _notice {
    char *message;
    int client_id;
} notice;

static void add_element_to_end_of_notice(notice *ptr_notice) {
    if(notice_queue == NULL) {
        notice_queue = alloc_queue();
    }
    queue_push_back(notice_queue, ptr_notice);
}

static void free_notice_memory(void) {
    notice *thru;
    while(queue_size(notice_queue) > 0) {
        thru = (notice *) queue_pop_front(notice_queue);
        free(thru);
    }

    free_queue(notice_queue);
    notice_queue = NULL;
}

static void print_notice(void) {
    notice *thru;
    while(queue_size(notice_queue) > 0) {
        thru = queue_pop_front(notice_queue);
        fprintf(stderr, "CLIENT %d> %s\n", thru->client_id, thru->message);
        free(thru);
    }
}

static void char_count_iter(void *item, void *arg) {
    notice *thru = (notice *) item;
    int *count = (int *) arg;
    
    *count  = *count + strlen(thru->message);
}

static int char_count() {
    int count = 0;
    queue_iterate(notice_queue, char_count_iter, &count);
    return count;
}

void *server_thread(void *vptr)
{
    queue_element *queueElement;
    while (sem_wait(&server_notify_semaphore) == 0) {
        
        if (sem_wait(&queue_semaphore) == -1) {
            fprintf(stderr, "The server thread failed to acquire a lock on the queue. (Error Value = %d)\n", errno);
            free_notice_memory();
            exit(1);
        }
        if (queue == NULL) {
            print_notice();
            free_notice_memory();
            return NULL;
        }

        queueElement = (queue_element *) queue_pop_front(queue);
        int iClientID = queueElement->client_id;
        char *message = (char *)malloc(strlen(queueElement->message) + 1);
        strcpy(message, queueElement->message);
	
        free(queueElement);
        
        if (sem_post(&queue_semaphore) == -1) {
            fprintf(stderr, "The server thread failed to release the lock on the queue. (Error Value = %d)\n", errno);
            free_notice_memory();
            exit(1);
        }
        

        notice *ptr_notice = (notice *)malloc(sizeof(notice));
        ptr_notice->client_id = iClientID;
        ptr_notice->message = (char *)malloc(strlen(message) + 1);
        strcpy(ptr_notice->message, message);
        add_element_to_end_of_notice(ptr_notice);
	
        free(message);
	
        client_result[iClientID] = char_count();
        
        if (sem_post(&client_notify_semaphore[iClientID]) == -1) {
            fprintf(stderr, "The server thread failed to release post to a client notify queue. (Client ID = %d, Error Value = %d)\n", iClientID, errno);
            free_notice_memory();
            exit(1);
        }
        
    }

    print_notice();
    free_notice_memory();
    return NULL;
}

