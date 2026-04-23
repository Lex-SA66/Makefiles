# ==========================================
# 1. DETECCIÓN AUTOMÁTICA DEL SISTEMA
# ==========================================
ifeq ($(OS),Windows_NT)
	# Configuración si detecta que estás en Windows
	RM = del /Q /F
	EXT = .exe
else
	# Configuración si detecta que estás en Linux o Mac
	RM = rm -f
	EXT =
endif

# ==========================================
# 2. VARIABLES PRINCIPALES
# ==========================================
CC = gcc
CFLAGS = -Wall -Wextra -O2
# Le sumamos la extensión detectada (.exe o nada)
TARGET = calculadora$(EXT)
SRCS = main.c operaciones.c
OBJS = $(SRCS:.c=.o)

# ==========================================
# 3. REGLAS Y OBJETIVOS
# ==========================================
.PHONY: all run clean help rebuild

all: $(TARGET)

help:
	@echo "========================================="
	@echo "  Calculadora"
	@echo "========================================="
	@echo "  make         -> Compila todo el proyecto"
	@echo "  make run     -> Compila y ejecuta la calculadora"
	@echo "  make clean   -> Elimina binarios y archivos temporales (.o)"
	@echo "  make rebuild -> Limpia el directorio y compila desde cero"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) *.o $(TARGET)

rebuild: clean all