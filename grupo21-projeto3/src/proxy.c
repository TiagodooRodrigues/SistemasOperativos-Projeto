#include "proxy.h"
#include <stdbool.h>
#include <stdio.h>
#include "sotime.h"
//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

/* Função principal de um Proxy. Deve executar um ciclo infinito onde em 
* cada iteração do ciclo lê uma operação dos clientes e se a mesma tiver id 
* diferente de -1 e se data->terminate ainda for igual a 0, processa-a e
* escreve-a para os servidores. Operações com id igual a -1 são ignoradas
* (op inválida) e se data->terminate for igual a 1 é porque foi dada ordem
* de terminação do programa, portanto deve-se fazer return do número de 
* operações processadas. Para efetuar estes passos, pode usar os outros
* métodos auxiliares definidos em proxy.h.
*/

int execute_proxy(int proxy_id, struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems)
{
    
    while (true)
    {
        struct operation op;
        proxy_receive_operation(&op, buffers, data, sems);
        if (op.id != -1 && *(data->terminate) == 0)
        {
            proxy_process_operation(&op, proxy_id, &data->proxy_stats[proxy_id]);
            saveProcessProxyTime(&op);
            proxy_forward_operation(&op, buffers, data, sems);
        }
        
        if (*(data->terminate) == 1)
        {
            return data->proxy_stats[proxy_id];
        }
    }
}


/* Função que lê uma operação do buffer de memória partilhada entre
* clientes e proxies. Antes de tentar ler a operação, deve verificar 
* se data->terminate tem valor 1. Em caso afirmativo, retorna imediatamente 
* da função.
*/
void proxy_receive_operation(struct operation* op, struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems)
{
    consume_begin(sems->cli_prx);
    if (*(data->terminate) != 1)
    {
        read_circular_buffer(buffers->cli_prx, data->buffers_size, op);
        consume_end(sems->cli_prx);
    }
}


/* Função que processa uma operação, alterando o seu campo proxy para o id
* passado como argumento, alterando o estado da mesma para 'P' (proxied), e 
* incrementando o contador de operações.
*/
void proxy_process_operation(struct operation* op, int proxy_id, int* counter)
{
    op->proxy = proxy_id;
    op->status = 'P';
    (*counter)++;
}


/* Função que escreve uma operação no buffer de memória partilhada entre
* proxies e servidores.
*/
void proxy_forward_operation(struct operation* op, struct communication_buffers* buffers, struct main_data* data, struct semaphores* sems)
{
    produce_begin(sems->prx_srv);
    write_rnd_access_buffer(buffers->prx_srv, data->buffers_size, op);
    produce_end(sems->prx_srv);
}
