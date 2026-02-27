/* Função que cria um novo semáforo com nome name e valor inicial igual a
* value. Pode concatenar o resultado da função getuid() a name, para tornar
* o nome único para o processo.
*/
#include "main.h"
#include <fcntl.h>
#include <unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include <string.h>

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

sem_t * semaphore_create(char* name, int value)
{
    uid_t valueid = getuid();
    char id[200];
    sprintf(id, "%s%d", name,valueid);

    sem_t *semaphore = sem_open(id, O_CREAT, 0xFFFFFFFF, value);
    if (semaphore == SEM_FAILED){
        perror("full");
        return NULL;
    }
    return semaphore;
}

/* Função que destroi o semáforo passado em argumento.
*/
void semaphore_destroy(char* name, sem_t* semaphore)
{

    if (sem_close(semaphore) == -1) {
        perror("sem_close");
    }
    uid_t valueid = getuid();
    char id[200];
    sprintf(id, "%s%d", name,valueid);


    if (sem_unlink(id) == -1) {
        perror("unlink");
    }
}

/* Função que inicia o processo de produzir, fazendo sem_wait nos semáforos
* corretos da estrutura passada em argumento.
*/
void produce_begin(struct prodcons* pc)
{
    if(sem_wait(pc->empty) == -1){
        perror("sem wait");
        exit(1);
    }
    if(sem_wait(pc->mutex) == -1){
        perror("sem wait");
        exit(1);
}
}

/* Função que termina o processo de produzir, fazendo sem_post nos semáforos
* corretos da estrutura passada em argumento.
*/
void produce_end(struct prodcons* pc)
{
    if(sem_post(pc->mutex) == -1){
        perror("sem post");
        exit(1);
    }
    if(sem_post(pc->full) == -1){
        perror("sem post");
        exit(1);
    }
}

/* Função que inicia o processo de consumir, fazendo sem_wait nos semáforos
* corretos da estrutura passada em argumento.
*/
void consume_begin(struct prodcons* pc)
{
    if(sem_wait(pc->full) == -1){
        perror("sem wait");
        exit(1);
    }
    if(sem_wait(pc->mutex) == -1){
        perror("sem wait");
        exit(1);
}
}

/* Função que termina o processo de consumir, fazendo sem_post nos semáforos
* corretos da estrutura passada em argumento.
*/
void consume_end(struct prodcons* pc)
{
    if(sem_post(pc->mutex) == -1){
        perror("sem post");
        exit(1);
    }
    if(sem_post(pc->empty) == -1){
        perror("sem post");
        exit(1);
    }
}

/* Função que faz wait a um semáforo.
*/
void semaphore_mutex_lock(sem_t* sem)
{
    if (sem_wait(sem) == -1) {
        perror("sem wait");
    }
}

/* Função que faz post a um semáforo.
*/
void semaphore_mutex_unlock(sem_t* sem)
{
    if (sem_post(sem) == -1) {
        perror("sem post");
    }
}

