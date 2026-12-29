#ifndef PLANIFICACION_H
#define PLANIFICACION_H

//char *asignarCPU(int op);
void FCFS(int *t_actual, int *t_restante);
//char *SJF();
void SRTF(struct Procesos **nuevo_proc_ej, 
    struct Procesos **proceso_ej,
    struct Procesos **p,
    char *procesoEnEjecucion,
    int menorTI,
    int *t_actual,
    int *t_restante,
    int planificacion);
void ROUND_ROBIN(int quantum, int *t_actual, int *t_restante, char *procesoEnEjecucion);
char *PRIORIDAD();
char *MULTINIVEL();
char *MULT_RETRO();
#endif