#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROD 100
#define MAX_NAME 50
#define inventario "inventario.txt"

// Arreglos que almacenan nombres, precios y cantidades del inventario.
// Se evita el uso de variables globales más complejas para mantener simpleza.
char productos[MAX_PROD][MAX_NAME];
float precios[MAX_PROD];
int cantidades[MAX_PROD];
int n = 0;  // Número actual de productos cargados en memoria.

// --- Prototipos de funciones ---
void limpiarPantalla();
void guardarInventario();
void cargarInventario();
void mostrarInventario();
void agregarProducto();
void editarProducto(int index);

// ---------------------------------------------------------------------------
// Función principal: administra el flujo general del programa y el menú.
// Carga el inventario previo, solicita el nombre del usuario y permite
// agregar, editar y guardar productos.
// ---------------------------------------------------------------------------
int main() {
    char usuario[50];
    int producto, opcion = 0;

    cargarInventario();  // Cargar inventario desde archivo si existe.

    printf("Ingrese su nombre: ");
    fgets(usuario, sizeof(usuario), stdin);
    usuario[strcspn(usuario, "\n")] = '\0'; // Eliminar salto de línea.

    limpiarPantalla();

    do {
        printf("Bienvenidx, %s\n\n", usuario);
        mostrarInventario();

        printf("99.- Agregar producto\n");
        printf("100.- Salir\n\n");
        printf("Seleccione un producto o una opción: ");
        
        // Validación de entrada numérica
        if (scanf("%d", &producto) != 1) {
            printf("Entrada inválida.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar(); // Consumir salto de línea.

        limpiarPantalla();

        if (producto == 99) {
            agregarProducto();
            limpiarPantalla();
            continue;
        }

        if (producto == 100)
            break;

        if (producto < 0 || producto >= n) {
            printf("Producto inválido.\n\n");
            continue;
        }

        editarProducto(producto);
        limpiarPantalla();

    } while (producto != 100);

    guardarInventario();  // Guardar antes de finalizar.
    printf("Inventario guardado correctamente. ¡Hasta luego, %s!\n", usuario);
    return 0;
}

// ---------------------------------------------------------------------------
// Imprime varias líneas para simular limpiar la pantalla en sistemas portátiles.
// ---------------------------------------------------------------------------
void limpiarPantalla() {
    for (int i = 0; i < 30; i++)
        printf("\n");
}

// ---------------------------------------------------------------------------
// Muestra el inventario completo en pantalla. Si no hay productos, avisa.
// ---------------------------------------------------------------------------
void mostrarInventario() {
    printf("Productos actuales:\n\n");

    if (n == 0) {
        printf("(No hay productos registrados todavía)\n\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("%d.- (%d) %s: $%.2f\n",
               i, cantidades[i], productos[i], precios[i]);
    }
    printf("\n");
}

// ---------------------------------------------------------------------------
// Agrega un nuevo producto solicitando nombre, precio y cantidad,
// validando los datos y actualizando el contador de productos.
// ---------------------------------------------------------------------------
void agregarProducto() {
    if (n >= MAX_PROD) {
        printf("  Límite máximo de productos alcanzado.\n");
        return;
    }

    printf("Ingrese el nombre del producto: ");
    fgets(productos[n], MAX_NAME, stdin);
    productos[n][strcspn(productos[n], "\n")] = '\0';

    printf("Ingrese el precio del producto: ");
    if (scanf("%f", &precios[n]) != 1) {
        printf("Entrada inválida.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Ingrese la cantidad del producto: ");
    if (scanf("%d", &cantidades[n]) != 1 || cantidades[n] < 0) {
        printf("Cantidad inválida.\n");
        while (getchar() != '\n');
        return;
    }

    getchar();  // Consumir salto pendiente.

    n++;
    printf("Producto agregado correctamente.\n");
}

// ---------------------------------------------------------------------------
// Permite modificar un producto ya existente: agregar o descontar existencias
// y actualizar su precio. Valida los valores introducidos por el usuario.
// ---------------------------------------------------------------------------
void editarProducto(int index) {
    int opcion = 0, cantidad = 0;

    do {
        printf("Producto seleccionado: %s (Cantidad: %d, Precio: $%.2f)\n\n",
               productos[index], cantidades[index], precios[index]);

        printf("1.- Agregar existencias\n");
        printf("2.- Descontar existencias\n");
        printf("3.- Cambiar precio\n");
        printf("4.- Salir al menú principal\n\n");
        printf("Opción: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada inválida.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (opcion) {
            case 1:
                printf("Cantidad a agregar: ");
                scanf("%d", &cantidad);
                getchar();
                if (cantidad > 0)
                    cantidades[index] += cantidad;
                else
                    printf("Debe ingresar una cantidad positiva.\n");
                break;

            case 2:
                printf("Cantidad a descontar: ");
                scanf("%d", &cantidad);
                getchar();
                if (cantidad > cantidades[index]) {
                    printf("  No hay suficiente inventario.\n");
                } else if (cantidad > 0) {
                    cantidades[index] -= cantidad;
                } else {
                    printf("Cantidad inválida.\n");
                }
                break;

            case 3:
                printf("Nuevo precio: ");
                scanf("%f", &precios[index]);
                getchar();
                if (precios[index] < 0) {
                    printf("Precio inválido.\n");
                    precios[index] = 0;
                }
                break;
        }

        limpiarPantalla();
    } while (opcion != 4);
}

// ---------------------------------------------------------------------------
// Guarda el inventario actual en el archivo FILE_NAME en formato texto.
// ---------------------------------------------------------------------------
void guardarInventario() {
    FILE *f = fopen(inventario, "w");
    if (!f) {
        printf("Error al guardar inventario.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s;%f;%d\n", productos[i], precios[i], cantidades[i]);
    }

    fclose(f);
}

// ---------------------------------------------------------------------------
// Carga el inventario desde un archivo, si existe, validando formato
// y evitando exceder el número máximo permitido de productos.
// ---------------------------------------------------------------------------
void cargarInventario() {
    FILE *f = fopen(inventario, "r");
    if (!f)
        return;

    while (fscanf(f, " %49[^;];%f;%d\n",
                  productos[n], &precios[n], &cantidades[n]) == 3) {

        n++;
        if (n >= MAX_PROD)
            break;
    }

    fclose(f);
}
