#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "memoria.h"
#include "procesos.h"
#include "utilidades.h"

void mostrarProcesosNuevos(){
    struct Procesos *p = primNuevos;
    printf("TIEMPO t = %i\n", t);
    printf("CPU: %s \n", procesoEnEjecucion);
    printf("COLA DE NUEVOS:\n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "NOMBRE", "TAM", "PRIORIDAD", "TA", "TI");
    printf("------------------------------------------------\n");
    while (p != NULL)
    {
        printf("%-10s %-10d %-10d %-10d %-10d \n",
        p->nombre,
        p->tam,
        p->prio,
        p->ta,
        p->ti
        );
        p = p->sig;
    };
};

void mostrarProcesosListos(){
    struct Procesos *p = primListos;
    
    printf("\nCOLA DE LISTOS:\n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "NOMBRE", "TAM", "PRIORIDAD", "TA", "TI");
    printf("------------------------------------------------\n");
    while (p != NULL)
    {
        printf("%-10s %-10d %-10d %-10d %-10d \n",
        p->nombre,
        p->tam,
        p->prio,
        p->ta,
        t_restante
        );
        p = p->sig;
    };
    printf("MEMORIA DISPONIBLE: %iK\n", MEMORIA);
    printf("t = %i\n",t);
    printf("CPU: %s\n",procesoEnEjecucion);
    printf("TIEMPO RESTANTE: %i\n", t_restante);
};

void mostrarProcesosListYsusp(){
    struct Procesos *p = primListYsusp;
    printf("\nCOLA DE LISTOS Y SUSPENDIDOS:\n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "NOMBRE", "TAM", "PRIORIDAD", "TA", "TI");
    printf("------------------------------------------------\n");
    while (p != NULL)
    {
        printf("%-10s %-10d %-10d %-10d %-10d \n",
        p->nombre,
        p->tam,
        p->prio,
        p->ta,
        p->ti
        );
        p = p->sig;
    };
};

void mostrarProcesosTerminados(){
    struct Procesos *p = primTerminados;
    printf("\nCOLA DE TERMINADOS:\n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "NOMBRE", "TAM", "PRIORIDAD", "TA", "TI");
    printf("------------------------------------------------\n");
    while (p != NULL)
    {
        printf("%-10s %-10d %-10d %-10d %-10d \n",
        p->nombre,
        p->tam,
        p->prio,
        p->ta,
        p->ti
        );
        p = p->sig;
    };
};

void mostrarParticiones(){
    struct Particiones *p = primPar;

    printf("\nPARTICIONES: \n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s\n", "ID", "TAM", "PROCESO", "ESTADO");
    printf("------------------------------------------------\n");
    while (p != NULL)
    {
        printf("%-10d %-10d %-10s %-10s\n",
            p->id,
            p->tam,
            p->proceso,
            p->estado
        );
        p = p->sig;
    };      
};

void cargarNuevosDemo(){
    struct Procesos *nuevo;
    nuevo = malloc(sizeof(struct Procesos));
    srand(time(NULL));

    nuevo->id = 0;
    sprintf(nuevo->nombre, "P0");
    nuevo->tam = rand() % (450 - 10 + 1) + 10;
    nuevo->prio = rand() % (10 - 1 + 1) + 1;
    nuevo->ta = rand() % (3 - 0 + 1) + 0;
    nuevo->ti = rand() % (3 - 1 + 1) + 1;
    nuevo->sig = NULL;
    
    primNuevos = nuevo; 
    ultNuevos = nuevo;

    struct Procesos *aux = primNuevos;
    for (int i = 1; i < 10; i++)
    {
        struct Procesos *nuevo;
        nuevo = malloc(sizeof(struct Procesos));

        nuevo->id = i;
        sprintf(nuevo->nombre, "P%d", i);
        nuevo->tam = rand() % (450 - 10 + 1) + 10;
        nuevo->prio = rand() % (10 - 1 + 1) + 1;
        nuevo->ta = rand() % (3 - 0 + 1) + 0;
        while (nuevo->ta < aux->ta)
        {
            nuevo->ta = rand() % (3 - 0 + 1) + 0;
        }
        
        nuevo->ti = rand() % (3 - 1 + 1) + 1;
        nuevo->sig = NULL;

        ultNuevos->sig = nuevo;
        ultNuevos = nuevo;
        aux = aux->sig;
    };
}
