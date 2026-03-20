#ifndef ALUMNO_H
#define ALUMNO_H

typedef struct {
    char matricula[15];
    char nombre[30];
    char apellido_p[30];
    char apellido_m[30];
    // quita de aquí
} Alumno;

// Funciones de alumno
Alumno* crear_alumno(const char* matricula, const char* nombre, 
                     const char* ap_p, const char* ap_m);
void destruir_alumno(Alumno* alumno);
void mostrar_alumno(const Alumno* alumno);
char* obtener_nombre_completo(const Alumno* alumno, char* buffer);

#endif
