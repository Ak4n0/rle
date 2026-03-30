# Compiladores y banderas
CC = gcc
CFLAGS = -Wall -Wextra -g

# Archivos fuente y objetivo
SRCS = main.c
OBJS = $(SRCS:.c=.o)
TARGET = rle

# Reglas por defecto
all: $(TARGET)

# Reglas para construir el ejecutable
$(TARGET): $(OBJS)
	$(CC) -o $@ $^

# Regla para compilar archivos .c a .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Declarar objetivos phony
.PHONY: clean fclean

# Limpiar archivos objeto
clean:
	rm -f $(OBJS)

# Limpiar completamente (objetos y ejecutables)
fclean: clean
	rm -f $(TARGET)

# Volver a compilar desde cero
re: fclean all
