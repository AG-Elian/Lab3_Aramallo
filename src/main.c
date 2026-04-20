/** * @file main.c
 * @brief Programa principal para probar el patrón ADT del módulo alumno.
 * * @copyright Copyright (c) 2026 Aramallo Guantay Elian Leandro.
 * * Licencia MIT: Se permite el uso, copia, modificación y distribución
 * de este software para cualquier fin, siempre y cuando se incluya
 * esta nota de derechos de autor.
 */
#include "alumno.h"
#include <stdio.h>

/**
 * @brief Función principal del programa.
 * * Demuestra la instanciación de un alumno de forma opaca y su
 * posterior serialización a JSON.
 * * @return int Estado de finalización (0 para éxito, 1 para error).
 */
int main(void) {
    // 1. Pedimos al módulo que nos "fabrique" un alumno.
    // Nosotros solo recibimos el puntero (la llave de acceso),
    // sin saber cómo se guarda esto en la memoria.
    alumno_t mi_alumno =
        AlumnoCrear("ARAMALLO GUANTAY", "ELIAN LEANDRO", 41179968);

    // Verificamos que la creación haya sido exitosa (que hubo memoria
    // disponible)
    if (mi_alumno == NULL) {
        printf("Error: No se pudo asignar memoria para el alumno.\n");
        return 1;
    }

    // 2. Preparamos el arreglo para recibir el texto formateado
    char cadena_json[200];
    int caracteres_escritos;

    // 3. Serializamos usando nuestra llave opaca
    caracteres_escritos =
        AlumnoSerializar(mi_alumno, cadena_json, sizeof(cadena_json));

    // Verificamos que el buffer haya sido lo suficientemente grande
    if (caracteres_escritos < 0) {
        printf(
            "Error: Espacio insuficiente en el buffer para generar el JSON.\n");
        return 1;
    }

    // 4. Mostramos por pantalla los datos en formato JSON [cite: 1560]
    printf("JSON Generado exitosamente (%d bytes):\n", caracteres_escritos);
    printf("%s\n", cadena_json);

    return 0;
}