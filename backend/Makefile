CC = gcc
CFLAGS = -Wall -O2 -I./lib -I./src
LDFLAGS = -lm

SRC = src/main.c src/orm.c src/graph_logic.c lib/mongoose.c lib/cJSON.c
OBJ = $(SRC:.c=.o)
TARGET = server

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
