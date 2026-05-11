#include <stdio.h>
#include "produccion.h"

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    float tiempos[MAX_PRODUCTOS];
    float recursos[MAX_PRODUCTOS];
    int demandas[MAX_PRODUCTOS];
    
    int numActual = 0; 
    int opcion;

    do {
        mostrarMenu();
        printf("Seleccione una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("\n--- [ERROR]: Ingrese una opcion numerica valida. ---\n");
            while (getchar() != '\n'); 
            continue;
        }
        getchar(); 

        switch (opcion) {
            case 1: agregarProducto(nombres, tiempos, recursos, demandas, &numActual); break;
            case 2: mostrarProductos(nombres, tiempos, recursos, demandas, numActual); break;
            case 3: calcularViabilidad(nombres, tiempos, recursos, demandas, numActual); break;
            case 4: editarProducto(nombres, tiempos, recursos, demandas, numActual); break;
            case 5: eliminarProducto(nombres, tiempos, recursos, demandas, &numActual); break;
            case 6: printf("\nCerrando sistema de optimizacion...\n"); break;
            default: printf("\nOpcion no valida.\n");
        }
    } while (opcion != 6);

    return 0;
}