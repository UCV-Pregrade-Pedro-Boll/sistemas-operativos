#include "stdio.h"
#include "stdlib.h"
#include "pthread.h"
#include "string.h"
#include "unistd.h"
#include "string.h"
#include "limits.h"
#include "signal.h"
#include "fcntl.h"
#include "time.h"
#include "sys/types.h"
#include "sys/times.h"

int mos=0,conta=0,conta2=10,comand1=0,hist=0,k,z=0,x,fl=0,fl2=0;
char history[500][10];


void pr_times(clock_t real, struct tms *tmsstart, struct tms *tmsend,char* nombre,char* directo)
{
	FILE *archivo; 
	archivo= fopen(directo,"a");
	fprintf(archivo,"%s\n",nombre);
    static long     clktck = 0;
	
    if (clktck == 0)    
        clktck = sysconf(_SC_CLK_TCK);
        
     fprintf(archivo,"real  %.3fs\n", real / (double) clktck);
     fprintf(archivo,"user  %.3fs\n", (tmsend->tms_cutime - tmsstart->tms_utime) / (double) clktck);
     fprintf(archivo,"sys   %.3fs\n", (tmsend->tms_cstime - tmsstart->tms_stime) / (double) clktck);
    fprintf(archivo,"\n"); 
    fclose(archivo); 
}

char** Analizar(char* ja,char* cosa){
		char** direc;
		direc=malloc(40);
		int i;
		for (i = 0; i <40 ; i++)
				direc[i]=malloc(40);

		char *comse;
		int cantdirec = 0;
		comse = strtok(ja, cosa);
		while(comse != NULL){
			direc[cantdirec] = comse;
			comse = strtok(NULL, cosa);
			cantdirec++;
		}

		direc[cantdirec] = NULL;
		
	return direc;
}


char *borrarrut(char *ruti,char *rutam){
	int borrar=1,i;
	for (i = 0; i < strlen(ruti) && borrar==1; i++)
						if (rutam[i]!=ruti[i])
							borrar=0;
					if(borrar)
					{
						memset(rutam,'\0',strlen(rutam));
						char *aux;
						aux=getenv("PWD");
						int cont=0;
						for (i = 0; i < strlen(aux); i++)
							if (aux[i]!=ruti[i]){
								rutam[cont]=aux[i];
								cont++;
							}
					}
	return rutam;
	}

void mostrar(int sig ){
	int pid;
	pid=fork();
	if(!pid){
		k=0;
		int i,j;
		if(conta==10){
			conta=0;
			conta2=9;
		}
		x=conta;
		if(sig==2)
			printf("\n");
		if(conta==0){
			for(i=0;i<hist;i++){
				printf("%d ",k);
				for(j=0;j<500;j++){
				printf("%c",history[j][i]);
				}
			k++;
			printf("\n");
			}
		}
		else{
			conta2=conta-1;
			while(x!=conta2){
				printf("%d ",k);
				for(j=0;j<500;j++){
				printf("%c",history[j][x]);
				}
			x++;
			if(x==10){
				x=0;
				conta2++;
			}
			k++;
			printf("\n");
			}
		}
		exit(0);
	}
	else
		wait(pid);
}

char *LeerOrden(char *cadena){
	gets(cadena);
	return cadena;
}

void *My_Shell(){
		char cadena[500]; //variable que contendra las ordenes de los usuarios
		char *aux,*Time_Name;
		char rutaaux[500],rutam[500],rutadspn[500],ruti[500]; //variables que contienen las rutas
		char **direc;
		char hostname[HOST_NAME_MAX+1];
		memset(rutadspn,'\0',500);
		memset(rutaaux,'\0',500);
		memset(rutam,'\0',500);
		memset(ruti,'\0',500);
		gethostname(hostname, sizeof(hostname));
		aux=getenv("PWD");
		int i,j,pid,y=0,num1,valido;
		for (i = 0; i < strlen(aux); i++)
			  rutaaux[i]=aux[i];
		
		strcpy(ruti,"/home/");
		strcat(ruti,getenv("USER"));
		strcpy(rutam,aux);

		char *Direc_Archi;
		Direc_Archi=(char*)malloc(1024*sizeof(char));
		strcpy(Direc_Archi,rutaaux);
		strcat(Direc_Archi,"/");
		strcat(Direc_Archi,"time.txt");

		int pal=0;
		for (i = 0; i < strlen(ruti) && pal==0; i++)
			if (rutaaux[i]!=ruti[i])
				pal=1;
		int cont=0;
		if (!pal)
			memset(rutam,'\0',500);
		for (i=i; i<strlen(rutaaux) && pal==0; i++,cont++)
			rutam[cont]=rutaaux[i];	

	while (1)
    {
		int redirecMa=0,redirecMe=0,redirecMaDo=0,redirecMeDo=0,posi_dat=0,time=0;
		signal (SIGINT,mostrar);
		char *comando=getenv("PATH");
		char *ja=malloc(strlen(comando)*sizeof(char));
		
		strcpy(ja,comando);
		direc=Analizar(ja,":");
			
		struct tms tmsstart; struct tms tmsend;
	    clock_t start, end;
			
		int tamruta=strlen(aux)-1;
		//printf("LA RUTAM %s\nAUX %s\nrutaaux %s\nruti %s\ndospuntos %s\n",rutam,aux,rutaaux,ruti,rutadspn);
		if(fl2==0){
		if (!strcmp(aux,ruti) ? printf("%s@%s:~$ ",getenv("USER"),hostname),mos=0 : mos==0?printf("%s@%s:~%s$ ",getenv("USER"),hostname,rutam):printf("%s@%s:%s$ ",getenv("USER"),hostname,rutam)){}
		
			strcpy(cadena,LeerOrden(cadena));//funcion para leer la cadena
		}
		char *Time_Name=malloc(strlen(cadena)*sizeof(char));
		fl2=0;
		if(strlen(cadena)>=1){
			int espacios=0,CantCarac=strlen(cadena),pasa=1;
			
		if(cadena[0]!=114){
			for(i=0;i<CantCarac;i++){
				history[i][z]=cadena[i];
			}
			for(i=CantCarac;i<500;i++)
				history[i][z]=(int)NULL;
			if(fl==1)
				conta++;
			z++;
			if(hist!=10)
			hist++;
			if(z==10){
				z=0;
				fl=1;
			}
			}
			for (i = 0;cadena[i]!='\0'; i++)
				if (cadena[i]==32)
					espacios++;
			espacios++;
			//veo la cantidad de espacios que posee la orden para saber la cantidad de instrucciones		
			char* entrada[espacios+3];
			for (i = 0; i < espacios+3; i++)
			  entrada[i]=(char*)malloc(60* sizeof(char));
			  //voy asignando los espacios para almacenar los datos de la orden e inicializo en null
			
			int cad=0;
			j=0;
			for (i=0;i<=CantCarac;i++){ //recorro toda la orden para separarla
				if (cadena[i]==32 ||cadena[i]=='\0')
				{
					cad=0; //si llego a un espacio o al final es que termina una palabra y reinicio
					if(time){
						strcat(Time_Name,entrada[j]);
						strcat(Time_Name," ");
						}
					if( !(strcmp(entrada[j],">")) ){
						redirecMa++;
						posi_dat=j;}
				    else if (!(strcmp(entrada[j],">>"))){
						redirecMaDo++;
						posi_dat=j;}
					else if( (!strcmp(entrada[j],"<") )){
						redirecMe++;
						posi_dat=j;}
					else if (!(strcmp(entrada[j],"<<"))){
						redirecMeDo++;
						posi_dat=j;}
					else if(!(strcmp(entrada[j],"time"))){
						time++;
						espacios--;
						entrada[j][0]='\0';
						entrada[j][1]='\0';
						entrada[j][2]='\0';
						entrada[j][3]='\0';
						}
					else 
						j++;
				}
				else
				{
					entrada[j][cad]=cadena[i]; //almaceno caracter por caracter de la orden
					cad++;
				}}
			int thre=0;
			
			if((!strcmp(entrada[0],"r"))){
				fl2=1;
				if(!strcmp(entrada[1],"\0")){
					if(conta==0){
						if(z>0)
							y=z-1;
							
						else
							y=9;
					}
					else{  
						if(conta==1)
							y=0;
						else
							y=conta;
					}
				}
				else{	
					num1=atoi(entrada[1]);
					if(conta==0)
						y=num1;
					else{
						y=conta+num1;
						if(y>9){
							y=y-10;
						}
					}
				}
				for(i=0;i<500;i++){
					cadena[i]=history[i][y];
						//printf("%c",cadena[i]);
				}//printf("\n");
			}

			if(!strcmp(entrada[0],"nshell")){
				strcpy(rutadspn,aux);
				thre=1;
				pthread_t hilo;
				int hili;
				hili=pthread_create(&hilo,NULL,My_Shell,NULL);
				if (hili)
					printf("No se pudo crear el Nshell\n");
				pthread_join(hilo,NULL);
				strcpy(aux,rutadspn);
				}
			if(!strcmp(entrada[0],"exit")){ // si el usuario cooloco exit se termina la ejecucion
				pthread_exit(0);
				break;}
			if(!strcmp(entrada[0],"history"))
				mostrar(1);
			else if((!strcmp(entrada[0],"cd"))) // si la instruccion empieza con cd
			{
				pasa=0; // vuelvo pasa=0 para usarlo como bandera de que no necesitare utilizar excevp ni fork
				if(  (!strcmp(entrada[1],"\0") || !strcmp(entrada[1],"--")||!strcmp(entrada[1],"~") )&& strcmp(aux,ruti) ) 
					{
						start=times(&tmsstart);
						//verifico si son espacio o .. en caso de que se quiera devolver al directorio anterior
						strcpy(aux,ruti);
						strcpy(rutam,ruti);
						mos=0;
						end=times(&tmsend);
					}
				else if( !strcmp(entrada[1],"..")  && strcmp(aux,"/") )
				{
					start=times(&tmsstart);
						for(j=tamruta;aux[j]!='/';j--)
							aux[j]='\0'; //quito el directorio anterior
						aux[j]='\0';
						if (aux[0]=='\0')
							aux[0]='/';
							strcpy(aux,aux);
						strcpy(rutam,aux);
						for (i = 0; i < strlen(ruti) && mos==0; i++)
							if (aux[i]!=ruti[i])
								mos=1;
					strcpy(rutam,borrarrut(ruti,rutam));
					end=times(&tmsend);
				}
				else if(entrada[1][0]=='/')
				{
					start=times(&tmsstart);
					if(chdir(entrada[1]))
						printf("bash: cd: %s: No existe el fichero o directorio\n",entrada[1]);
					else
					{
						strcpy(aux,entrada[1]);
						strcpy(rutam,aux);
						strcpy(rutam,borrarrut(ruti,rutam));
					}
					end=times(&tmsend);
				}
				else if( !(!strcmp(entrada[1],"\0") ^ !strcmp(entrada[1],"..") ) ){
					start=times(&tmsstart);
						if (aux[0]=='/' && aux[1]=='\0')
								aux[0]='\0';
						strcat(aux,"/");
						strcat(aux,entrada[1]);
						strcpy(rutam,aux);
						valido=1;

						if(chdir(aux))
						{
							printf("bash: cd: %s: No existe el fichero o directorio\n",entrada[1]);
							for(j=strlen(aux);aux[j]!='/';j--)
								aux[j]='\0';
							aux[j]='\0';
							for(j=strlen(rutam);rutam[j]!='/';j--)
								rutam[j]='\0';
							rutam[j]='\0';
							if(aux[0]=='\0'? aux[0]='/', rutam[0]='/':j);
							valido=0;
						}
						strcpy(rutam,borrarrut(ruti,rutam));
						end=times(&tmsend);
				}
				if (time)
						pr_times(end-start, &tmsstart, &tmsend,Time_Name,Direc_Archi);
			}
			if ( ((!strcmp(entrada[0],"ls")) && (!strcmp(entrada[1],"\0"))) ||  ((!strcmp(entrada[0],"ls")) && (entrada[1][0]=='-') && (!strcmp(entrada[2],"\0"))))
				strcpy(entrada[espacios++],getenv("PWD"));
			if(!strcmp(entrada[0],"pwd") ){
				printf("%s\n",getenv("PWD"));}
			char ruta2[500];
			if (strcmp(entrada[0],"cd") && strcmp(entrada[0],"pwd") && strcmp(entrada[0],"r")&&strcmp(entrada[0],"history") && thre==0){
				int cn=0,valido=0;
				if(entrada[0][0]=='.' && entrada[0][1]=='/')
				{
					for(i=1;entrada[0][i]!='\0';i++)
						entrada[0][i-1]=entrada[0][i];
					entrada[0][i-1]='\0';
					strcpy(ruta2,aux);
					strcat(ruta2,entrada[0]);
					if(access(ruta2,F_OK)==0)
						valido=1;
				}
				else if(entrada[0][0]=='/'){
					strcpy(ruta2,entrada[0]);
					valido=1;}
				else {
					for (cn = 0; direc[cn]!='\0' && valido==0; cn++)
					{
						memset(ruta2,'\0',500);
						strcat(ruta2,direc[cn]);
						strcat(ruta2,"/");
						strcat(ruta2,entrada[0]);
						if(access(ruta2,F_OK)==0)
							valido=1;
					}}
				int pos=espacios;
				if(!valido)
					printf("comando no valido\n");
				else{
					if (!strcmp(entrada[0],"mkdir") || !strcmp(entrada[0],"rmdir") )
						{
							char x[500];
							strcpy(x,aux);
							strcat(x,"/");
							strcat(x,entrada[1]);
							entrada[1]=x;
						}
					else if(!strcmp(entrada[0],"gcc") || !strcmp(entrada[0],"g++")){
						for(i=0;i<espacios;i++){
							if(strlen(entrada[i])>=3)
							{
									if(entrada[i][strlen(entrada[i])-2]=='.')
									{
											char x[500];
											strcpy(x,aux);
											strcat(x,"/");
											strcat(x,entrada[i]);
											entrada[i]=x;
									}
							}
							
							}
						}
					if(pasa)
					{
					 if (redirecMaDo){
						 int archi=0;
						 if (entrada[posi_dat][0]=='/')
							if (access(entrada[posi_dat],F_OK))
									archi=1;
						if (!archi){
							int f = open(entrada[posi_dat], O_APPEND|O_RDWR|O_CREAT, 0666);
							int out=dup(f);					 
							 for (i=posi_dat+1;i<espacios+3;i++)
								entrada[i]='\0';
								if(f==-1)
									perror("open()");
								dup2(f, 1);
								entrada[posi_dat]=(char*)0;
								pid=fork();
								if(!pid)
									execv(ruta2,entrada);
								close(out);
								dup2(0, 1);
    							wait();}
					}
					 else if(redirecMa){
						 int archi=0;
						 if (entrada[posi_dat][0]=='/')
							if (access(entrada[posi_dat],F_OK))
									archi=1;
						if (!archi){
							int f = open(entrada[posi_dat], O_RDWR|O_CREAT, 0666);
							int out=dup(f);					 
							 for (i=posi_dat+1;i<espacios+3;i++)
								entrada[i]='\0';
								if(f==-1)
									perror("open()");
								dup2(f, 1);
								entrada[posi_dat]=(char*)0;
								pid=fork();
								if(!pid)
									execv(ruta2,entrada);
								close(out);
								dup2(0, 1);
    							wait();}
						 }
					 else if (redirecMe){
						 int archi=0;
						 if (entrada[posi_dat][0]=='/')
							if (access(entrada[posi_dat],F_OK))
									archi=1;
						if (!archi){
							int f = open(entrada[posi_dat], O_RDWR|O_CREAT, 0666);
							int out=dup(f);					 
							 for (i=posi_dat+1;i<espacios+3;i++)
								entrada[i]='\0';
								if(f==-1)
									perror("open()");
								dup2(f, 0);
								entrada[posi_dat]=(char*)0;
								pid=fork();
								if(!pid)
									execv(ruta2,entrada);
								close(out);
								dup2(1, 0);
    							wait();}
						 }
					 else if (redirecMeDo){
						 FILE *archivo; 
						 archivo= fopen("redirec.txt","a");
						 char pedi[256];
						 printf("> ");
						 gets(pedi);
						 while(strcmp(entrada[posi_dat],pedi)!=0)
						 {
								printf("> ");
								fprintf(archivo,"%s\n",pedi);
								gets(pedi);
						 }
						fclose(archivo); 
						int f = open("redirec.txt", O_RDWR|O_CREAT, 0666);
						int out=dup(f);
						for (i=posi_dat+1;i<espacios+3;i++)
								entrada[i]='\0';
						dup2(f, 0);
						entrada[posi_dat]=(char*)0;
						pid=fork();
						if(!pid)
							execv(ruta2,entrada);
						close(out);
						unlink("redirec.txt");
						dup2(1, 0);
						wait();
						 }
					 else
					 {
						entrada[pos++]=(char*)0;
						start=times(&tmsstart);

						pid=fork();
						if(!pid)
							execv(ruta2,entrada);
						wait();
						end=times(&tmsend);
					  }
					  
					if (time)
						pr_times(end-start, &tmsstart, &tmsend,Time_Name,Direc_Archi);
					}
					if(fl2==0){
					memset(cadena,'\0',500); //reseteo cadena y espacios para que vuelvan a ser llenados desde 0
					}
					memset(entrada,'\0',espacios+3);
						}
					}
				}
			}
	return NULL;
	}

int main(){
		My_Shell();
return 0;
}
