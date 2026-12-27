#ifndef UTILIDADES_H
#define UTILIDADES_H
extern int opM, opP;
//extern int opP;

void menu();
void iniciarSimulacion(int op);
void mostrarProcesosNuevos();
void mostrarProcesosListos(char *procesoEnEjecucion);
void mostrarProcesosListYsusp();
void mostrarProcesosTerminados();
void mostrarParticiones();
void cargarNuevosDemo();
#endif