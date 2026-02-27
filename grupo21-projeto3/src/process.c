#include "process.h"
#include "server.h"
#include "proxy.h"
#include "client.h"
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247


/* Função que inicia um processo através da função fork do SO. O novo
* processo pode ser um cliente, proxy, ou servidor, consoante a variável
* process_code tem valor 0, 1, ou 2 respectivamente, e irá executar a função
* execute_* respetiva, fazendo exit do retorno. O processo pai devolve o pid
* do processo criado.
*/
int launch_process(int process_id, int process_code, struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems)
{

    pid_t pid = fork();
    if (pid == -1)
    {
        perror("Error launching the process\n");
        exit(1);
    } 
    
    if (pid == 0)
    {
        if (process_code == 0)
        {   
            exit(execute_client(process_id, buffers, data, sems));
        } 
        else if (process_code == 1)
        {
            exit(execute_proxy(process_id, buffers, data, sems));
        } 
        else if(process_code == 2)
        {
            exit(execute_server(process_id, buffers, data, sems));
        }
    }
    return pid;
}

/* Função que espera que um processo termine através da função waitpid. 
* Devolve o retorno do processo, se este tiver terminado normalmente.
*/
int wait_process(int process_id) //doens't work as intended
{
    int sonStatus;
    waitpid(process_id, &sonStatus, 0);

    if (waitpid(process_id, &sonStatus, WUNTRACED | WCONTINUED) == -1)
    {
        return sonStatus;

    } else {
        perror("waitpid Error");
        exit(-1);
    }
}
