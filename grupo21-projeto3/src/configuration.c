
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "memory.h"
#include "main.h"

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

#define MAX_LINE 1024 

void fileGoodArguments(char *filename, struct main_data * data)
{
    FILE* fp;
    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        perror("Error trying to read the file. Please try again.\n");
        return;
    }
    
    char buffer[MAX_LINE];

    fgets(buffer, MAX_LINE, fp);
    data->max_ops = atoi(buffer);

    fgets(buffer, MAX_LINE, fp);
    data->buffers_size = atoi(buffer);

    fgets(buffer, MAX_LINE, fp);
    data->n_clients = atoi(buffer);

    fgets(buffer, MAX_LINE, fp);
    data->n_proxies = atoi(buffer);

    fgets(buffer, MAX_LINE, fp);
    data->n_servers = atoi(buffer);

    fgets(buffer, MAX_LINE, fp);
    strcpy(&data->log_filename, buffer);

    fgets(buffer, MAX_LINE, fp);
    data->alarmTime = atoi(buffer);

    fgets(buffer, MAX_LINE, fp);
    strcpy(&data->stats_filename, buffer);
    
    fclose(fp);
}