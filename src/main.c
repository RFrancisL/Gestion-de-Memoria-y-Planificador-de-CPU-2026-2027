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
    primPar->sig = nuevaPart;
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
    printf("OPCION 3. Gestion de Memoria tipo Best-Fit\n");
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
    
    //PENDIENTE: CORREGIR EN CASO DE QUE VARIOS O TODOS LOS PROCESOS LLEGUEN AL MISMO TIEMPO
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
            MEMORIA = MEMORIA + primListos->tam;
            agregarACola(primListos, &primTerminados, &ultTerminados); //agrego a la cola de terminados
            cantEnTerminados++;
            //PENDIENTE: RESTAURAR PARTICION CUANDO SE ELIMINA EL PROCESO DE LA COLA LISTOS Y DE LA COLA DE PARTICIONES
            //a priori FCFS
            eliminarDeCola(&primListos, &primPar, procesoEnEjecucion); //elimino de la cola de listos
            sprintf(procesoEnEjecucion, primListos->nombre);
            t_restante = primListos->ti;
            printf("SE PASA A EJECUTAR EL PROCESO, %s \n", procesoEnEjecucion);
        };
        mostrarParticiones();
        getch();
        mostrarProcesosListos();
        
        if (primListYsusp != NULL)
        {
            mostrarProcesosListYsusp();
        };

        if (primTerminados != NULL)
        {
            mostrarProcesosTerminados();
        };
        
        t++;
        t_restante--;
    }

}
