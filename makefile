OBJ_DIR = obj
BIN_DIR = bin
SRC_DIR = src
INC_DIR = include


OBJETOS = main.o memory.o process.o patient.o receptionist.o doctor.o configuration.o synchronization.o log.o hosptime.o hospsignal.o stats.o

CC = gcc
CFLAGS = -Wall -I $(INC_DIR) -g
LIBS = -lm


vpath %.o $(OBJ_DIR)


hOSpital: $(OBJETOS)
	$(CC) $(addprefix $(OBJ_DIR)/,$(OBJETOS)) -o bin/hOSpital $(LIBS)

%.o: src/%.c $($@)
	$(CC) $(CFLAGS) -o $(OBJ_DIR)/$@ -c $<

clean:
	rm -f $(OBJ_DIR)/*.o
	rm -f $(BIN_DIR)/*





