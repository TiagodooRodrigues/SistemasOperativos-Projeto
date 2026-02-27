#include "memory.h"
#include "memory-private.h"
#include "memory-private.c"
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

void* create_dynamic_memory(int size)
{
    int *ptr;
    int i;
    ptr =  (int*) malloc(size * sizeof(int));
    for ( i = 0; i < size; i++)
    {
        ptr[i] = 0;
    }
    
    return ptr;
}

void destroy_dynamic_memory(void* ptr)
{
    free(ptr);
}

void* create_shared_memory(char* name, int size){
    int *ptr;  
    int ret;  
    int fd = shm_open(name, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);  
    if (fd == -1)
    {      
        perror(name);      
        exit(1);  
    } 
    
    ret = ftruncate(fd, size);  
    if (ret == -1)
    {      
        perror(name);      
        exit(1);  
    } 
    
    ptr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);  
    if (ptr == MAP_FAILED)
    {      
        perror(name);      
        exit(1);  
    }

    for (int i = 0; i <size ; ++i)
    {
        ptr[i] = 0;
    }

    return ptr;
    }
    

void destroy_shared_memory(char* name, void* ptr, int size)
{
    int ret;
    ret = munmap(ptr, size);  
    if (ret == -1)
    {    
        perror(name);      
        exit(1);  
    } 
    
    ret = shm_unlink(name);  
    if (ret == -1)
    {    
        perror(name);         
        exit(1);  
    } 
}   


void write_circular_buffer(struct circular_buffer* buffer, int buffer_size, struct operation* op)
{
        
    if(*(buffer->out) == buffer_size)
    {

        op->id = -1;

    } 
    else
    {

        while((*(buffer->in + 1) % buffer_size) == *(buffer->out));
        *(buffer->buffer + *(buffer->in)) = *op;
        *(buffer->in) = (*(buffer->in) + 1) % buffer_size;
    }
    
}

void read_circular_buffer(struct circular_buffer* buffer, int buffer_size, struct operation* op)
{

    if(*(buffer->out) == *buffer->in)
    {
        op->id = -1;
    } 
    else
    {
        while(buffer->in == buffer->out);
                    
        *op = *(buffer->buffer + *(buffer->out));

        *(buffer->out) = (*(buffer->out) + 1) % buffer_size;

    }
};

void read_rnd_access_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct operation* op){

    int n;

    for(n = 0; n < buffer_size; n++)
    {

        if(*(buffer->ptr) == 1){

            *op = *(buffer->buffer + n);

            *(buffer->ptr + n) = 0;

            break;
        }
    }
        op->id = -1;
};

void write_rnd_access_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct operation* op){

    int n;

    for(n = 0; n < buffer_size; n++)
    {

        if(*(buffer->ptr + n) == 0)
        {
            *(buffer->buffer + n) = *op;                              
            *(buffer->ptr + n) = 1;
            break;
        }
    }

};