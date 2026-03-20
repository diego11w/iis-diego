#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/curso.h"

Curso* crear_curso(const char* nombre, const char* profesor, int clave) {
    Curso* nuevo = (Curso*)malloc(sizeof(Curso));
    if (nuevo == NULL) return NULL;
    
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->profesor, profesor);
    nuevo->clave = clave;
    nuevo->total_inscritos = 0;
    
    // Inicializar inscripciones
    for (int i = 0; i < CUPO_MAXIMO; i++) {
        nuevo->inscripciones[i].alumno = NULL;
        nuevo->inscripciones[i].calificacion = 0.0;
    }
    
    return nuevo;
}

void destruir_curso(Curso* curso) {
    if (curso == NULL) return;
    free(curso);
}

int inscribir_alumno(Curso* curso, Alumno* alumno, float calificacion) {
    if (curso == NULL || alumno == NULL) return 0;
    if (curso->total_inscritos >= CUPO_MAXIMO) return 0;
    
    // Verificar que el alumno no esté ya inscrito
    for (int i = 0; i < curso->total_inscritos; i++) {
        if (strcmp(curso->inscripciones[i].alumno->matricula, alumno->matricula) == 0) {
            return 0; // Ya está inscrito
        }
    }
    
    curso->inscripciones[curso->total_inscritos].alumno = alumno;
    curso->inscripciones[curso->total_inscritos].calificacion = calificacion;
    curso->total_inscritos++;
    return 1;
}

int eliminar_alumno_curso(Curso* curso, const char* matricula) {
    if (curso == NULL || matricula == NULL) return 0;
    
    for (int i = 0; i < curso->total_inscritos; i++) {
        if (strcmp(curso->inscripciones[i].alumno->matricula, matricula) == 0) {
            // Desplazar las inscripciones restantes
            for (int j = i; j < curso->total_inscritos - 1; j++) {
                curso->inscripciones[j] = curso->inscripciones[j + 1];
            }
            curso->inscripciones[curso->total_inscritos - 1].alumno = NULL;
            curso->inscripciones[curso->total_inscritos - 1].calificacion = 0.0;
            curso->total_inscritos--;
            return 1;
        }
    }
    return 0;
}

void listar_alumnos_curso(const Curso* curso) {
    if (curso == NULL) return;
    
    printf("\n========== LISTA DE ALUMNOS ==========\n");
    printf("Curso: %s\n", curso->nombre);
    printf("Profesor: %s\n", curso->profesor);
    printf("Clave: %d\n", curso->clave);
    printf("Total inscritos: %d de %d\n", curso->total_inscritos, CUPO_MAXIMO);
    printf("=====================================\n\n");
    
    if (curso->total_inscritos == 0) {
        printf("No hay alumnos inscritos en este curso.\n");
        return;
    }
    
    for (int i = 0; i < curso->total_inscritos; i++) {
        printf("Alumno %d:\n", i + 1);
        printf("  Matrícula: %s\n", curso->inscripciones[i].alumno->matricula);
        printf("  Nombre: %s %s %s\n", 
               curso->inscripciones[i].alumno->nombre,
               curso->inscripciones[i].alumno->apellido_p,
               curso->inscripciones[i].alumno->apellido_m);
        printf("  Calificación: %.2f - %s\n", 
               curso->inscripciones[i].calificacion,
               curso->inscripciones[i].calificacion >= CALIF_APROB ? "APROBADO" : "REPROBADO");
        printf("\n");
    }
    
    printf("========== FIN DE LA LISTA ==========\n");
}

float calcular_promedio_curso(const Curso* curso) {
    if (curso == NULL || curso->total_inscritos == 0) return 0.0;
    
    float suma = 0;
    for (int i = 0; i < curso->total_inscritos; i++) {
        suma += curso->inscripciones[i].calificacion;
    }
    
    return suma / curso->total_inscritos;
}

int contar_aprobados_curso(const Curso* curso) {
    if (curso == NULL) return 0;
    
    int aprobados = 0;
    for (int i = 0; i < curso->total_inscritos; i++) {
        if (curso->inscripciones[i].calificacion >= CALIF_APROB) {
            aprobados++;
        }
    }
    
    return aprobados;
}

Inscripcion* buscar_inscripcion(const Curso* curso, const char* matricula) {
    if (curso == NULL || matricula == NULL) return NULL;
    
    for (int i = 0; i < curso->total_inscritos; i++) {
        if (strcmp(curso->inscripciones[i].alumno->matricula, matricula) == 0) {
            return (Inscripcion*)&curso->inscripciones[i];
        }
    }
    
    return NULL;
}

int actualizar_calificacion(Curso* curso, const char* matricula, float nueva_calif) {
    Inscripcion* ins = buscar_inscripcion(curso, matricula);
    if (ins == NULL) return 0;
    
    ins->calificacion = nueva_calif;
    return 1;
}
