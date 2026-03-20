#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/menu.h"

void mostrar_menu_principal() {
    printf("\n=== SISTEMA DE REGISTRO ESCOLAR ===\n");
    printf("1. Dar de alta curso\n");
    printf("2. Registrar alumno\n");
    printf("3. Inscribir alumno a curso\n");
    printf("4. Listar alumnos de un curso\n");
    printf("5. Calcular promedio de un curso\n");
    printf("6. Generar boleta de estudiante\n");
    printf("7. Listar todos los alumnos\n");
    printf("8. Curso con mayor número de aprobados\n");
    printf("9. Pruebas de funciones\n");
    printf("0. Salir y guardar\n");
    printf("Seleccione una opción: ");
}

void menu_alta_curso(Curso*** cursos, int* num_cursos) {
    char nombre[30], profesor[50];
    int clave;
    
    printf("\n=== ALTA DE CURSO ===\n");
    
    // Limpiar el buffer de entrada
    while(getchar() != '\n');
    
    printf("Nombre del curso: ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = 0;
    
    printf("Nombre del profesor: ");
    fgets(profesor, sizeof(profesor), stdin);
    profesor[strcspn(profesor, "\n")] = 0;
    
    printf("Clave del curso: ");
    scanf("%d", &clave);
    
    // Crear nuevo curso
    Curso* nuevo = crear_curso(nombre, profesor, clave);
    
    if (nuevo == NULL) {
        printf("Error al crear el curso.\n");
        return;
    }
    
    // Redimensionar arreglo de cursos
    *cursos = (Curso**)realloc(*cursos, (*num_cursos + 1) * sizeof(Curso*));
    (*cursos)[*num_cursos] = nuevo;
    (*num_cursos)++;
    
    printf("Curso creado exitosamente.\n");
}

void menu_registrar_alumno(Alumno*** alumnos, int* num_alumnos) {
    char matricula[15], nombre[30], ap_p[30], ap_m[30];
    
    printf("\n=== REGISTRO DE ALUMNO ===\n");
    
    // Limpiar el buffer de entrada
    while(getchar() != '\n');
    
    printf("Matrícula: ");
    fgets(matricula, sizeof(matricula), stdin);
    matricula[strcspn(matricula, "\n")] = 0;
    
    printf("Nombre: ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = 0;
    
    printf("Apellido paterno: ");
    fgets(ap_p, sizeof(ap_p), stdin);
    ap_p[strcspn(ap_p, "\n")] = 0;
    
    printf("Apellido materno: ");
    fgets(ap_m, sizeof(ap_m), stdin);
    ap_m[strcspn(ap_m, "\n")] = 0;
    
    // Crear nuevo alumno
    Alumno* nuevo = crear_alumno(matricula, nombre, ap_p, ap_m);
    
    if (nuevo == NULL) {
        printf("Error al registrar el alumno.\n");
        return;
    }
    
    // Redimensionar arreglo de alumnos
    *alumnos = (Alumno**)realloc(*alumnos, (*num_alumnos + 1) * sizeof(Alumno*));
    (*alumnos)[*num_alumnos] = nuevo;
    (*num_alumnos)++;
    
    printf("Alumno registrado exitosamente.\n");
}

void menu_inscribir_alumno(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos) {
    if (num_cursos == 0 || num_alumnos == 0) {
        printf("Debe haber cursos y alumnos registrados.\n");
        return;
    }
    
    int curso_idx;
    char matricula[15];
    float calificacion;
    
    printf("\n=== INSCRIPCIÓN A CURSO ===\n");
    
    // Mostrar cursos disponibles
    printf("\nCursos disponibles:\n");
    for (int i = 0; i < num_cursos; i++) {
        printf("%d. %s (Inscritos: %d/%d)\n", i + 1, cursos[i]->nombre, 
               cursos[i]->total_inscritos, CUPO_MAXIMO);
    }
    printf("Seleccione curso: ");
    scanf("%d", &curso_idx);
    curso_idx--;
    
    if (curso_idx < 0 || curso_idx >= num_cursos) {
        printf("Curso inválido.\n");
        return;
    }
    
    if (cursos[curso_idx]->total_inscritos >= CUPO_MAXIMO) {
        printf("El curso está lleno.\n");
        return;
    }
    
    // Limpiar el buffer después de scanf
    while(getchar() != '\n');
    
    // Buscar alumno por matrícula
    printf("Matrícula del alumno: ");
    fgets(matricula, sizeof(matricula), stdin);
    matricula[strcspn(matricula, "\n")] = 0;
    
    Alumno* alumno = NULL;
    for (int i = 0; i < num_alumnos; i++) {
        if (strcmp(alumnos[i]->matricula, matricula) == 0) {
            alumno = alumnos[i];
            break;
        }
    }
    
    if (alumno == NULL) {
        printf("Alumno no encontrado.\n");
        return;
    }
    
    // Pedir calificación para este curso
    printf("Calificación del alumno en este curso: ");
    scanf("%f", &calificacion);
    
    if (inscribir_alumno(cursos[curso_idx], alumno, calificacion)) {
        printf("Alumno inscrito exitosamente con calificación %.2f.\n", calificacion);
    } else {
        printf("No se pudo inscribir al alumno (quizás ya está inscrito).\n");
    }
}

void menu_listar_alumnos_curso(Curso** cursos, int num_cursos) {
    if (num_cursos == 0) {
        printf("No hay cursos registrados.\n");
        return;
    }
    
    int curso_idx;
    
    printf("\n=== LISTA DE ALUMNOS POR CURSO ===\n");
    
    // Mostrar cursos disponibles
    for (int i = 0; i < num_cursos; i++) {
        printf("%d. %s\n", i + 1, cursos[i]->nombre);
    }
    printf("Seleccione curso (0 para cancelar): ");
    scanf("%d", &curso_idx);
    
    if (curso_idx == 0) {
        return;
    }
    
    curso_idx--;
    
    if (curso_idx < 0 || curso_idx >= num_cursos) {
        printf("Curso inválido.\n");
        return;
    }
    
    listar_alumnos_curso(cursos[curso_idx]);
    
    // Pausa para ver los resultados
    printf("\nPresione Enter para continuar...");
    while(getchar() != '\n');
    getchar();
}

void menu_promedio_curso(Curso** cursos, int num_cursos) {
    if (num_cursos == 0) {
        printf("No hay cursos registrados.\n");
        return;
    }
    
    int curso_idx;
    
    printf("\n=== PROMEDIO DE CURSO ===\n");
    
    for (int i = 0; i < num_cursos; i++) {
        printf("%d. %s\n", i + 1, cursos[i]->nombre);
    }
    printf("Seleccione curso: ");
    scanf("%d", &curso_idx);
    curso_idx--;
    
    if (curso_idx < 0 || curso_idx >= num_cursos) {
        printf("Curso inválido.\n");
        return;
    }
    
    float promedio = calcular_promedio_curso(cursos[curso_idx]);
    printf("\nPromedio del curso %s: %.2f\n", cursos[curso_idx]->nombre, promedio);
}

void menu_generar_boleta(Curso** cursos, int num_cursos, Alumno** alumnos, int num_alumnos) {
    if (num_alumnos == 0) {
        printf("No hay alumnos registrados.\n");
        return;
    }
    
    char matricula[15];
    
    printf("\n=== GENERAR BOLETA ===\n");
    printf("Matrícula del alumno: ");
    scanf(" %[^\n]", matricula);
    
    // Buscar alumno
    Alumno* alumno = NULL;
    for (int i = 0; i < num_alumnos; i++) {
        if (strcmp(alumnos[i]->matricula, matricula) == 0) {
            alumno = alumnos[i];
            break;
        }
    }
    
    if (alumno == NULL) {
        printf("Alumno no encontrado.\n");
        return;
    }
    
    printf("\n=== BOLETA DE CALIFICACIONES ===\n");
    char nombre_completo[100];
    obtener_nombre_completo(alumno, nombre_completo);
    printf("Alumno: %s\n", nombre_completo);
    printf("Matrícula: %s\n", alumno->matricula);
    printf("\nCURSOS INSCRITOS:\n");
    
    int cursos_inscritos = 0;
    float promedio_general = 0;
    float suma = 0;
    
    for (int i = 0; i < num_cursos; i++) {
        Inscripcion* ins = buscar_inscripcion(cursos[i], matricula);
        if (ins != NULL) {
            printf("\nCurso: %s\n", cursos[i]->nombre);
            printf("Profesor: %s\n", cursos[i]->profesor);
            printf("Calificación: %.2f - %s\n", ins->calificacion,
                   ins->calificacion >= CALIF_APROB ? "APROBADO" : "REPROBADO");
            cursos_inscritos++;
            suma += ins->calificacion;
        }
    }
    
    if (cursos_inscritos == 0) {
        printf("El alumno no está inscrito en ningún curso.\n");
    } else {
        promedio_general = suma / cursos_inscritos;
        printf("\n====================================\n");
        printf("Total de cursos: %d\n", cursos_inscritos);
        printf("Promedio general: %.2f\n", promedio_general);
    }
}

void menu_curso_mas_aprobados(Curso** cursos, int num_cursos) {
    if (num_cursos == 0) {
        printf("No hay cursos registrados.\n");
        return;
    }
    
    int max_aprobados = -1;
    int curso_max = -1;
    
    for (int i = 0; i < num_cursos; i++) {
        int aprobados = contar_aprobados_curso(cursos[i]);
        if (aprobados > max_aprobados) {
            max_aprobados = aprobados;
            curso_max = i;
        }
    }
    
    if (curso_max >= 0) {
        printf("\n=== CURSO CON MÁS APROBADOS ===\n");
        printf("Curso: %s\n", cursos[curso_max]->nombre);
        printf("Profesor: %s\n", cursos[curso_max]->profesor);
        printf("Aprobados: %d de %d\n", max_aprobados, cursos[curso_max]->total_inscritos);
    }
}

void menu_listar_todos_alumnos(Alumno** alumnos, int num_alumnos) {
    if (num_alumnos == 0) {
        printf("No hay alumnos registrados.\n");
        return;
    }
    
    printf("\n=== LISTA DE TODOS LOS ALUMNOS ===\n");
    printf("Total de alumnos: %d\n\n", num_alumnos);
    
    for (int i = 0; i < num_alumnos; i++) {
        printf("Alumno %d:\n", i + 1);
        mostrar_alumno(alumnos[i]);
        printf("\n");
    }
}

void manejar_opcion_menu(int opcion, Curso*** cursos, int* num_cursos, 
                         Alumno*** alumnos, int* num_alumnos) {
    switch(opcion) {
        case 1:
            menu_alta_curso(cursos, num_cursos);
            break;
        case 2:
            menu_registrar_alumno(alumnos, num_alumnos);
            break;
        case 3:
            menu_inscribir_alumno(*cursos, *num_cursos, *alumnos, *num_alumnos);
            break;
        case 4:
            menu_listar_alumnos_curso(*cursos, *num_cursos);
            break;
        case 5:
            menu_promedio_curso(*cursos, *num_cursos);
            break;
        case 6:
            menu_generar_boleta(*cursos, *num_cursos, *alumnos, *num_alumnos);
            break;
        case 7:
            menu_listar_todos_alumnos(*alumnos, *num_alumnos);
            break;
        case 8:
            menu_curso_mas_aprobados(*cursos, *num_cursos);
            break;
        default:
            printf("Opción no válida.\n");
    }
}
