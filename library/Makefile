##################
# General options
TARGET = PLANQ

###########################
# Sources and objects
SRC := ./src
OBJ := ./obj
INC := ./inc
_dummy := $(shell mkdir -p $(OBJ))
C_SRCS := $(wildcard $(SRC)/*.c)
C_HDRS := $(wildcard $(INC)/*.h)
C_OBJS := $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(C_SRCS))

###########################
# Flags
CFLAGS := $(CFLAGS) -I$(INC)

###########################
# Jobs
all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET):$(C_OBJS)
	$(CC) $(CFLAGS) $^ -o $(TARGET)

$(OBJ)/%.o:$(SRC)/%.c
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY:clean
clean:
	rm -rf $(OBJ)
