#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include "main.h"

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

void putStatInFile(struct main_data *data, char * filename)
{
    FILE * fp;
    struct operation op1;
    struct operation *op2 = &op1;
    fp = fopen(filename, "a");

    if (fp == NULL)
    {
        perror("The program wasn't able to open the selected file\n");
        return;
    }
    fprintf(fp, "Process Statistics:\n");
    for (int i = 0; i < data->n_clients; i++)
    {
        fprintf(fp, "       Client %d received %d requests! \n", op2->client, data->client_stats[i]);
    }
    for (int i = 0; i < data->n_proxies; i++)
    {
        fprintf(fp, "       Proxy %d forwarded %d requests! \n", op2->proxy, data->proxy_stats[i]);
    }
    for (int i = 0; i < data->n_servers; i++)
    {
        fprintf(fp, "       Server %d answered %d requests! \n", op2->server, data->server_stats[i]);
    }

    fprintf(fp, "\nOperation Statistics:\n");
    struct operation *op;
    int op_counter = 0;
    time_t relogio = time((time_t *)NULL);
    struct timespec milissegundos;
    clock_gettime(CLOCK_REALTIME, &milissegundos);

    if (data->max_ops > op_counter)
    {
        op = (struct operation *)malloc(sizeof(struct operation));
        if (op != NULL)
        {
            while (data->max_ops > op_counter)
            {
                op->id = op_counter;
                fprintf(fp, "\nOP: %d\n", data->results[op_counter].id);
                fprintf(fp, "Status: %c\n", data->results[op_counter].status);
                fprintf(fp, "Client_id: %d\n", data->results[op_counter].client);
                fprintf(fp, "Proxy_id: %d\n", data->results[op_counter].proxy);
                fprintf(fp, "Server_id: %d\n", data->results[op_counter].server);
                fprintf(fp, "Created: %d-%d-%d %d:%d:%d.%.3ld\n", (localtime(&relogio)->tm_year) + 1900, (localtime(&relogio)->tm_mon) + 1, localtime(&relogio)->tm_mday, localtime(&relogio)->tm_hour, localtime(&relogio)->tm_sec, milissegundos.tv_nsec % 1000);
                fprintf(fp, "Client_time: %d-%d-%d %d:%d:%d.%.3ld\n", (localtime(&relogio)->tm_year) + 1900, (localtime(&relogio)->tm_mon) + 1, localtime(&relogio)->tm_mday, localtime(&relogio)->tm_hour, localtime(&relogio)->tm_sec, milissegundos.tv_nsec % 1000);
                fprintf(fp, "Proxy_time: %d-%d-%d %d:%d:%d.%.3ld\n", (localtime(&relogio)->tm_year) + 1900, (localtime(&relogio)->tm_mon) + 1, localtime(&relogio)->tm_mday, localtime(&relogio)->tm_hour, localtime(&relogio)->tm_sec, milissegundos.tv_nsec % 1000);
                fprintf(fp, "Server_time: %d-%d-%d %d:%d:%d.%.3ld\n", (localtime(&relogio)->tm_year) + 1900, (localtime(&relogio)->tm_mon) + 1, localtime(&relogio)->tm_mday, localtime(&relogio)->tm_hour, localtime(&relogio)->tm_sec, milissegundos.tv_nsec % 1000);
                fprintf(fp, "Ended: %d-%d-%d %d:%d:%d.%.3ld\n", (localtime(&relogio)->tm_year) + 1900, (localtime(&relogio)->tm_mon) + 1, localtime(&relogio)->tm_mday, localtime(&relogio)->tm_hour, localtime(&relogio)->tm_sec, milissegundos.tv_nsec % 1000);
                fprintf(fp, "Total Time(us): 0\n");
                (op_counter)++;
            }
        }
        free(op);
    }
    fclose(fp);   
}