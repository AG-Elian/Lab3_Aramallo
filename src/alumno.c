/** * @file alumno.c
 * @brief Implementación del Tipo de Dato Abstracto (ADT) Alumno.
 * * @copyright Copyright (c) 2026 Aramallo Guantay Elian Leandro.
 * * Licencia MIT: Se permite el uso, copia, modificación y distribución
 * de este software para cualquier fin, siempre y cuando se incluya
 * esta nota de derechos de autor.
 */

#include "alumno.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/**
 * 1. DEFINICIÓN PRIVADA DE LA ESTRUCTURA
 * Al definirla aquí y no en el .h, ocultamos los campos al programa principal.
 */
struct alumno_s {
    char apellido[50];  /**< Almacena el apellido del alumno */
    char nombre[50];    /**< Almacena el nombre del alumno */
    uint32_t documento; /**< Almacena el número de documento de identidad */
};

/**
 * 2. COMPILACIÓN CONDICIONAL PARA GESTIÓN DE MEMORIA
 */
// #define USE_DYNAMIC_MEMORY

#ifdef USE_DYNAMIC_MEMORY
#include <stdlib.h>

alumno_t AlumnoCrear(const char *apellido, const char *nombre,
                     uint32_t documento) {
    alumno_t nuevo_alumno = (alumno_t)malloc(sizeof(struct alumno_s));

    if (nuevo_alumno != NULL) {
        strncpy(nuevo_alumno->apellido, apellido,
                sizeof(nuevo_alumno->apellido) - 1);
        nuevo_alumno->apellido[sizeof(nuevo_alumno->apellido) - 1] = '\0';

        strncpy(nuevo_alumno->nombre, nombre, sizeof(nuevo_alumno->nombre) - 1);
        nuevo_alumno->nombre[sizeof(nuevo_alumno->nombre) - 1] = '\0';

        nuevo_alumno->documento = documento;
    }
    return nuevo_alumno;
}

#else // Memoria Estática

static struct alumno_s instancia_estatica;
static bool instancia_ocupada = false;

alumno_t AlumnoCrear(const char *apellido, const char *nombre,
                     uint32_t documento) {
    if (instancia_ocupada) {
        return NULL;
    }

    strncpy(instancia_estatica.apellido, apellido,
            sizeof(instancia_estatica.apellido) - 1);
    instancia_estatica.apellido[sizeof(instancia_estatica.apellido) - 1] = '\0';

    strncpy(instancia_estatica.nombre, nombre,
            sizeof(instancia_estatica.nombre) - 1);
    instancia_estatica.nombre[sizeof(instancia_estatica.nombre) - 1] = '\0';

    instancia_estatica.documento = documento;
    instancia_ocupada = true;

    return &instancia_estatica;
}

#endif // Fin de la compilación condicional

/**
 * 3. FUNCIONES INTERNAS (STATIC) Y REFACTORIZACIÓN
 */

/**
 * @brief Verifica si hubo error o falta de espacio en snprintf.
 */
static int CompruebaErrorYEspacio(int resultado, int espacio) {
    if (resultado < 0 || resultado >= espacio) {
        return -1;
    }
    return resultado;
}

static int SerializarTexto(const char *clave, const char *valor, char *cadena,
                           int espacio) {
    int resultado = snprintf(cadena, espacio, "\"%s\":\"%s\"", clave, valor);
    return CompruebaErrorYEspacio(resultado, espacio);
}

static int SerializarNumero(const char *clave, uint32_t valor, char *cadena,
                            int espacio) {
    int resultado =
        snprintf(cadena, espacio, "\"%s\":%lu", clave, (unsigned long)valor);
    return CompruebaErrorYEspacio(resultado, espacio);
}

/**
 * 4. FUNCIÓN PÚBLICA DE SERIALIZACIÓN
 */
int AlumnoSerializar(alumno_t alumno, char cadena[], int espacio) {
    if (alumno == NULL)
        return -1;

    int disponibles = espacio;
    int resultado;
    char *actual = cadena;

    // 1. Abrir llave
    resultado = snprintf(actual, disponibles, "{");
    resultado = CompruebaErrorYEspacio(resultado, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    // 2. Apellido
    resultado =
        SerializarTexto("apellido", alumno->apellido, actual, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    // 3. Coma
    resultado = snprintf(actual, disponibles, ",");
    resultado = CompruebaErrorYEspacio(resultado, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    // 4. Nombre
    resultado = SerializarTexto("nombre", alumno->nombre, actual, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    // 5. Coma
    resultado = snprintf(actual, disponibles, ",");
    resultado = CompruebaErrorYEspacio(resultado, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    // 6. Documento
    resultado =
        SerializarNumero("documento", alumno->documento, actual, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    // 7. Cerrar llave
    resultado = snprintf(actual, disponibles, "}");
    resultado = CompruebaErrorYEspacio(resultado, disponibles);
    if (resultado < 0)
        return -1;
    disponibles -= resultado;
    actual += resultado;

    return espacio - disponibles;
}