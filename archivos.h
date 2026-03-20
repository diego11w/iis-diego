#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "curso.h"

// Funciones de archivos
int guardar_cursos(Curso** cursos, int num_cursos, const char* nombre_archivo);
int guardar_alumnos(Alumno** alumnos, int num_alumnos, const char* nombre_archivo);
Curso** cargar_cursos(const char* nombre_archivo, int* num_cursos);
Alumno** cargar_alumnos(const char* nombre_archivo, int* num_alumnos);
int guardar_estado_sistema(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos);
int cargar_estado_inicial(Curso*** cursos, int* num_cursos, Alumno*** alumnos, int* num_alumnos);

#endif
