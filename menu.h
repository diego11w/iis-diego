#ifndef MENU_H
#define MENU_H

#include "curso.h"
#include "alumno.h"

// Funciones del menú
void mostrar_menu_principal(void);
void manejar_opcion_menu(int opcion, Curso*** cursos, int* num_cursos, 
                         Alumno*** alumnos, int* num_alumnos);
void menu_alta_curso(Curso*** cursos, int* num_cursos);
void menu_registrar_alumno(Alumno*** alumnos, int* num_alumnos);
void menu_inscribir_alumno(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos);
void menu_listar_alumnos_curso(Curso** cursos, int num_cursos);
void menu_promedio_curso(Curso** cursos, int num_cursos);
void menu_generar_boleta(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos);
void menu_curso_mas_aprobados(Curso** cursos, int num_cursos);
void menu_listar_todos_alumnos(Alumno** alumnos, int num_alumnos);

#endif
