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

void agregarACola(int *t_actual) //agrega a las colas de listos y/o listos y suspendidos
{
    struct Procesos *p = primNuevos;  
    struct Procesos *nuevo;
    //Cuando la cola de nuevos se vacía, p->ta lee una dirección inexistente y el programa se cae
    if (primListos == NULL && p != NULL && p->ta > *t_actual)
    {
        *t_actual = p->ta;
    }
    
    while (p != NULL && p->ta <= *t_actual)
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
            if (asignarParticion(p, opM)) //agrega a listos       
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
                MEMORIA = MEMORIA - p->tam;
            }
            else //muestra frag externa y agrega a listos y suspendidos
            {
                printf("Hay memoria suficiente pero el proceso %s no encuentra un hueco que quepa. SE PRODUJO FRAGMENTACION EXTERNA\n", p->nombre);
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
            
        }
        else //agrega a listos y suspendidos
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
        if (primNuevos == ultNuevos) //si no es el ultimo/unico nodo de la cola de nuevos
        {
            primNuevos = NULL;
            ultNuevos = NULL;
            free(p);
            p = NULL;
        }
        else
        {
            primNuevos = p->sig;
            free(p);
            p = primNuevos;
        };

    }
    
}

void agregarATerminados(struct Procesos **auxProc){
    struct Procesos *nuevoT = malloc(sizeof(struct Procesos));
    nuevoT->id = (*auxProc)->id;
    strcpy(nuevoT->nombre, (*auxProc)->nombre);
    nuevoT->prio = (*auxProc)->prio;
    nuevoT->ta = (*auxProc)->ta;
    nuevoT->ti = (*auxProc)->ti;
    nuevoT->tam = (*auxProc)->tam;
    nuevoT->sig = NULL;

    if (primTerminados == NULL)
    {
        primTerminados = nuevoT;
    }
    else
    {
        ultTerminados->sig = nuevoT;
    }
    ultTerminados = nuevoT;      
};

void unirParticiones(struct Particiones **antPar, struct Particiones **auxPar, struct Particiones **proxPar){ //donde en realidad se borra la particion
    MEMORIA = MEMORIA + (*auxPar)->tam;
    strcpy((*auxPar)->estado, "LIBRE");
    strcpy((*auxPar)->proceso, "-");

    if (*proxPar != NULL && strcmp((*proxPar)->estado, "LIBRE") == 0)//en caso de que proxPar sea NULL quiere decir que es la ultima particion. si la particion actual y la siguiente estan libres las uno
    {
        (*auxPar)->tam = (*auxPar)->tam + (*proxPar)->tam;
        if (*proxPar == ultPar) //si el que le sigue a la particion actual es el ultimo
        {
            (*auxPar)->sig = NULL;
            ultPar = (*auxPar);
        }       
        else
        {
            (*auxPar)->sig = (*proxPar)->sig;
        };
        free(*proxPar);
    };

    if (strcmp((*antPar)->estado, "LIBRE") == 0)//si la particion actual y la anterior estan libres las uno
    {
        (*antPar)->tam = (*antPar)->tam + (*auxPar)->tam;
        if (*auxPar == ultPar) //es la ultima particion?
        {
            (*antPar)->sig = NULL;
            ultPar = *antPar;   
        }
        else
        {
            (*antPar)->sig = (*auxPar)->sig;
        };        
        free(*auxPar);
    };


}

void eliminarParticion(char *proc_a_eliminar){

    struct Particiones *antPar = primPar;
    struct Particiones *auxPar = primPar->sig;
    struct Particiones *proxPar = auxPar->sig;
    
    while (auxPar != NULL && proxPar != NULL && strcmp(auxPar->proceso, proc_a_eliminar) != 0) //busco la particion a eliminar
    {
        antPar = auxPar;
        auxPar = auxPar->sig;
        proxPar = proxPar->sig;        
    };

    if (auxPar == ultPar) //salio del while por la condicion de proxPar == NULL
    {
        if (strcmp(auxPar->proceso, proc_a_eliminar) == 0)//encontro el proceso que debe eliminar?
        {
            unirParticiones(&antPar, &auxPar, &proxPar);
        }       
    }
    else //encontro el proceso antes de llegar al ultimo
    {
        unirParticiones(&antPar, &auxPar, &proxPar);             
    };
}

void eliminarDeCola(struct Procesos **prim, struct Procesos **ult, char *proc_a_eliminar, int *cantEnTerminados, int isListos) //elimina de listos o de listos y suspendidos
{
    struct Procesos *auxProc = *prim;
    struct Procesos *antProc = *prim;

    while (auxProc != NULL && strcmp(auxProc->nombre, proc_a_eliminar) != 0)
    {
        antProc = auxProc;
        auxProc = auxProc->sig;
    };
   
    if (auxProc == NULL) //el proceso no existe
    {
        return;
    }  //PROCESO A CONECTAR LOS PUNTEROS
    else if (*prim == *ult)
    {
        *prim = NULL;
        *ult = NULL;
    }
    else if (auxProc == *prim) //elimino el primero
    {
        *prim = auxProc->sig;
    }
    else if (auxProc == *ult) //elimino el ultimo
    {
        antProc->sig = NULL;
        *ult = antProc;
    }
    else
    {
        antProc->sig = auxProc->sig;
    };

    if (isListos) //elimino la particion tambien y agrego a terminados
    {
        eliminarParticion(proc_a_eliminar);
        agregarATerminados(&auxProc);  
        *cantEnTerminados = *cantEnTerminados + 1;
    };
    free(auxProc);
}

void admitirSusp()
{
    struct Procesos *p = primListYsusp;  
    struct Procesos *nuevo;
    
    while (p != NULL)
    {
        if (p->tam <= MEMORIA)
        {
            if (asignarParticion(p, opM)) //ingresan a listos los que estaban el listos y suspendidos
            {
                nuevo = malloc(sizeof(struct Procesos));
                nuevo->id = p->id;
                sprintf(nuevo->nombre, p->nombre);
                nuevo->prio = p->prio;
                nuevo->ta = p->ta;
                nuevo->ti = p->ti;
                nuevo->tam = p->tam;
                nuevo->sig = NULL;
    
                if (primListos == NULL)
                {
                    primListos = nuevo;
                }
                else
                {
                    ultListos->sig = nuevo;
                };
                ultListos = nuevo;
                MEMORIA = MEMORIA - p->tam;
                //eliminar de la cola de nuevos
                eliminarDeCola(&primListYsusp, &ultListYsusp, nuevo->nombre, &cantEnTerminados, 0);
                p = primListYsusp;
            }
            else
            {
                printf("Hay memoria suficiente pero el proceso %s no encuentra un hueco que quepa. SE PRODUJO FRAGMENTACION EXTERNA\n", p->nombre);
                if (p == ultListYsusp)
                {
                    break; //finaliza inmediatamente el ciclo
                }
                else
                {
                    p = p->sig;
                    continue; //interrumpe la iteración actual y salta a la siguiente iteración
                };
                
            };
            
        }
        else
        {
            p = p->sig;
        };
        
    }
    
}
