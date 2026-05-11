#include <stdio.h>
#include <string.h>
#include <ctype.h>


#define MAX_PRODUCTOS 5 
#define MAX_NOMBRE 50


void mostrarMenu();
float leerFlotantePositivo(char *mensaje);
int leerEnteroPositivo(char *mensaje);
void agregarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int *numActual);
void mostrarProductos(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual);
void calcularViabilidad(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual);
void editarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual);
void eliminarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int *numActual);
int buscarProducto(char (*nombres)[MAX_NOMBRE], int numActual, char *busqueda);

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


float leerFlotantePositivo(char *mensaje) {
    float valor;
    do {
        printf("%s", mensaje);
        if (scanf("%f", &valor) != 1 || valor < 0) {
            printf("[ERROR]: El valor no puede ser negativo ni texto.\n");
            while (getchar() != '\n'); 
            valor = -1;
        }
    } while (valor < 0);
    return valor;
}

int leerEnteroPositivo(char *mensaje) {
    int valor;
    do {
        printf("%s", mensaje);
        if (scanf("%d", &valor) != 1 || valor < 0) {
            printf("[ERROR]: La cantidad debe ser un entero positivo.\n");
            while (getchar() != '\n');
            valor = -1;
        }
    } while (valor < 0);
    return valor;
}


void mostrarMenu() {
    printf("\n=================================================");
    printf("\n   SISTEMA DE PRODUCCION ");
    printf("\n=================================================");
    printf("\n1. Ingresar nuevo producto (MAX: 5)");
    printf("\n2. Ver listado de productos");
    printf("\n3. Calcular viabilidad (Tiempo/Recursos)");
    printf("\n4. Editar producto (Nombre/Cantidades)");
    printf("\n5. Eliminar producto");
    printf("\n6. Salir");
    printf("\n=================================================\n");
}

void agregarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int *numActual) {
    // Validacion estricta del limite de productos 
    if (*numActual >= MAX_PRODUCTOS) {
        printf("\n[AVISO]: Limite de 5 productos alcanzado. Elimine uno para agregar otro.\n");
        return;
    }
    printf("Nombre del producto: ");
    fgets(*(nombres + *numActual), MAX_NOMBRE, stdin);
    (*(nombres + *numActual))[strcspn(*(nombres + *numActual), "\n")] = 0;

    *(tiempos + *numActual) = leerFlotantePositivo("Tiempo de fabricacion unitario (h): ");
    *(recursos + *numActual) = leerFlotantePositivo("Recursos unitarios requeridos: ");
    *(demandas + *numActual) = leerEnteroPositivo("Cantidad demandada: ");

    (*numActual)++;
    printf("\n>>> Producto ingresado correctamente.\n");
}

void mostrarProductos(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual) {
    if (numActual == 0) {
        printf("\nNo hay productos en el sistema.\n");
        return;
    }
    printf("\n%-4s %-20s %-10s %-10s %-10s", "ID", "Producto", "T. Fab", "Recursos", "Demanda");
    printf("\n-------------------------------------------------------------");
    for (int i = 0; i < numActual; i++) {
        printf("\n%-4d %-20s %-10.2f %-10.2f %-10d", i+1, *(nombres + i), *(tiempos + i), *(recursos + i), *(demandas + i));
    }
    printf("\n-------------------------------------------------------------\n");
}

int buscarProducto(char (*nombres)[MAX_NOMBRE], int numActual, char *busqueda) {
    for (int i = 0; i < numActual; i++) {
        
        if (strcasecmp(*(nombres + i), busqueda) == 0) return i;
    }
    return -1;
}

void calcularViabilidad(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual) {
    if (numActual == 0) {
        printf("\n[ERROR]: Debe ingresar productos primero.\n");
        return;
    }

    float t_total = 0, r_total = 0;

    printf("\n--- DESGLOSE DE CARGA REQUERIDA ---");
    for (int i = 0; i < numActual; i++) {
        
        float sub_t = (*(demandas + i)) * (*(tiempos + i));
        float sub_r = (*(demandas + i)) * (*(recursos + i));
        printf("\n> %-20s: %.2f h | %.2f rec.", *(nombres + i), sub_t, sub_r);
        t_total += sub_t;
        r_total += sub_r;
    }

    printf("\n---------------------------------------------------------");
    printf("\nTOTAL REQUERIDO: %.2f h y %.2f recursos.", t_total, r_total);
    printf("\n---------------------------------------------------------\n");

    float t_lim = leerFlotantePositivo("Ingrese el TIEMPO disponible en fabrica: ");
    float r_lim = leerFlotantePositivo("Ingrese los RECURSOS disponibles en fabrica: ");

    
    printf("\n>>> RESULTADO DE ANALISIS:");
    if (t_total <= t_lim && r_total <= r_lim)
        printf("\nESTADO: VIABLE. La fabrica puede cumplir con la demanda.\n");
    else
        printf("\nESTADO: NO VIABLE. Recursos o tiempo insuficientes.\n");
}

void editarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int numActual) {
    char busqueda[MAX_NOMBRE];
    printf("Nombre del producto a buscar para EDITAR: ");
    fgets(busqueda, MAX_NOMBRE, stdin);
    busqueda[strcspn(busqueda, "\n")] = 0;

    
    int idx = buscarProducto(nombres, numActual, busqueda);
    if (idx != -1) {
        printf("\nNuevo nombre para '%s': ", *(nombres + idx));
        fgets(*(nombres + idx), MAX_NOMBRE, stdin);
        (*(nombres + idx))[strcspn(*(nombres + idx), "\n")] = 0;

        *(tiempos + idx) = leerFlotantePositivo("Nuevo tiempo unitario (h): ");
        *(recursos + idx) = leerFlotantePositivo("Nuevos recursos unitarios: ");
        *(demandas + idx) = leerEnteroPositivo("Nueva cantidad demandada: ");
        printf("\n>>> Producto actualizado.\n");
    } else {
        printf("\n[ERROR]: El producto no existe.\n");
    }
}

void eliminarProducto(char (*nombres)[MAX_NOMBRE], float *tiempos, float *recursos, int *demandas, int *numActual) {
    char busqueda[MAX_NOMBRE];
    printf("Nombre del producto a buscar para ELIMINAR: ");
    fgets(busqueda, MAX_NOMBRE, stdin);
    busqueda[strcspn(busqueda, "\n")] = 0;

    
    int idx = buscarProducto(nombres, *numActual, busqueda);
    if (idx != -1) {
        for (int i = idx; i < (*numActual) - 1; i++) {
            strcpy(*(nombres + i), *(nombres + i + 1));
            *(tiempos + i) = *(tiempos + i + 1);
            *(recursos + i) = *(recursos + i + 1);
            *(demandas + i) = *(demandas + i + 1);
        }
        (*numActual)--;
        printf("\n>>> Producto eliminado del sistema.\n");
    } else {
        printf("\n[ERROR]: No se encontro el registro.\n");
    }
}