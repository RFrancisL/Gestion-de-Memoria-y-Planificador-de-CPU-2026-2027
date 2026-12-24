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

void agregarACola(struct Procesos *proc, struct Procesos **prim, struct Procesos **ult);
void eliminarDeCola(struct Procesos **prim, struct Particiones **primP, char *proc_a_eliminar);

#endif