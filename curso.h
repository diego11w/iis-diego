#ifndef CURSO_H
#define CURSO_H

#include "alumno.h"
#define CUPO_MAXIMO 15
#define CALIF_APROB 7.0

// Estructura para almacenar la calificación de un alumno en un curso
typedef struct {
    Alumno* alumno;
    float calificacion;
} Inscripcion;

typedef struct {
    char nombre[30];
    char profesor[50];
    int clave;
    int total_inscritos;
    Inscripcion inscripciones[15];  // Ahora guardamos inscripciones con calificación
} Curso;

// Funciones de curso
Curso* crear_curso(const char* nombre, const char* profesor, int clave);
void destruir_curso(Curso* curso);
int inscribir_alumno(Curso* curso, Alumno* alumno, float calificacion);
int eliminar_alumno_curso(Curso* curso, const char* matricula);
void listar_alumnos_curso(const Curso* curso);
float calcular_promedio_curso(const Curso* curso);
int contar_aprobados_curso(const Curso* curso);
Inscripcion* buscar_inscripcion(const Curso* curso, const char* matricula);
int actualizar_calificacion(Curso* curso, const char* matricula, float nueva_calif);

#endif
