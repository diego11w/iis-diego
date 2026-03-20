#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/alumno.h"
#include "../include/curso.h"

Alumno* crear_alumno(const char* matricula, const char* nombre, 
                     const char* ap_p, const char* ap_m) {
    Alumno* nuevo = (Alumno*)malloc(sizeof(Alumno));
    if (nuevo == NULL) return NULL;
    
    strcpy(nuevo->matricula, matricula);
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->apellido_p, ap_p);
    strcpy(nuevo->apellido_m, ap_m);
    
    return nuevo;
}

void destruir_alumno(Alumno* alumno) {
    if (alumno != NULL) {
        free(alumno);
    }
}

void mostrar_alumno(const Alumno* alumno) {
    if (alumno == NULL) return;
    
    printf("Matrícula: %s\n", alumno->matricula);
    printf("Nombre: %s %s %s\n", alumno->nombre, alumno->apellido_p, alumno->apellido_m);
    
}

char* obtener_nombre_completo(const Alumno* alumno, char* buffer) {
    if (alumno == NULL || buffer == NULL) return NULL;
    
    sprintf(buffer, "%s %s %s", alumno->nombre, alumno->apellido_p, alumno->apellido_m);
    return buffer;
}

