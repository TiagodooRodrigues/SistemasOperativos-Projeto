#ifndef MEMORY_PRIVATE_H_GUARD
#define MEMORY_PRIVATE_H_GUARD
//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

//estrutura que representa um buffer circular, completar pelos alunos
struct circular_buffer { 	
    int *in;
	int *out;
	struct operation *buffer;
};

//estrutura que representa um buffer de acesso aleatório, completar pelos alunos
struct rnd_access_buffer {
    struct operation *buffer;
    int* ptr;		
};

#endif
