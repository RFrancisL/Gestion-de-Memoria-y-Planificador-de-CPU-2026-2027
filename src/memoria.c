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

struct Particiones *Worst_Fit(int tamProc){ //devuelve NULL o una particion
    struct Particiones *p = primPar->sig;
    struct Particiones *worstFit = NULL;

    int diferencia;
    int worstPlace = 0;

    while (p != NULL)
    {
        if (strcmp(p->estado, "LIBRE") == 0 && p->tam >= tamProc)
        {
            diferencia = p->tam - tamProc;
        };
     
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

struct Particiones *Best_Fit(int tamProc){ //devuelve NULL o una particion
    struct Particiones *p = primPar->sig;
    struct Particiones *bestFit = NULL;
    int diferencia;
    int bestPlace = 550;

    while (p != NULL)
    {
        if (strcmp(p->estado, "LIBRE") == 0 && p->tam >= tamProc)
        {   
            diferencia = p->tam - tamProc;
        };
        if (diferencia < bestPlace)
        {
            bestPlace = diferencia;
            bestFit = p;
        }
        p = p->sig;
    };

    if (bestFit == NULL)
    {
        printf("SE PRODUJO FRAGMENTACION EXTERNA");
        return NULL;
    }
    else
    {
        return bestFit;
    };   
    
}

void asignarParticion(struct Procesos *proc, int op){
    struct Particiones *p;
    MEMORIA = MEMORIA - proc->tam;
    int diferencia;
    //EN QUE PARTICION LO UBICO?
    if (op == 1)
    {     
        //EN LA PRIMERA CON SUFICIENTE ESPACIO
        p = First_Fit(proc->tam);          
    }
    else if (op == 2)
    {
        //EN DONDE LA DIFERENCIA DE TAMAÑO ENTRE EL PROCESO Y LA PARTICION SEA MAS GRANDE
        p =  Worst_Fit(proc->tam);
    }
    else
    {
        p = Best_Fit(proc->tam);
    };
    
    if (p != NULL)
    {
        sprintf(p->estado, "OCUPADO");
        p->id = proc->id;
        sprintf(p->proceso, proc->nombre);
        diferencia = p->tam - proc->tam; //PARA CREAR OTRA PARTICION CON EL TAMAÑO SOBRANTE DE LA PARTICION CREADA
        p->tam = proc->tam;
        
        if (diferencia > 0)
        {
            struct Particiones *nuevaPart; //nueva particion debajo de la particion ya creada
            nuevaPart = malloc(sizeof(struct Particiones));
            nuevaPart->id = pos_particion + 1;
            nuevaPart->tam = diferencia;
            sprintf(nuevaPart->proceso, "-");
            sprintf(nuevaPart->estado, "LIBRE");

            if (p->sig == NULL) //despues del ultimo
            {
                nuevaPart->sig = NULL;
                ultPar->sig = nuevaPart;
                ultPar = nuevaPart;
            }
            else //en el medio
            {
                nuevaPart->sig = p->sig;
                p->sig = nuevaPart;
            };
        };
    };
    // else
    // {
    //     agregarACola(proc, &primListYsusp, &ultListYsusp);
    // };
    
};
