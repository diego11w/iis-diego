#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/menu.h"
#include "../include/archivos.h"
#include "../include/curso.h"

// Prototipo de la función de pruebas
void ejecutar_pruebas();

int main(int argc, char* argv[]) {
    // Verificar si se solicita ejecutar pruebas
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        ejecutar_pruebas();
        return 0;
    }
    
    Curso** cursos = NULL;
    Alumno** alumnos = NULL;
    int num_cursos = 0, num_alumnos = 0;
    int opcion;
    
    // Cargar estado inicial desde archivos
    printf("Cargando estado del sistema...\n");
    cargar_estado_inicial(&cursos, &num_cursos, &alumnos, &num_alumnos);
    printf("Sistema cargado: %d cursos, %d alumnos\n", num_cursos, num_alumnos);
    
    do {
        mostrar_menu_principal();
        scanf("%d", &opcion);
        
        if (opcion >= 1 && opcion <= 8) {
            manejar_opcion_menu(opcion, &cursos, &num_cursos, &alumnos, &num_alumnos);
        } else if (opcion == 9) {
            ejecutar_pruebas();
        } else if (opcion != 0) {
            printf("Opción no válida.\n");
        }
        
    } while (opcion != 0);
    
    // Guardar estado antes de salir
    printf("\nGuardando estado del sistema...\n");
    if (guardar_estado_sistema(cursos, num_cursos, alumnos, num_alumnos)) {
        printf("Estado guardado exitosamente.\n");
    } else {
        printf("Error al guardar el estado.\n");
    }
    
    // Liberar memoria
    for (int i = 0; i < num_alumnos; i++) {
        destruir_alumno(alumnos[i]);
    }
    free(alumnos);
    
    for (int i = 0; i < num_cursos; i++) {
        destruir_curso(cursos[i]);
    }
    free(cursos);
    
    printf("¡Hasta luego!\n");
    return 0;
}

void ejecutar_pruebas() {
    printf("\n=== EJECUTANDO PRUEBAS ===\n");
    
    // Prueba 1: Crear alumno
    printf("\nPrueba 1: Crear alumno\n");
    Alumno* a1 = crear_alumno("A001", "Juan", "Pérez", "García");
    if (a1 != NULL) {
        printf("✓ Alumno creado exitosamente\n");
        mostrar_alumno(a1);
    } else {
        printf("✗ Error al crear alumno\n");
    }
    
    // Prueba 2: Crear curso
    printf("\nPrueba 2: Crear curso\n");
    Curso* c1 = crear_curso("Matemáticas", "Dr. López", 101);
    if (c1 != NULL) {
        printf("✓ Curso creado exitosamente\n");
        printf("Curso: %s, Profesor: %s\n", c1->nombre, c1->profesor);
    } else {
        printf("✗ Error al crear curso\n");
    }
    
    // Prueba 3: Inscribir alumno
    printf("\nPrueba 3: Inscribir alumno con calificación 8.5\n");
    if (inscribir_alumno(c1, a1, 8.5)) {
        printf("✓ Alumno inscrito exitosamente\n");
        printf("Total inscritos: %d\n", c1->total_inscritos);
    } else {
        printf("✗ Error al inscribir alumno\n");
    }
    
    // Prueba 4: Listar alumnos
    printf("\nPrueba 4: Listar alumnos del curso\n");
    listar_alumnos_curso(c1);
    
    // Prueba 5: Calcular promedio
    printf("\nPrueba 5: Calcular promedio del curso\n");
    float prom = calcular_promedio_curso(c1);
    printf("Promedio: %.2f\n", prom);
    
    // Prueba 6: Contar aprobados
    printf("\nPrueba 6: Contar aprobados\n");
    int aprobados = contar_aprobados_curso(c1);
    printf("Aprobados: %d\n", aprobados);
    
    // Prueba 7: Buscar inscripción
    printf("\nPrueba 7: Buscar inscripción en curso\n");
    Inscripcion* encontrado = buscar_inscripcion(c1, "A001");
    if (encontrado != NULL) {
        printf("✓ Inscripción encontrada\n");
        printf("Alumno: %s, Calificación: %.2f\n", 
               encontrado->alumno->nombre,
               encontrado->calificacion);
    } else {
        printf("✗ Inscripción no encontrada\n");
    }
    
    // Prueba 8: Obtener nombre completo
    printf("\nPrueba 8: Obtener nombre completo\n");
    char nombre_completo[100];
    obtener_nombre_completo(a1, nombre_completo);
    printf("Nombre completo: %s\n", nombre_completo);
    
    // Prueba 9: Actualizar calificación
    printf("\nPrueba 9: Actualizar calificación a 9.0\n");
    if (actualizar_calificacion(c1, "A001", 9.0)) {
        printf("✓ Calificación actualizada\n");
        Inscripcion* ins2 = buscar_inscripcion(c1, "A001");
        printf("Nueva calificación: %.2f\n", ins2->calificacion);
    } else {
        printf("✗ Error al actualizar calificación\n");
    }
    
    // Prueba 10: Eliminar alumno del curso
    printf("\nPrueba 10: Eliminar alumno del curso\n");
    if (eliminar_alumno_curso(c1, "A001")) {
        printf("✓ Alumno eliminado exitosamente\n");
        printf("Total inscritos después de eliminar: %d\n", c1->total_inscritos);
    } else {
        printf("✗ Error al eliminar alumno\n");
    }
    
    // Liberar memoria de prueba
    destruir_alumno(a1);
    destruir_curso(c1);
    
    printf("\n=== PRUEBAS COMPLETADAS ===\n");
    
    // Pausa para ver los resultados
    printf("\nPresione Enter para continuar...");
    while(getchar() != '\n');
    getchar();
}
