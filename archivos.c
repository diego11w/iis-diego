#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/archivos.h"

#define ARCHIVO_CURSOS "data/cursos.dat"
#define ARCHIVO_ALUMNOS "data/alumnos.dat"

int guardar_cursos(Curso** cursos, int num_cursos, const char* nombre_archivo) {
    FILE* archivo = fopen(nombre_archivo, "wb");
    if (archivo == NULL) return 0;
    
    // Guardar número de cursos
    fwrite(&num_cursos, sizeof(int), 1, archivo);
    
    for (int i = 0; i < num_cursos; i++) {
        // Guardar datos del curso
        fwrite(cursos[i]->nombre, sizeof(char), 30, archivo);
        fwrite(cursos[i]->profesor, sizeof(char), 50, archivo);
        fwrite(&cursos[i]->clave, sizeof(int), 1, archivo);
        fwrite(&cursos[i]->total_inscritos, sizeof(int), 1, archivo);
        
        // Guardar las inscripciones (matrícula y calificación)
        for (int j = 0; j < cursos[i]->total_inscritos; j++) {
            fwrite(cursos[i]->inscripciones[j].alumno->matricula, sizeof(char), 15, archivo);
            fwrite(&cursos[i]->inscripciones[j].calificacion, sizeof(float), 1, archivo);
        }
    }
    
    fclose(archivo);
    return 1;
}

int guardar_alumnos(Alumno** alumnos, int num_alumnos, const char* nombre_archivo) {
    FILE* archivo = fopen(nombre_archivo, "wb");
    if (archivo == NULL) return 0;
    
    // Guardar número de alumnos
    fwrite(&num_alumnos, sizeof(int), 1, archivo);
    
    for (int i = 0; i < num_alumnos; i++) {
        // Guardar datos del alumno (sin calificación)
        fwrite(alumnos[i]->matricula, sizeof(char), 15, archivo);
        fwrite(alumnos[i]->nombre, sizeof(char), 30, archivo);
        fwrite(alumnos[i]->apellido_p, sizeof(char), 30, archivo);
        fwrite(alumnos[i]->apellido_m, sizeof(char), 30, archivo);
    }
    
    fclose(archivo);
    return 1;
}

Curso** cargar_cursos(const char* nombre_archivo, int* num_cursos) {
    FILE* archivo = fopen(nombre_archivo, "rb");
    if (archivo == NULL) return NULL;
    
    // Leer número de cursos
    fread(num_cursos, sizeof(int), 1, archivo);
    
    Curso** cursos = (Curso**)malloc(*num_cursos * sizeof(Curso*));
    if (cursos == NULL) {
        fclose(archivo);
        return NULL;
    }
    
    for (int i = 0; i < *num_cursos; i++) {
        char nombre[30], profesor[50];
        int clave, total_inscritos;
        
        // Leer datos del curso
        fread(nombre, sizeof(char), 30, archivo);
        fread(profesor, sizeof(char), 50, archivo);
        fread(&clave, sizeof(int), 1, archivo);
        fread(&total_inscritos, sizeof(int), 1, archivo);
        
        // Crear el curso
        cursos[i] = crear_curso(nombre, profesor, clave);
        cursos[i]->total_inscritos = total_inscritos;
        
        // NOTA: Las inscripciones se cargarán después cuando tengamos los alumnos
        // Por ahora solo avanzamos el puntero del archivo
        fseek(archivo, total_inscritos * (15 + sizeof(float)), SEEK_CUR);
    }
    
    fclose(archivo);
    return cursos;
}

Alumno** cargar_alumnos(const char* nombre_archivo, int* num_alumnos) {
    FILE* archivo = fopen(nombre_archivo, "rb");
    if (archivo == NULL) return NULL;
    
    // Leer número de alumnos
    fread(num_alumnos, sizeof(int), 1, archivo);
    
    Alumno** alumnos = (Alumno**)malloc(*num_alumnos * sizeof(Alumno*));
    if (alumnos == NULL) {
        fclose(archivo);
        return NULL;
    }
    
    for (int i = 0; i < *num_alumnos; i++) {
        char matricula[15], nombre[30], ap_p[30], ap_m[30];
        
        // Leer datos del alumno (sin calificación)
        fread(matricula, sizeof(char), 15, archivo);
        fread(nombre, sizeof(char), 30, archivo);
        fread(ap_p, sizeof(char), 30, archivo);
        fread(ap_m, sizeof(char), 30, archivo);
        
        // Crear alumno (sin calificación)
        alumnos[i] = crear_alumno(matricula, nombre, ap_p, ap_m);
    }
    
    fclose(archivo);
    return alumnos;
}

int cargar_inscripciones(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos, const char* nombre_archivo) {
    FILE* archivo = fopen(nombre_archivo, "rb");
    if (archivo == NULL) return 0;
    
    // Leer número de cursos (para verificar)
    int num_cursos_archivo;
    fread(&num_cursos_archivo, sizeof(int), 1, archivo);
    
    if (num_cursos_archivo != num_cursos) {
        fclose(archivo);
        return 0;
    }
    
    for (int i = 0; i < num_cursos; i++) {
        // Saltar datos del curso
        fseek(archivo, 30 + 50 + sizeof(int) + sizeof(int), SEEK_CUR);
        
        // Leer inscripciones
        for (int j = 0; j < cursos[i]->total_inscritos; j++) {
            char matricula[15];
            float calificacion;
            
            fread(matricula, sizeof(char), 15, archivo);
            fread(&calificacion, sizeof(float), 1, archivo);
            
            // Buscar el alumno por matrícula
            for (int k = 0; k < num_alumnos; k++) {
                if (strcmp(alumnos[k]->matricula, matricula) == 0) {
                    cursos[i]->inscripciones[j].alumno = alumnos[k];
                    cursos[i]->inscripciones[j].calificacion = calificacion;
                    break;
                }
            }
        }
    }
    
    fclose(archivo);
    return 1;
}

int guardar_estado_sistema(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos) {
    int exito = 1;
    
    if (!guardar_cursos(cursos, num_cursos, ARCHIVO_CURSOS)) {
        printf("Error al guardar cursos\n");
        exito = 0;
    }
    
    if (!guardar_alumnos(alumnos, num_alumnos, ARCHIVO_ALUMNOS)) {
        printf("Error al guardar alumnos\n");
        exito = 0;
    }
    
    return exito;
}

int cargar_estado_inicial(Curso*** cursos, int* num_cursos, Alumno*** alumnos, int* num_alumnos) {
    // Cargar alumnos primero
    *alumnos = cargar_alumnos(ARCHIVO_ALUMNOS, num_alumnos);
    if (*alumnos == NULL) {
        *num_alumnos = 0;
        *alumnos = (Alumno**)malloc(sizeof(Alumno*));
        **alumnos = NULL;
    }
    
    // Cargar cursos
    *cursos = cargar_cursos(ARCHIVO_CURSOS, num_cursos);
    if (*cursos == NULL) {
        *num_cursos = 0;
        *cursos = (Curso**)malloc(sizeof(Curso*));
        **cursos = NULL;
    } else {
        // Cargar las inscripciones (relacionar alumnos con cursos)
        cargar_inscripciones(*cursos, *num_cursos, *alumnos, *num_alumnos, ARCHIVO_CURSOS);
    }
    
    return 1;
}
