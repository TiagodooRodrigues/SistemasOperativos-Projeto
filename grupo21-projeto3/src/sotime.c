#include "sotime.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

void saveInitOP(struct operation *op){
    clock_gettime(CLOCK_REALTIME, &(op->start_time));
}

void saveProcessClientTime(struct operation *op){
    clock_gettime(CLOCK_REALTIME, &(op->client_time));
}

void saveProcessProxyTime(struct operation *op){
    clock_gettime(CLOCK_REALTIME, &(op->proxy_time));
}

void saveProcessServerTime(struct operation *op){
    clock_gettime(CLOCK_REALTIME, &(op->server_time));
}

void saveEndOP(struct operation *op){
    clock_gettime(CLOCK_REALTIME, &(op->end_time));
}

void getRealTime(struct timespec *time)
{
    clock_gettime(CLOCK_REALTIME, time);
}

void getTimeFormatted(char * formatTime)
{
   time_t rawtime;
   struct tm *info;
   time( &rawtime );
   info = localtime( &rawtime );
   strftime(formatTime,1000,"%Y-%m-%d %X", info);
}