
#include <stdio.h>
#include "client.h"
#include "server.h"
#include "lab7.h"

sem_t *client_notify_semaphore = NULL;
int *client_result = NULL;

void add_element_to_end_of_queue(queue_element *ptr_queue_element) {
    queue_push_back(queue, ptr_queue_element);
}


void *client_thread(void *vptr_client_info) {
    int my_client_id = ((client_info *)vptr_client_info)->client_id;
    char *my_file_name = ((client_info *)vptr_client_info)->file_name;
    
    /*Comienza tu codigo*/
    
    // tu codigo estara aca
    
    
    /*fin de tu codigo*/
    
    return NULL;	
}


