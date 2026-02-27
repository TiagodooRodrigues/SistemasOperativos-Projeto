#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"
#include "memory-private.h"
#include "memory.h"
#include "process.h"
#include "proxy.h"
#include "process.h"
#include "server.h"
#include "client.h"
#include "sotime.h"
#include "sosignal.h"
#include "synchronization.h"
#include "configuration.h"
#include "log.h"
#include "soalarm.h"
#include <signal.h>
#include <sys/time.h>
#include "stats.h"
//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

#define MAX_LENGTH 128
#define MAX_LINE 1024

struct main_data* data;
struct communication_buffers* buffers;


void main_args(int argc, char *argv[], struct main_data *data)
{
    if(argc != 2)
    {
        printf("To run the program, you need to select a file.\n");
        exit(-1); 
    }
    fileGoodArguments(argv[1], data);
}

/* Função que reserva a memória dinâmica necessária para a execução
* do socps, nomeadamente para os arrays *_pids e *_stats da estrutura 
* main_data. Para tal, pode ser usada a função create_dynamic_memory.
*/
void create_dynamic_memory_buffers(struct main_data* data)
{
    data->client_pids = create_dynamic_memory(data->n_clients);
    data->server_pids = create_dynamic_memory(data->n_servers); 
    data->proxy_pids = create_dynamic_memory(data->n_proxies);

    data->client_stats = create_dynamic_memory(data->n_clients);
    data->server_stats = create_dynamic_memory(data->n_servers);
    data->proxy_stats = create_dynamic_memory(data->n_proxies);

    data->log_filename = create_dynamic_memory(sizeof(char) * 40);
}

/* Função que reserva a memória partilhada necessária para a execução do
* socps. É necessário reservar memória partilhada para todos os buffers da
* estrutura communication_buffers, incluindo os buffers em si e respetivos
* pointers, assim como para o array data->results e variável data->terminate.
* Para tal, pode ser usada a função create_shared_memory.
*/
void create_shared_memory_buffers(struct main_data* data, struct communication_buffers* buffers)
{
    data->results = create_shared_memory(STR_SHM_RESULTS, data->buffers_size);
    data->terminate = create_shared_memory(STR_SHM_TERMINATE, data->buffers_size);
    buffers->cli_prx->buffer = create_shared_memory(STR_SHM_CLI_PRX_BUFFER,sizeof(struct operation) * data->buffers_size);
    buffers->main_cli->buffer = create_shared_memory(STR_SHM_MAIN_CLI_BUFFER, sizeof(struct operation) * data->buffers_size);
    buffers->main_cli->ptr = create_shared_memory(STR_SHM_MAIN_CLI_PTR, sizeof(struct operation) * data->buffers_size);
    buffers->prx_srv->buffer = create_shared_memory(STR_SHM_PRX_SRV_BUFFER, sizeof(struct operation) * data->buffers_size);
    buffers->prx_srv->ptr = create_shared_memory(STR_SHM_PRX_SRV_PTR, sizeof(struct operation) * data->buffers_size);
    buffers->srv_cli->buffer = create_shared_memory(STR_SHM_SRV_CLI_BUFFER, sizeof(struct operation) * data->buffers_size);
}

/* Função que inicializa os semáforos da estrutura semaphores. Semáforos
* *_full devem ser inicializados com valor 0, semáforos *_empty com valor
* igual ao tamanho dos buffers de memória partilhada, e os *_mutex com valor
* igual a 1. Para tal pode ser usada a função semaphore_create.
*/
void create_semaphores(struct main_data* data, struct semaphores* sems)
{
    sems->main_cli->full = semaphore_create(STR_SEM_MAIN_CLI_FULL, 0);
    sems->cli_prx->full = semaphore_create(STR_SEM_CLI_PRX_FULL, 0);
    sems->prx_srv->full = semaphore_create(STR_SEM_PRX_SRV_FULL, 0);
    sems->srv_cli->full = semaphore_create(STR_SEM_SRV_CLI_FULL, 0);

    sems->main_cli->empty = semaphore_create(STR_SEM_MAIN_CLI_EMPTY, data->buffers_size);
    sems->cli_prx->empty = semaphore_create(STR_SEM_CLI_PRX_EMPTY, data->buffers_size);
    sems->prx_srv->empty = semaphore_create(STR_SEM_PRX_SRV_EMPTY, data->buffers_size);
    sems->srv_cli->empty = semaphore_create(STR_SEM_SRV_CLI_EMPTY, data->buffers_size);

    sems->main_cli->mutex = semaphore_create(STR_SEM_MAIN_CLI_MUTEX, 1);
    sems->cli_prx->mutex = semaphore_create(STR_SEM_CLI_PRX_MUTEX, 1);
    sems->prx_srv->mutex = semaphore_create(STR_SEM_PRX_SRV_MUTEX, 1);
    sems->srv_cli->mutex = semaphore_create(STR_SEM_SRV_CLI_MUTEX, 1);
    sems->results_mutex = semaphore_create(STR_SEM_RESULTS_MUTEX, 1);
}

/* Função que inicia os processos dos clientes, proxies e
* servidores. Para tal, pode usar a função launch_process,
* guardando os pids resultantes nos arrays respetivos
* da estrutura data.
*/
void launch_processes(struct communication_buffers* buffers, struct main_data* data, struct semaphores *sems)
{
    int i;
    for (i = 0; i < data->n_clients; i++)
    {
        data->client_pids[i] = launch_process(i, 0, buffers, data, sems);
    }

    for (i = 0; i < data->n_proxies; i++)
    {
        data->proxy_pids[i] = launch_process(i, 1, buffers, data, sems);
    }
    
    for (i = 0; i < data->n_servers; i++)
    {
        data->server_pids[i] = launch_process(i, 2, buffers, data, sems);
    }
    
    
}

/* Função que faz interação do utilizador, podendo receber 4 comandos:
* op - cria uma nova operação, através da função create_request
* read - verifica o estado de uma operação através da função read_answer
* stop - termina o execução do socps através da função stop_execution
* help - imprime informação sobre os comandos disponiveis
*/

void user_interaction(struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems)
{  
    bool factor = true;
    char option_read[MAX_LENGTH];
    int op_counter = 0;
    getControlC(data, buffers, sems);
    while(factor)
    {
        printf("Available commands\n"
         "          op - creates a new request\n"
         "          read x - attempts to read the request x\n"
         "          stop - stops the execution of this program.\n"
         "          help - prints these instructions.\n");
        printf("Introduzir comando: \n");
        scanf("%s", option_read);
        if (strcmp(option_read, "op") == 0)
        {
            putStringInFile(option_read, &data->log_filename);
            create_request(&op_counter, buffers, data, sems);
        }
        else if (strcmp(option_read, "read") == 0)
        {
            putStringInFile(option_read, &data->log_filename);
            read_answer(data, sems);
        }
        else if (strcmp(option_read, "stop") == 0)
        {
            putStringInFile(option_read, &data->log_filename);
            putStatInFile(data, &data->stats_filename);
            stop_execution(data, buffers, sems);
        }
        else if (strcmp(option_read, "help") == 0)
        {
            putStringInFile(option_read, &data->log_filename);
            printf("Available commands\n"
         "          op - creates a new request\n"
         "          read x - attempts to read the request x\n"
         "          stop - stops the execution of this program.\n"
         "          help - prints these instructions.\n");
        }
        else
        {
            putStringInFile(option_read, &data->log_filename); 
            printf("Command not recognized. Please try a new one. If needed type 'help'.\n");
        }
    }
}

/* Se o limite de operações ainda não tiver sido atingido, cria uma nova
* operação identificada pelo valor atual de op_counter, escrevendo a mesma
* no buffer de memória partilhada entre main e clientes. Imprime o id da
* operação e incrementa o contador de operações op_counter.
*/
void create_request(int* op_counter, struct communication_buffers* buffers, struct main_data* data,
                    struct semaphores *sems)
{
    struct operation* op;
    if (data->max_ops > *op_counter)
    {
        op = (struct operation*) malloc(sizeof (struct operation));
        if (op != NULL)
        {
            saveInitOP(op);
            op->id = *op_counter;
            produce_begin(sems->main_cli);
            write_rnd_access_buffer(buffers->main_cli, data->buffers_size, op);
            produce_end(sems->main_cli);
            printf("Operation %d created!\n", op->id);
            (*op_counter)++;
        }
        free(op);
    }
    else
    {
        printf("Max number of operations reached.\n");
    }
}

/* Função que lê um id de operação do utilizador e verifica se a mesma
* é valida e se já foi respondida por um servidor. Em caso afirmativo,
* imprime informação da mesma, nomeadamente o seu estado, e os ids do 
* cliente, proxy e servidor que a processaram.
*/
void read_answer(struct main_data* data, struct semaphores *sems)
{
    char msg[data->max_ops];
    int number;
    scanf("%s", msg);
    char input[12];
    sprintf(input,"read %s", msg);
    number = atoi(msg);
    if (number < 0)
    {
        printf("Invalid Operation ID. Try another Operation ID. \n");
    }
    else 
    {
        if((data->results[number].id == 'S')){
            printf("Op %d with status S was received by the client %d, forwarded by the proxy %d, and treated by the server %d! \n", 
            number, (data->results + number)->client, (data->results + number)->proxy, (data->results + number)->server);

        } else {
            printf("Op %d not available yet! \n", number);        
        }
    }
}



/* Função que espera que todos os processos previamente iniciados terminem,
* incluindo clientes, proxies e servidores. Para tal, pode usar a função 
* wait_process do process.h.
*/
void wait_processes(struct main_data* data)
{
    int i;
    for(i = 0; i < data->n_clients; i++){
        data->client_stats[i] = wait_process(data->client_pids[i]);
    }

    for(i = 0; i < data->n_proxies; i++){
        data->proxy_stats[i] = wait_process(data->proxy_pids[i]);
    }

    for(i = 0; i < data->n_servers; i++){
        data->server_stats[i] = wait_process(data->server_pids[i]);
    }
}

/* Função que acorda todos os processos adormecidos em semáforos, para que
* estes percebam que foi dada ordem de terminação do programa. Para tal,
* pode ser usada a função produce_end sobre todos os conjuntos de semáforos
* onde possam estar processos adormecidos e um número de vezes igual ao 
* máximo de processos que possam lá estar.
*/

void wakeup_processes(struct main_data* data, struct semaphores* sems)
{
    for(int i = 0; i < data->max_ops; i++)
    {
        produce_end(sems->cli_prx);
    }
    for(int i = 0; i < data->max_ops; i++)
    {
        produce_end(sems->prx_srv);
    }
    for(int i = 0; i < data->max_ops; i++)
    {
        produce_end(sems->srv_cli);
    }
    for(int i = 0; i < data->max_ops; i++)
    {
        produce_end(sems->main_cli);
    }
}



/* Função que imprime as estatisticas finais do socps, nomeadamente quantas
* operações foram processadas por cada cliente, proxy e servidor.
*/
void write_statistics(struct main_data* data)
{
    printf("\nTerminating scops! Printing Statistics: \n");

    for(int i = 0; i < data->n_clients; i++)
    {
        printf("Client %d received %d requests! \n", i, data->client_stats[i]);
    }

    for(int i = 0; i < data->n_proxies; i++)
    {
        printf("Proxy %d forwarded %d requests! \n", i,data->proxy_stats[i]);
    }
    
    for(int i = 0; i < data->n_servers; i++)
    {
        printf("Server %d answered %d requests! \n", i, data->server_stats[i]);
    }   
}

/* Função que liberta todos os buffers de memória dinâmica previamente
* reservados na estrutura data.
*/
void destroy_dynamic_memory_buffers(struct main_data* data)
{
    destroy_dynamic_memory(data->client_pids);
    destroy_dynamic_memory(data->proxy_pids);
    destroy_dynamic_memory(data->server_pids);
    destroy_dynamic_memory(data->client_stats);
    destroy_dynamic_memory(data->proxy_stats);
    destroy_dynamic_memory(data->server_stats); 
    destroy_dynamic_memory(data->log_filename);
}


/* Função que liberta todos os buffers de memória partilhada previamente
* reservados nas estruturas data e buffers.
*/
void destroy_shared_memory_buffers(struct main_data* data, struct communication_buffers* buffers)
{
    destroy_shared_memory(STR_SHM_RESULTS, data->results, data->buffers_size);
    destroy_shared_memory(STR_SHM_TERMINATE, data->terminate, data->buffers_size);
    
    
    destroy_shared_memory(STR_SHM_MAIN_CLI_PTR, buffers->main_cli->ptr, data->buffers_size);
    destroy_shared_memory(STR_SHM_PRX_SRV_PTR, buffers->prx_srv->ptr, data->buffers_size);

    destroy_shared_memory(STR_SHM_MAIN_CLI_BUFFER, buffers->main_cli->buffer, data->buffers_size);
    destroy_shared_memory(STR_SHM_PRX_SRV_BUFFER, buffers->prx_srv->buffer, data->buffers_size);
    destroy_shared_memory(STR_SHM_SRV_CLI_BUFFER, buffers->srv_cli->buffer, data->buffers_size);
    destroy_shared_memory(STR_SHM_CLI_PRX_BUFFER, buffers->cli_prx->buffer, data->buffers_size);


}

/* Função que liberta todos os semáforos da estrutura semaphores.
*/
void destroy_semaphores(struct semaphores* sems)
{
    semaphore_destroy(STR_SEM_MAIN_CLI_FULL, sems->main_cli->full);
    semaphore_destroy(STR_SEM_CLI_PRX_FULL, sems->cli_prx->full);
    semaphore_destroy(STR_SEM_PRX_SRV_FULL, sems->prx_srv->full);
    semaphore_destroy(STR_SEM_SRV_CLI_FULL, sems->srv_cli->full);

    semaphore_destroy(STR_SEM_MAIN_CLI_EMPTY, sems->main_cli->empty);
    semaphore_destroy(STR_SEM_CLI_PRX_EMPTY, sems->cli_prx->empty);
    semaphore_destroy(STR_SEM_PRX_SRV_EMPTY, sems->prx_srv->empty);
    semaphore_destroy(STR_SEM_SRV_CLI_EMPTY, sems->srv_cli->empty);

    semaphore_destroy(STR_SEM_MAIN_CLI_MUTEX, sems->main_cli->mutex);
    semaphore_destroy(STR_SEM_CLI_PRX_MUTEX, sems->cli_prx->mutex);
    semaphore_destroy(STR_SEM_PRX_SRV_MUTEX, sems->prx_srv->mutex);
    semaphore_destroy(STR_SEM_SRV_CLI_MUTEX, sems->srv_cli->mutex);
    semaphore_destroy(STR_SEM_RESULTS_MUTEX, sems->results_mutex);
}
/* Função que termina a execução do programa socps. Deve começar por 
* afetar a flag data->terminate com o valor 1. De seguida, e por esta
* ordem, deve acordar processos adormecidos, esperar que terminem a sua 
* execução, escrever as estatisticas finais do programa, e por fim libertar
* os semáforos e zonas de memória partilhada e dinâmica previamente 
*reservadas. Para tal, pode usar as outras funções auxiliares do main.h.
*/
void stop_execution(struct main_data* data, struct communication_buffers* buffers, struct semaphores *sems)
{

    *(data->terminate) = 1;
    wakeup_processes(data, sems);
    wait_processes(data);
    write_statistics(data);
    destroy_semaphores(sems);
    destroy_shared_memory_buffers(data,buffers);
    destroy_dynamic_memory_buffers(data);
    destroy_dynamic_memory(data);
    destroy_dynamic_memory(buffers->main_cli); 
    destroy_dynamic_memory(buffers->cli_prx); 
    destroy_dynamic_memory(buffers->prx_srv); 
    destroy_dynamic_memory(buffers->srv_cli);
    destroy_dynamic_memory(buffers);
    destroy_dynamic_memory(sems->main_cli);
    destroy_dynamic_memory(sems->cli_prx);
    destroy_dynamic_memory(sems->prx_srv);
    destroy_dynamic_memory(sems->srv_cli);
    destroy_dynamic_memory(sems);
}

int main(int argc, char *argv[])
{
    struct main_data * data = create_dynamic_memory(sizeof(struct main_data));
    struct communication_buffers* buffers = create_dynamic_memory(sizeof(struct communication_buffers));
    buffers->main_cli = create_dynamic_memory(sizeof(struct
    rnd_access_buffer));
    buffers->cli_prx = create_dynamic_memory(sizeof(struct
    circular_buffer));
    buffers->prx_srv = create_dynamic_memory(sizeof(struct
    rnd_access_buffer));
    buffers->srv_cli = create_dynamic_memory(sizeof(struct
    circular_buffer));
    struct semaphores* sems = create_dynamic_memory(sizeof(struct semaphores));
    struct itimerval val;
    sems->main_cli = create_dynamic_memory(sizeof(struct prodcons));
    sems->cli_prx = create_dynamic_memory(sizeof(struct prodcons));
    sems->prx_srv = create_dynamic_memory(sizeof(struct prodcons));
    sems->srv_cli = create_dynamic_memory(sizeof(struct prodcons));
    create_dynamic_memory_buffers(data);
    main_args(argc, argv, data);
    create_shared_memory_buffers(data, buffers);
    create_semaphores(data,sems);
    launch_processes(buffers, data, sems); 
    signal(SIGALRM, sinal_horario);
    val.it_interval.tv_sec = data->alarmTime;
    val.it_interval.tv_usec = 0;
    val.it_value.tv_sec = data->alarmTime;
    val.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &val, 0);
    user_interaction(buffers, data, sems);
}