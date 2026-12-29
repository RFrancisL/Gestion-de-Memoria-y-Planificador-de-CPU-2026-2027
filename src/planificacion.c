#include <stdio.h>
#include <conio.h>
#include <string.h>
#include "memoria.h"
#include "procesos.h"
#include "utilidades.h"

void FCFS(int *t_actual, int *t_restante){
    while (*t_restante > 0)
    {           
        mostrarProcesosListos();
        mostrarParticiones();
        getch();
                    
        if (primListYsusp != NULL)
        {
            mostrarProcesosListYsusp();
        };
        
        *t_actual = *t_actual + 1;
        *t_restante = *t_restante - 1;
        admitirSusp();
        agregarACola(&(*t_actual));
    };
}

void SRTF(struct Procesos **nuevo_proc_ej, 
    struct Procesos **proceso_ej,
    struct Procesos **p,
    char *procesoEnEjecucion,
    int menor,
    int *t_actual,
    int *t_restante,
    int planificacion)
{
    *proceso_ej = primListos;
    *nuevo_proc_ej = primListos;
    strcpy(procesoEnEjecucion, (*proceso_ej)->nombre);
    if (planificacion == 0)
    {
        menor = primListos->ti;
    }
    else
    {
        menor = primListos->prio;
    }
    *t_restante = primListos->ti;
    while (*t_restante > 0)
    {           
        *p = primListos;
        while (*p != NULL)
        {
            if (planificacion == 0)//srtf
            {
                if (menor > (*p)->ti) //busco el proceso con menor ti
                {
                    menor = (*p)->ti;
                    //guardo el proceso
                    *nuevo_proc_ej = *p;
                };
                
            }
            else
            {
                if (menor > (*p)->prio) //busco el proceso con mayor prio
                {
                    menor = (*p)->prio;
                    //guardo el proceso
                    *nuevo_proc_ej = *p;
                };
            };
            
            *p = (*p)->sig;
        };
        
        if (strcmp(procesoEnEjecucion, (*nuevo_proc_ej)->nombre) != 0) //si el proceso en ejecucion es diferente al hallado en el while entonces hay expropiacion
        {
            (*proceso_ej)->ti = *t_restante; //actualizo el ti del proceso que fue sacado de cpu
            strcpy(procesoEnEjecucion, (*nuevo_proc_ej)->nombre);
            *t_restante = (*nuevo_proc_ej)->ti;
        };     
                 
        mostrarProcesosListos();
        mostrarParticiones();
        getch();
                    
        if (primListYsusp != NULL)
        {
            mostrarProcesosListYsusp();
        };
            
        *t_actual = *t_actual + 1;
        *t_restante = *t_restante - 1;
        if (planificacion == 0)
        {
            menor = menor - 1;
        };
        
        admitirSusp();
        agregarACola(&(*t_actual));
    };
}

void ROUND_ROBIN(int quantum, int *t_actual, int *t_restante, char *procesoEnEjecucion){
    struct Procesos *p = primListos;
    int q = quantum;
    while (*t_restante > 0)
    {
        mostrarProcesosListos();
        mostrarParticiones();
        getch();
                    
        if (primListYsusp != NULL)
        {
            mostrarProcesosListYsusp();
        };
        
        q = q - 1;
        admitirSusp();
        agregarACola(&(*t_actual));

        if (q == 0)
        {
            printf("QUANTUM TERMINADO");
            p->ti = *t_restante; //actualizo el nuevo ti del proceso
            if (primListos != ultListos) //hay un solo proceso en la cola de listos
            {
                if (p == ultListos)
                {
                    p = primListos;
                }
                else
                {
                    p = p->sig;
                };
                
                strcpy(procesoEnEjecucion, p->nombre);
                printf("-- EL PROCESO %s PASO A EJECUTARSE\n", procesoEnEjecucion);
            }
            *t_restante = p->ti;
            q = quantum;            
        }
        else
        {
            *t_restante = *t_restante - 1;
        };
        *t_actual = *t_actual + 1;
        
    }   
    
    
}
void PRIORIDAD(){
    struct Procesos *p = primListos;
}
void MULTINIVEL(){
    struct Procesos *p = primListos;
}
void MULT_RETRO(){
    struct Procesos *p = primListos;
}

