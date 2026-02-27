OBJ_DIR = obj
SRC_DIR = src
INC_DIR = include
BIN_DIR = bin

OBJETOS = main.o client.o memory-private.o memory.o process.o proxy.o server.o synchronization.o sosignal.o sotime.o log.o configuration.o soalarm.o stats.o
CC = gcc
CFLAGS = -g -Wall -I $(INC_DIR) 
LIBS = -lm -lrt -pthread

out: $(OBJETOS)
	$(CC) $(addprefix $(OBJ_DIR)/,$(OBJETOS)) -o sovac $(LIBS)
%.o: src/%.c$($@)
	$(CC) $(CFLAGS) -o $(OBJ_DIR)/$@ -c $<

clean:

	rm -f sovac