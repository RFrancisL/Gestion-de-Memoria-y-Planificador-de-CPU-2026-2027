#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "memoria.h"
#include "procesos.h"
#include "utilidades.h"
#include "planificacion.h"
int opM, opP;
void menu(){
    printf("-------------------------------------------------------------------\n");
    printf("BIENVENIDO A GESTION DE MEMORIA Y PLANIFICADOR DE CPU 2026/2027\n");
    printf("-------------------------------------------------------------------\n");
    printf("Ingrese una opcion para la Gestion de Memoria:\n");
    printf("OPCION 1. Gestion de Memoria tipo First-Fit\n");
    printf("OPCION 2. Gestion de Memoria tipo Worst-Fit\n");
    printf("OPCION 3. Gestion de Memoria tipo Best-Fit\n");
    scanf("%i",&opM);
    fflush(stdin);
    printf("Ingrese una opcion para la Planificacion de CPU:\n");
    printf("OPCION 1. Planificacion FCFS (First Come First Served)\n");
    printf("OPCION 2. Planificacion SJF (Short Job First)\n");
    printf("OPCION 3. Planificacion SRTF (Short Remaining Time First)\n");
    printf("OPCION 4. Planificacion POR PRIORIDAD\n");
    printf("OPCION 5. Planificacion ROUND-ROBIN (o POR TURNOS)\n");
    printf("OPCION 6. Planificacion COLAS MULTINIVEL\n");
    printf("OPCION 7. Planificacion COLAS MULTINIVEL RETROALIMENTADAS\n");
    scanf("%i",&opP);
    fflush(stdin);
}

void mostrarProcesosNuevos(){
    struct Procesos *p = primNuevos;
    printf("-- TIEMPO (t): %i --\n", t);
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
    printf("------------------------------------------------\n");
    printf("\n-- TIEMPO (t): %i --\n", t);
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
        p->ti
        );
        p = p->sig;
    };
    printf("-- MEMORIA DISPONIBLE: %iK --\n", MEMORIA);
    printf("-- CPU: %s --\n",procesoEnEjecucion);
    printf("-- TIEMPO RESTANTE: %i --\n", t_restante);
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
        printf("%-10s %-10d %-10d %-10d %-10d\n",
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
    strcpy(nuevo->nombre, "P0");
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


/*
    CORREGIR LOS ERRORES QUE MARCA CLAUDE
*/
void iniciarSimulacion(int op){
    //creo los punteros para que asi no se creen dentro del ciclo
    struct Procesos *p; //para recorrer la lista
    struct Procesos *nuevo_proc_ej; //para hallar el nodo del proceso que se esta ejecutando
    struct Procesos *proceso_ej; //nodo del proceso en ejecucion
    int menor;
    int quantum = -1;

    while (cantEnTerminados < 10)
    {
        agregarACola(&t); //relleno las listas de listos y listos/susp
        
        if (primListos != NULL)
        {
            if (op == 1) //FCFS
            {
                t_restante = primListos->ti;
                strcpy(procesoEnEjecucion,primListos->nombre);
                FCFS(&t, &t_restante);
            }
            else if (op == 2) //SJF
            {          
                //busca el proceso con menor ti
                p = primListos;
                nuevo_proc_ej = primListos;
                menor = p->ti;
                while (p != NULL && t >= p->ta)
                {
                    if (menor > p->ti)
                    {
                        menor = p->ti;
                        nuevo_proc_ej = p;
                    }
                    p = p->sig;     
                }
                
                t_restante = nuevo_proc_ej->ti;
                strcpy(procesoEnEjecucion, nuevo_proc_ej->nombre);
                FCFS(&t, &t_restante);
            }
            else if (op == 3)//SRTF
            {
                SRTF(&nuevo_proc_ej, &proceso_ej ,&p, procesoEnEjecucion, menor, &t, &t_restante, 0);
            }
            else if (op == 4) //POR PRIORIDAD
            {       
                SRTF(&nuevo_proc_ej, &proceso_ej ,&p, procesoEnEjecucion, menor, &t, &t_restante, 1);     
            }
            else if (op == 5) //ROUND-ROBIN
            {
                if (quantum == -1)
                {
                    quantum = 0;
                    p = primNuevos;
        
                    while (p != NULL)
                    {
                        quantum = quantum + p->ti;
                        p = p->sig;
                    };

                    p = primListos; //esto es porque en agregarColas se eliminan procesos de nuevos
                    while (p != NULL)
                    {
                        quantum = quantum + p->ti;
                        p = p->sig;
                    };

                    quantum = quantum / 10;
                    printf("-- VALOR DEL CUANTUM: q = %i --\n", quantum);
                };
                
                t_restante = primListos->ti;
                strcpy(procesoEnEjecucion, primListos->nombre);
                ROUND_ROBIN(quantum, &t, &t_restante, procesoEnEjecucion);  
            };
                  
            eliminarDeCola(&primListos, &ultListos, procesoEnEjecucion, &cantEnTerminados, 1);
            admitirSusp();
            mostrarProcesosListos();
            mostrarParticiones();
            printf("\nCantidad de procesos terminados: %i \n", cantEnTerminados);
            mostrarProcesosTerminados();
        }
        else
        {
            admitirSusp();
            t = t + 1;
        };
            
    };
    printf("\n SIMULACION FINALIZADA EXITOSAMENTE! \n");    
}