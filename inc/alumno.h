#ifndef ALUMNO_H
#define ALUMNO_H

/** * @file alumno.h
 * @brief Definición del Tipo de Dato Abstracto Alumno (ADT).
 * * @copyright Copyright (c) 2026 Aramallo Guantay Elian Leandro.
 * * Licencia MIT: Se permite el uso, copia, modificación y distribución
 * de este software para cualquier fin, siempre y cuando se incluya
 * esta nota de derechos de autor.
 * * Este módulo implementa el patrón de diseño Puntero Opaco (Opaque Pointer)
 * para ocultar la estructura interna de los datos y garantizar el
 * encapsulamiento.
 */

#include <stdint.h>

/**
 * @brief Puntero opaco a la estructura de datos del alumno.
 * * Al declarar solo el typedef y no la estructura completa, evitamos que otros
 * archivos (como main.c) puedan acceder directamente a los campos internos.
 * La definición real de struct alumno_s reside de forma privada en alumno.c.
 */
typedef struct alumno_s *alumno_t;

/**
 * @brief Asigna memoria e inicializa los datos de un nuevo alumno.
 * * @param apellido Cadena de caracteres constante con el apellido.
 * @param nombre Cadena de caracteres constante con el nombre.
 * @param documento Número de documento del alumno.
 * @return alumno_t Puntero a la estructura creada, o NULL si no hubo memoria
 * disponible.
 */
alumno_t AlumnoCrear(const char *apellido, const char *nombre,
                     uint32_t documento);

/**
 * @brief Convierte los datos de un alumno a una cadena en formato JSON.
 * * @param alumno Puntero a la estructura del alumno a serializar.
 * @param cadena Arreglo de caracteres donde se escribirá el texto resultante.
 * @param espacio Tamaño máximo en bytes disponible en el arreglo 'cadena'.
 * @return int Cantidad de caracteres escritos, o -1 si el espacio es
 * insuficiente.
 */
int AlumnoSerializar(alumno_t alumno, char cadena[], int espacio);

#endif /* ALUMNO_H */