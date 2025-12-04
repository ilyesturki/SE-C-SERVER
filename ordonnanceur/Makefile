# Nom de l'exécutable
TARGET = ordonnanceur

# Dossiers
SRC = src
POL = policies
INC = include

# Fichiers sources
#SRCS = $(SRC)/main.c $(SRC)/scheduler.c $(SRC)/file_reader.c \
#      $(POL)/preemptive_priority.c $(POL)/fifo.c \
#       $(POL)/round_robin.c $(POL)/multilevel.c \
#       $(POL)/sjf.c $(POL)/priority_nonpreemptive.c $(POL)/srtf.c



# SRCS = src/main.c src/scheduler.c src/file_reader.c src/colors.c \
#        policies/preemptive_priority.c policies/fifo.c policies/round_robin.c \
#        policies/multilevel.c policies/sjf.c policies/priority_nonpreemptive.c \
#        policies/srtf.c


SRCS = src/main.c src/scheduler.c src/file_reader.c src/colors.c \
       src/api.c src/mongoose.c \
       policies/preemptive_priority.c policies/fifo.c policies/round_robin.c \
       policies/multilevel.c policies/sjf.c policies/priority_nonpreemptive.c \
       policies/srtf.c




# Compilateur et options
CC = gcc
CFLAGS = -I$(INC) -Wall -std=c99

# Règle par défaut
all: $(TARGET)

# Compiler l'exécutable
$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

# Nettoyer
clean:
	rm -f $(TARGET)
