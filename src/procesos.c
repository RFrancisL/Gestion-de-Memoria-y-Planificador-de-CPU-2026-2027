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

void eliminarDeCola(struct Procesos **prim, char *proc_a_eliminar, int *cantEnTerminados ,int isListos)
{
    struct Procesos *auxProc = *prim;
    struct Procesos *antProc = *prim;

    while (strcmp(auxProc->nombre, proc_a_eliminar) != 0 && auxProc != NULL)
    {
        antProc = auxProc;
        auxProc = auxProc->sig;
    };
   
    if (auxProc == NULL) //el proceso no existe
    {
        return;
    }  
    else if (auxProc == *prim)
    {
        *prim = auxProc->sig;
    }
    else
    {
        antProc->sig = auxProc->sig;
    };

    if (isListos) //elimino la particion tambien y agrego a terminados
    {
        struct Particiones *antPar = primPar;
        struct Particiones *auxPar = primPar->sig;
        struct Particiones *proxPar = auxPar->sig;
        while (strcmp(auxPar->proceso, proc_a_eliminar) != 0 && proxPar != NULL)
        {
            antPar = auxPar;
            auxPar = auxPar->sig;
            proxPar = proxPar->sig;
            
        };

        if (auxPar == ultPar) //salio del while por la condicion de proxPar == NULL
        {
            if (strcmp(auxPar->proceso, proc_a_eliminar) == 0)//encontro el proceso que debe eliminar?
            {
                MEMORIA = MEMORIA + auxPar->tam;
                strcpy(auxPar->estado, "LIBRE");
                strcpy(auxPar->proceso, "-");
                if (strcmp(antPar->estado, "LIBRE") == 0)//si la particion actual y la anterior estan libres las uno
                {
                    antPar->tam = antPar->tam + ultPar->tam;
                    antPar->sig = NULL;
                    ultPar = antPar;   
                };  
                struct Procesos *nuevoT = malloc(sizeof(struct Procesos));
                nuevoT->id = auxProc->id;
                strcpy(nuevoT->nombre, auxProc->nombre);
                nuevoT->prio = auxProc->prio;
                nuevoT->ta = auxProc->ta;
                nuevoT->ti = auxProc->ti;
                nuevoT->tam = auxProc->tam;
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
                *cantEnTerminados = *cantEnTerminados + 1;
                free(auxProc);

            }
           
        }
        else //encontro el proceso antes de llegar al ultimo
        {
            MEMORIA = MEMORIA + auxPar->tam;
            strcpy(auxPar->estado, "LIBRE");
            strcpy(auxPar->proceso, "-");
            if (strcmp(proxPar->estado, "LIBRE") == 0)//si la particion actual y la siguiente estan libres las uno
            {
                if (proxPar == ultPar) //si el que le sigue a la particion actual es el ultimo
                {
                    auxPar->tam = auxPar->tam + ultPar->tam;
                    auxPar->sig = NULL;
                    ultPar = auxPar;
                }
                else
                {
                    auxPar->tam = auxPar->tam + proxPar->tam;
                    auxPar->sig = proxPar->sig;
                };
                
            };

            if (strcmp(antPar->estado, "LIBRE") == 0)//si la particion actual y la anterior estan libres las uno
            {
                antPar->tam = antPar->tam + ultPar->tam;
                antPar->sig = NULL;
                ultPar = antPar;   
            }; 
            struct Procesos *nuevoT = malloc(sizeof(struct Procesos));
            nuevoT->id = auxProc->id;
            strcpy(nuevoT->nombre, auxProc->nombre);
            nuevoT->prio = auxProc->prio;
            nuevoT->ta = auxProc->ta;
            nuevoT->ti = auxProc->ti;
            nuevoT->tam = auxProc->tam;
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
            *cantEnTerminados = *cantEnTerminados + 1;

            free(auxProc);
            
        };
    
    };

    
}

void agregarACola(int *t_actual)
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
            if (asignarParticion(p, opM))           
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
            else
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

void admitirSusp()
{
    struct Procesos *p = primListYsusp;  
    struct Procesos *nuevo;
    
    while (p != NULL && p->tam <= MEMORIA)
    {
        if (asignarParticion(p, opM))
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
            eliminarDeCola(&primListYsusp, nuevo->nombre, &cantEnTerminados, 0);
            p = primListYsusp;
        }
        else
        {
            printf("Hay memoria suficiente pero el proceso %s no encuentra un hueco que quepa. SE PRODUJO FRAGMENTACION EXTERNA\n", p->nombre);
            if (p == ultListYsusp)
            {
                break;
            }
            else
            {
                p = p->sig;
                continue;
            };
            
        };
        
    };
    
}
