#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "procesos.h"
#include "memoria.h"
#include "utilidades.h"

struct Particiones *primPar = NULL, *ultPar = NULL;
struct Procesos *primNuevos, *ultNuevos;
struct Procesos *primListos = NULL, *ultListos = NULL;
struct Procesos *primListYsusp = NULL, *ultListYsusp = NULL;
struct Procesos *primTerminados = NULL, *ultTerminados = NULL;

void eliminarDeCola(struct Procesos **prim, char *proc_a_eliminar, int isListos)
{
    struct Procesos *auxProc = *prim;
    struct Procesos *antProc = *prim;

    while (strcmp(auxProc->nombre, proc_a_eliminar) != 0)
    {
        antProc = auxProc;
        auxProc = auxProc->sig;
    };
   
    if (auxProc == *prim)
    {
        *prim = auxProc->sig;
    }
    else
    {
        antProc->sig = auxProc->sig;
    };
    free(auxProc);

    if (isListos) //elimino la particion tambien
    {
        struct Particiones *antPar = primPar;
        struct Particiones *auxPar = primPar->sig;
        while (strcmp(auxPar->proceso, proc_a_eliminar) != 0)
        {
            antPar = auxPar;
            auxPar = auxPar->sig;
        }
        MEMORIA = MEMORIA + auxPar->tam;
    
        strcpy(auxPar->estado, "LIBRE");
        strcpy(auxPar->proceso, "-");
    }
    
}

void agregarACola(int t_actual)
{
    struct Procesos *p = primNuevos;  
    struct Procesos *nuevo;
    //Cuando la cola de nuevos se vacía, p->ta lee una dirección inexistente y el programa se cae
    if (primListos == NULL)
    {
        t_actual = p->ta;
    }
    
    while (p != NULL && p->ta <= t_actual)
    {
        nuevo = malloc(sizeof(struct Procesos));
        nuevo->id = p->id;
        sprintf(nuevo->nombre, p->nombre);
        nuevo->prio = p->prio;
        nuevo->ta = p->ta;
        nuevo->ti = p->ti;
        nuevo->tam = p->tam;
        nuevo->sig = NULL;

        if (p->tam <= MEMORIA)
        {
            if (primListos == NULL)
            {
                primListos = nuevo;
            }
            else
            {
                ultListos->sig = nuevo;
            };
            ultListos = nuevo;
            asignarParticion(p, opM);
            MEMORIA = MEMORIA - p->tam;
        }
        else
        {
            if (primListYsusp == NULL)
            {
                primListYsusp = nuevo;
            }
            else
            {
                ultListYsusp->sig = nuevo;
            };
            ultListYsusp = nuevo;
        };
        //eliminar de la cola de nuevos
        primNuevos = p->sig;
        free(p);

        p = primNuevos;
    }
    
}
