
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "lab7.h"
#include "server.h"
#include "client.h"
#include "queue.h"

sem_t queue_semaphore;
queue_t *queue = NULL;

int main(int argc, char **argv)
{
	int i;
	queue = alloc_queue();
    /* Inicia tu codigo*/

	/*Inicializo los semaforos y el arreglo de resultados del cliente*/
	queue_semaphore=argc-1;
	client_notify_semaphore=argc-1;
	server_notify_semaphore=argc-1;
	for(i=0;i<argc-1;i++){client_result[i]=NULL;}
	
	/*creacion de los hilos*/
	
	pthread_t server;
	pthread_t client_id[argc-1];
	
	pthread_create(&server,NULL, (void *)server_thread(),NULL);
	for(i=0;i<argc-1;i++){pthread(client_id[i],NULL,(void *)client_thread(),argv[i+1]);}
	
	/*Espero los hilos*/
	pthread_join(server);
	for(i=0;i<argc-1;i++){pthread_join(client_id[i]);};
	

    /* fin codigo*/
    
    return 0; 
}

