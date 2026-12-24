#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memoria.h"
#include "procesos.h"

int MEMORIA = 550;
//int listos = 0;
//int listosYsusp = 0;
int terminados = 0;
int pos_particion = 2;
int cantEnTerminados = 0;
int t = 0;
int t_restante = 0;
int op;
char procesoEnEjecucion[10];
// En vez de que First_Fit y Worst_Fit toquen la lista, que solo encuentren y devuelvan la partición elegida (o NULL si ninguna sirve (PARTICION EXTERNA)). 
// Después asignarParticion la ocupa y, si sobra espacio, crea una libre con el resto.
struct Particiones *First_Fit(int tamProc){ //devuelve NULL o una particion
    struct Particiones *p = primPar->sig;
    struct Particiones *firstFit = NULL;

    while (p != NULL && strcmp(p->estado, "LIBRE") != 0 && p->tam < tamProc)
    {
        p = p->sig;
    };
    firstFit = p;

    if (firstFit == NULL)
    {
        printf("SE PRODUJO FRAGMENTACION EXTERNA");
        return NULL;
    }
    else
    {
        return firstFit;
    };    
}

struct Particiones *Worst_Fit(int tamProc){ //devielve NULL o una particion
    struct Particiones *p = primPar->sig;
    struct Particiones *worstFit = NULL;

    int tamPar, diferencia;
    int worstPlace = 0;

    while (p != NULL)
    {
        if (strcmp(p->estado, "LIBRE") == 0 && p->tam >= tamProc)
        {
            tamPar = p->tam;
        };

        diferencia = tamProc - tamPar;
        
        if (diferencia > worstPlace)
        {
            worstPlace = diferencia;
            worstFit = p;
        };
        
        p = p->sig;
    };  

    if (worstFit == NULL)
    {
        printf("SE PRODUJO FRAGMENTACION EXTERNA");
        return NULL;
    }
    else
    {
        return worstFit;
    };    
}

void asignarParticion(struct Procesos *proc, int op){
    int tamParticion;
    struct Particiones *nuevoProc;
    nuevoProc = malloc(sizeof(struct Particiones));
    nuevoProc->id = pos_particion;
    nuevoProc->tam = proc->tam;
    sprintf(nuevoProc->proceso, proc->nombre);
    sprintf(nuevoProc->estado, "OCUPADO");

    MEMORIA = MEMORIA - nuevoProc->tam;
    if (op == 1)
    {      
        nuevoProc = First_Fit(nuevoProc->tam);
    }
    else 
    {
        nuevoProc = Worst_Fit(nuevoProc->tam);
    };

    if (nuevoProc != NULL)
    {
        pos_particion++;
        tamParticion = proc->tam - nuevoProc->tam;
        if (tamParticion > 0)
        {
            struct Particiones *nuevaPart; //nueva particion debajo del proceso
            nuevaPart = malloc(sizeof(struct Particiones));
            nuevaPart->id = pos_particion;
            nuevaPart->tam = tamParticion;
            sprintf(nuevaPart->proceso, "-");
            sprintf(nuevaPart->estado, "LIBRE");
            
            if (nuevoProc == ultPar) //despues del ultimo
            {
                nuevaPart->sig = NULL;
                ultPar->sig = nuevaPart;
                ultPar = nuevaPart;
            }
            else //en el medio
            {
                nuevaPart->sig = nuevoProc->sig;
                nuevoProc->sig = nuevaPart;
            };
        };
        
    }
    else 
    {
        agregarACola(proc, &primListYsusp, &ultListYsusp);
    };
    
    
};
