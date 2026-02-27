#ifndef SOTIME_H_GUARD
#define SOTIME_H_GUARD

#include "memory.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247


void saveInitOP(struct operation *op);

void saveProcessClientTime(struct operation *op);

void saveProcessProxyTime(struct operation *op);

void saveProcessServerTime(struct operation *op);

void saveEndOP(struct operation *op);

void getRealTime(struct timespec *time);

void getTimeFormatted(char * formatTime);

#endif