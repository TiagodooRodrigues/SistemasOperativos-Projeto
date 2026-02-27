
#ifndef SOSIGNAL_H_GUARD
#define SOSGINAL_H_GUARD

#include "memory.h"
#include "main.h"

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

void controlC();

void getControlC(struct main_data *data, struct communication_buffers *buffers, struct semaphores *sems);

#endif




