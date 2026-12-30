#ifndef PROCESOS_H
#define PROCESOS_H
struct Particiones
{
    int id;
    int tam;
    char proceso[20]; //nombre del proceso
    char estado[8];
    struct Particiones *sig;
};

struct Procesos
{
    int id;
    char nombre[3];
    int tam;
    int prio;
    int ta;
    int ti;
    struct Procesos *sig;
};

extern struct Particiones *primPar, *ultPar;
extern struct Procesos *primNuevos, *ultNuevos;
extern struct Procesos *primListos, *ultListos;
extern struct Procesos *primListYsusp, *ultListYsusp;
extern struct Procesos *primTerminados, *ultTerminados;

void agregarACola(int *t_actual);
void agregarATerminados(struct Procesos **auxProc);
void unirParticiones(struct Particiones **antPar, struct Particiones **auxPar, struct Particiones **proxPar);
void eliminarParticion(struct Procesos **auxProc, struct Procesos **antProc, char *proc_a_eliminar);
void eliminarDeCola(struct Procesos **prim, char *proc_a_eliminar, int *cantEnTerminados, int isListos);
void admitirSusp();
#endif