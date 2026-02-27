#include <stdio.h>
#include <signal.h>
#include "sosignal.h"
#include "main.h"
#include "memory.h"
#include <stdlib.h>

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

struct main_data* g_data;
struct communication_buffers* g_buffers;
struct semaphores* g_sems;


void controlC()
{
    stop_execution(g_data, g_buffers, g_sems);
    exit(0);
}

void getControlC( struct main_data *data, struct communication_buffers *buffers, struct semaphores *sems)
{
    g_data = data;
    g_buffers = buffers;
    g_sems = sems;
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = controlC;
    sa.sa_flags = 0;
    
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("main:");
        exit(-1);
    }

}