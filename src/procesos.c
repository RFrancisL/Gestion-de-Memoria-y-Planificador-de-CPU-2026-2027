#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "procesos.h"

struct Particiones *primPar = NULL, *ultPar = NULL;
struct Procesos *primNuevos, *ultNuevos;
struct Procesos *primListos = NULL, *ultListos = NULL;
struct Procesos *primListYsusp = NULL, *ultListYsusp = NULL;
struct Procesos *primTerminados = NULL, *ultTerminados = NULL;

void eliminarDeCola(struct Procesos **prim, struct Particiones **primP, char *proc_a_eliminar)
{
    struct Procesos *auxProc = *prim;
    struct Procesos *antProc = *prim;

    struct Particiones *antPar = *primP;
    struct Particiones *auxPar = *primP;

    while (strcmp(auxProc->nombre, proc_a_eliminar) != 0)
    {
        antProc = auxProc;
        auxProc = auxProc->sig;
    };

    while (strcmp(auxPar->proceso, proc_a_eliminar) != 0)
    {
        antPar = auxPar;
        auxPar = auxPar->sig;
    }
    
    if (auxProc == *prim)
    {
        *prim = auxProc->sig;
    }
    else
    {
        antProc->sig = auxProc->sig;
    };

    if (auxPar == *primP)
    {
        *primP = auxPar->sig;
    }
    else
    {
        antPar->sig = auxPar->sig;
    };

    free(auxProc);
    free(auxPar);
}

void agregarACola(struct Procesos *proc, 
    struct Procesos **prim, 
    struct Procesos **ult)
{
    struct Procesos *nuevo;
    nuevo = malloc(sizeof(struct Procesos));

    nuevo->id = proc->id;
    sprintf(nuevo->nombre, proc->nombre);
    nuevo->prio = proc->prio;
    nuevo->ta = proc->ta;
    nuevo->ti = proc->ti;
    nuevo->tam = proc->tam;
    nuevo->sig = NULL;

    if (*prim == NULL)
    {
        *prim = nuevo;
    }
    else
    {
        (*ult)->sig = nuevo;
    };
    *ult = nuevo;
}
