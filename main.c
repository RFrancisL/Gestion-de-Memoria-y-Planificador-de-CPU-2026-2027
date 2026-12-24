#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int MEMORIA = 550;
// int pos_particion = 0;
// int listos = 0;
// int listosYsusp = 0;
int terminados = 0;
int pos_particion = 2;
int cantEnTerminados = 0;
int t = 0;
int t_restante = 0;
int op;
char procesoEnEjecucion[10];

struct Particiones
{
    int id;
    int tam;
    char proceso[20]; //nombre del proceso
    char estado[8];
    struct Particiones *sig;
};

struct Procesos
{
    int id;
    char nombre[3];
    int tam;
    int prio;
    int ta;
    int ti;
    struct Procesos *sig;
};

struct Particiones *primPar, *ultPar = NULL;

struct Procesos *primNuevos, *ultNuevos;

struct Procesos *primListos, *ultListos = NULL;
struct Procesos *primListYsusp, *ultListYsusp = NULL;
struct Procesos *primTerminados, *ultTerminados = NULL;

void eliminarDeCola(struct Procesos **prim, struct Particiones **primP, char *proc_a_eliminar)
{
    struct Procesos *auxProc = *prim;
    struct Procesos *antProc = *prim;

    struct Particiones *auxPar = *primP;
    struct Particiones *antPar = *primP;

    while (strcmp(auxProc->nombre, proc_a_eliminar) != 0)
    {
        antProc = auxProc;
        auxProc = auxProc->sig;
    };

    while (strcmp(auxPar->proceso, proc_a_eliminar) != 0)
    {
        antProc = auxProc;
        auxProc = auxProc->sig;
    }
    
    if (auxProc == *prim)
    {
        *prim = auxProc->sig;
    }
    else
    {
        antProc = auxProc->sig;
    };

    if (auxPar == *primP)
    {
        *primP = auxPar->sig;
    }
    else
    {
        antPar = auxPar->sig;
    };

    free(auxProc);
    free(auxPar);
}

void agregarACola(struct Procesos *proc, 
    struct Procesos **prim, 
    struct Procesos **ult)
{
    struct Procesos *nuevo;
    nuevo = malloc(sizeof(struct Procesos));

    nuevo->id = proc->id;
    sprintf(nuevo->nombre, proc->nombre);
    nuevo->prio = proc->prio;
    nuevo->ta = proc->ta;
    nuevo->ti = proc->ti;
    nuevo->tam = proc->tam;
    nuevo->sig = NULL;

    if (*prim == NULL)
    {
        *prim = nuevo;
    }
    else
    {
        (*ult)->sig = nuevo;
    };
    *ult = nuevo;
}

// En vez de que First_Fit y Worst_Fit toquen la lista, que solo encuentren y devuelvan la partición elegida (o NULL si ninguna sirve (PARTICION EXTERNA)). 
// Después asignarParticion la ocupa y, si sobra espacio, crea una libre con el resto.
struct Particiones *First_Fit(int tamProc){ //devuelve NULL o una particion
    struct Particiones *p = primPar->sig;
    struct Particiones *firstFit = NULL;

    while (p != NULL)
    {
        if (strcmp(p->estado, "LIBRE") == 0 && p->tam <= tamProc)
        {
            firstFit = p;
        }
        p = p->sig;
    };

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
    struct Particiones *ant = primPar;
    struct Particiones *worstFit = NULL;

    int tamPar, diferencia;
    int worstPlace = 0;

    while (p != NULL)
    {
        if (strcmp(p->estado, "LIBRE") == 0 && p->tam < tamProc)
        {
            tamPar = p->tam;
        };

        diferencia = tamProc - tamPar;
        
        if (diferencia > worstPlace)
        {
            worstPlace = diferencia;
            worstFit = p;
        };
        
        ant = p;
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
    struct Particiones *nuevaPar;
    if (op == 1)
    {      
        nuevaPar = First_Fit(nuevoProc->tam);
    }
    else 
    {
        nuevaPar = Worst_Fit(nuevoProc->tam);
    };

    if (nuevaPar != NULL)
    {
        nuevoProc = nuevaPar; //devuelve la particion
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
    printf("MEMORIA DISPONIBLE: %iK\n", MEMORIA);
    printf("t = %i\n",t);
    printf("CPU: %s\n",procesoEnEjecucion);
    printf("TIEMPO RESTANTE: %i\n", t_restante);
    printf("COLA DE LISTOS:\n");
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
};

void mostrarProcesosListYsusp(){
    struct Procesos *p = primListYsusp;
    printf("COLA DE LISTOS Y SUSPENDIDOS:\n");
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
    printf("COLA DE TERMINADOS:\n");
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
    
    struct Procesos *p_listos;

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
