#ifndef LOG_H_GUARD
#define LOG_H_GUARD

/*3.3 Ficheiro de Log
A main (i.e., processo principal) passa a guardar um registo de todas as instruções
executadas pelo utilizador. Tal registo é guardado num ficheiro de log, cujo nome é passado
como um dos argumentos do ficheiro de entrada (argumento log_filename). As instruções
do utilizador (op, read e stop) são guardados no seguinte formato:
time instruction argument 
onde time é o instante em que a instrução foi feita pelo utilizador, indicando o ano, mês, dia,
hora, minuto, segundo e milissegundo. Para indicarem estes tempos podem usar as funções
clock_gettime e localtime da biblioteca time.h; instruction é a instrução (op, read ou
stop); e argument é o argumento da instrução (caso exista) passado pelo utilizador. Segue
um exemplo de ficheiro de log:
2021-2-31 14:53:19.943 op
2021-2-31 14:53:30.572 read 0
2021-2-31 14:54:21.326 stop
Este módulo deve ser desenvolvido no ficheiro log.h, sendo também necessário efetuar as
devidas alterações e ligações com os módulos da fase 1 do projeto.*/
//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247

#include "sotime.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

void putStringInFile(char* option, char *filename);

#endif