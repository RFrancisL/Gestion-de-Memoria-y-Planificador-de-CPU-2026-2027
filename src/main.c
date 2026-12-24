#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "procesos.h"
#include "memoria.h"
#include "utilidades.h"


int main(){

    struct Particiones *so;
    so = malloc(sizeof(struct Particiones));
    so->id = 0;
    so->tam = 100;
    sprintf(so->proceso, "SO");
    sprintf(so->estado, "OCUPADO");
    so->sig = NULL;
    primPar = so;
    ultPar = so;
    pos_particion++;

    MEMORIA = MEMORIA - so->tam;

    struct Particiones *nuevaPart; //nueva particion
    nuevaPart = malloc(sizeof(struct Particiones));
    nuevaPart->id = 1;
    nuevaPart->tam = MEMORIA;
    sprintf(nuevaPart->proceso, "-");
    sprintf(nuevaPart->estado, "LIBRE");
    nuevaPart->sig = NULL;
    ultPar->sig = nuevaPart;
    ultPar = nuevaPart;

    sprintf(procesoEnEjecucion, "OCIOSA");
    cargarNuevosDemo();
    t = 0;
    printf("-------------------------------------------------------------------\n");
    printf("BIENVENIDO A GESTION DE MEMORIA Y PLANIFICADOR DE CPU 2026/2027\n");
    printf("-------------------------------------------------------------------\n");
    printf("Ingrese una opcion para la gestion de memoria:\n");
    printf("OPCION 1. Gestion de Memoria tipo First-Fit\n");
    printf("OPCION 2. Gestion de Memoria tipo Worst-Fit\n");
    scanf("%i",&op);
    fflush(stdin);
    mostrarProcesosNuevos();

    struct Procesos *p = primNuevos; 
    sprintf(procesoEnEjecucion, p->nombre);
    t_restante = p->ti;
    t = p->ta; 
    while (t >= p->ta) //SE AGREGA A LAS COLAS DE LISTOS Y LISTOS/SUSPENDIDOS
    {
        if (p->tam <= MEMORIA)
        {
            agregarACola(p, &primListos, &ultListos); //agrego a la cola de listos 
            asignarParticion(p, op); //se le asigna particion
        }
        else
        {
            agregarACola(p, &primListYsusp, &ultListYsusp); //agrego a la cola de listos y suspendidos
        }
            
        //eliminar de la cola de nuevos
        primNuevos = p->sig;
        free(p);

        p = primNuevos;
    };
    
    //struct Procesos *p_listos;

    while (cantEnTerminados < 3)
    {
        while (t >= p->ta) //SE AGREGA A LAS COLAS DE LISTOS Y LISTOS/SUSPENDIDOS
        {
            if (p->tam <= MEMORIA)
            {
                agregarACola(p, &primListos, &ultListos); //agrego a la cola de listos 
                asignarParticion(p, op); //se le asigna particion
            }
            else
            {
                agregarACola(p, &primListYsusp, &ultListYsusp); //agrego a la cola de listos y suspendidos
            }
            
            //eliminar de la cola de nuevos
            primNuevos = p->sig;
            free(p);

            p = primNuevos;
        };
        
        if (t_restante == 0)
        {
            agregarACola(primListos, &primTerminados, &ultTerminados);
            cantEnTerminados++;
            
            //a priori FCFS
            eliminarDeCola(&primListos, &primPar, procesoEnEjecucion);
            sprintf(procesoEnEjecucion, primListos->nombre);
            t_restante = primListos->ti;
            printf("SE PASA A EJECUTAR EL PROCESO, %s \n", procesoEnEjecucion);
        };
        mostrarParticiones();
        mostrarProcesosListos();
        
        if (primTerminados != NULL)
        {
            mostrarProcesosTerminados();
        };
    
        if (primListYsusp != NULL)
        {
            mostrarProcesosListYsusp();
        };
        
        t++;
        t_restante--;
        getch();
    }

}
