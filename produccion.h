#ifndef PRODUCCION_H
#define PRODUCCION_H

#define MAX_PRODUCTOS 5 
#define MAX_NOMBRE 50

// Prototipos de funciones
void mostrarMenu();
float leerFlotantePositivo(char *mensaje);
int leerEnteroPositivo(char *mensaje);
void agregarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int *numActual);
void mostrarProductos(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual);
void calcularViabilidad(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual);
void editarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual);
void eliminarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int *numActual);
int buscarProducto(char (*nombres)[MAX_NOMBRE], int numActual, char *busqueda);

#endif