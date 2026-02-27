#include "sotime.h"
#include "log.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

//Tiago Rodrigues - a22004242
//Goncalo Pedroso - a22004247
void putStringInFile(char *option, char *filename)
{
    FILE *fp;
    char *tempo;
    time_t clock = time((time_t *)NULL);
    struct timespec milissegundos;
    clock_gettime(CLOCK_REALTIME, &milissegundos);

    fp = fopen(filename, "a");

    if (fp == NULL)
    {
        perror("Error\n");
        return;
    }
    
    fprintf(fp, "%d-%d-%d %d:%d:%d.%.3ld %s\n", (localtime(&clock)->tm_year) + 1900, (localtime(&clock)->tm_mon) + 1, localtime(&clock)->tm_mday, localtime(&clock)->tm_hour, localtime(&clock)->tm_min, localtime(&clock)->tm_sec, milissegundos.tv_nsec % 1000, option);
    
    fclose(fp);
}