#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include "main.h"
#include "memory.h"
#include <time.h>

// Tiago Rodrigues - a22004242
// Goncalo Pedroso - a22004247

void sinal_horario()
{
    clock_t start_t, end_t;
    struct operation op1;
    struct operation *op2 = &op1;
    printf("op: %d status: %c start: %ld client: %d client_time: %d proxy: %d proxy_time: %d server: %d server_time: %d end: %ld\n", op2->id, op2->status, start_t, op2->client, op2->client_time, op2->proxy, op2->proxy_time, op2->server, op2->server_time, end_t);
    signal(SIGALRM, sinal_horario);
}