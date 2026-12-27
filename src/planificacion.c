#include <stdio.h>
#include "memoria.h"
#include "procesos.h"

char *FCFS(){
    struct Procesos *p = primListos;
    return p->nombre;
   
}

char *SJF(){
    struct Procesos *p = primListos;
    int menorTI = p->ti;
    char *proceso = NULL;
    while (p != NULL)
    {
        if (menorTI > p->ti)
        {
            menorTI = p->ti;
            sprintf(proceso, p->nombre);
        }
        p->sig;
       
        return proceso;      
    }

}
char *SRTF(){
    struct Procesos *p = primListos;
    return NULL;
}
char *ROUND_ROBIN(){
    struct Procesos *p = primListos;
    return NULL;
}
char *PRIORIDAD(){
    struct Procesos *p = primListos;
    return NULL;
}
char *MULTINIVEL(){
    struct Procesos *p = primListos;
    return NULL;
}
char *MULT_RETRO(){
    struct Procesos *p = primListos;
    return NULL;
}

char *asignarCPU(int op){
    if (op == 1)
    {
        /* FCFS */
        return FCFS();
    }
    else if (op == 2)
    {
        /* SJF */
        return SJF();
    }
    else if (op == 3)
    {
        /* SRTF */
        return SRTF();
    }
    else if (op == 4)
    {
        /* ROUND ROBIN */
        return ROUND_ROBIN();
    }
    else if (op == 5)
    {
        /* POR PRIORIDAD/POR COLAS */
        return PRIORIDAD();
    }
    else if (op == 6)
    {
        /* COLAS MULTINIVEL */
        return MULTINIVEL();
    }
    else if (op == 7)
    {
        /* COLAS MULTINIVEL RETROALIMENTADAS */
        return MULT_RETRO();
    };
}

