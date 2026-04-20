# --- Variables de Directorios ---
SRC_DIR = src
INC_DIR = inc
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
DOC_DIR = $(BUILD_DIR)/doc

# --- Variables de Compilación ---
CC = gcc
# -Wall: Muestra todos los warnings
# -std=c99: Usa el estándar C99 recomendado en embebidos
# -I$(INC_DIR): Le dice al compilador dónde buscar los .h
CFLAGS = -Wall -std=c99 -I$(INC_DIR)

# --- Archivos del Proyecto ---
# Encuentra todos los .c en la carpeta src/
SOURCES = $(wildcard $(SRC_DIR)/*.c)
# Reemplaza src/archivo.c por build/obj/archivo.o
OBJECTS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))
# Nombre del ejecutable final
EXECUTABLE = $(BIN_DIR)/programa_alumno

# --- Regla Principal (make all) ---
all: $(EXECUTABLE)

# --- Enlazado (Linkeo) del Ejecutable ---
$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@
	@echo "Construcción completada: $@"

# --- Compilación de los archivos Objeto (.o) ---
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# --- Regla de Documentación (make doc) ---
doc:
	@mkdir -p $(DOC_DIR)
	doxygen Doxyfile
	@echo "Documentación HTML generada en $(DOC_DIR)"

# --- Regla de Limpieza (make clean) ---
clean:
	rm -rf $(BUILD_DIR)/*
	@echo "Carpeta build limpiada."