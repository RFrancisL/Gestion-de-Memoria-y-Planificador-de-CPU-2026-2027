#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "procesos.h"
#include "memoria.h"
#include "utilidades.h"
#include "planificacion.h"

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
    
    menu();
    mostrarProcesosNuevos();
    iniciarSimulacion(opP);

}
