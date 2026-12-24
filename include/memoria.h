#ifndef MEMORIA_H
#define MEMORIA_H
#include "procesos.h"

extern int MEMORIA;
//extern int listos;
//extern int listosYsusp;
extern int terminados;
extern int pos_particion;
extern int cantEnTerminados;
extern int t;
extern int t_restante;
extern int op;
extern char procesoEnEjecucion[10];

struct Particiones *First_Fit(int tamProc);
struct Particiones *Worst_Fit(int tamProc);
struct Particiones *Best_Fit(int tamProc);
void asignarParticion(struct Procesos *proc, int op);

#endif