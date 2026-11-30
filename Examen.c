#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


typedef struct {
    char Titulo[50];
    char autor[50];
    float costo;
    int ID;
    int disponibilidad;
    int stock;
    int unidadesVendidas;
    int opcion;
} libros;

void registrarStock(libros *Libro);

void limpiarEntrada(void) {
    int caracter;
    while ((caracter = getchar()) != '\n' && caracter != EOF) {
    }
}

void registrarLibros(libros *Libros) {
    printf("\n--- Registro de libro ---\n");

    printf("Ingrese el titulo: ");
    scanf(" %49[^\n]", Libros->Titulo);

    printf("Ingrese el autor: ");
    scanf(" %49[^\n]", Libros->autor);

    limpiarEntrada();

    do {
        printf("Ingrese el costo (use punto para los decimales): ");
        char linea[100];
        char *fin;

        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            return;
        }
        Libros->costo = strtof(linea, &fin);
        while (isspace((unsigned char)*fin)) {
            fin++;
        }
        if (fin == linea || *fin != '\0' || Libros->costo < 0) {
            printf("Costo invalido. Ingrese un numero no negativo.\n");
            Libros->costo = -1;
        }
    } while (Libros->costo < 0);

    do {
         printf("Ingrese el ID (A partir de 1000): ");
         char linea[100];
         char *fin;
         long idLeido;

         if (fgets(linea, sizeof(linea), stdin) == NULL) {
            return;
         }
         idLeido = strtol(linea, &fin, 10);
         while (isspace((unsigned char)*fin)) {
            fin++;
         }
         if (fin == linea || *fin != '\0' || idLeido > 2147483647L || idLeido < -2147483647L - 1) {
            printf("ID invalido. Ingrese un numero entero.\n");
            Libros->ID = 0;
            continue;
         }
         Libros->ID = (int)idLeido;

         if(Libros->ID < 1000){
            printf("El ID debe ser mayor o igual a 1000. Intente nuevamente.\n");
         }

    }while(Libros->ID < 1000);
    

    printf("Disponibilidad (1 = disponible, 0 = no disponible): ");
    scanf("%d", &Libros->disponibilidad);

    registrarStock(Libros);
    Libros->unidadesVendidas = 0;
    Libros->disponibilidad = Libros->stock > 0;
}

void registrarStock(libros *Libro) {
    do {
        printf("Ingrese el stock inicial del libro: ");
        scanf("%d", &Libro->stock);

        if (Libro->stock < 0) {
            printf("El stock no puede ser negativo. Intente nuevamente.\n");
        }
    } while (Libro->stock < 0);
}

void mostrarLibros(libros Libros[], int cantidad) {
    if (cantidad <= 0) {
        printf("No hay libros registrados.\n");
        return;
    }

        printf("\n%-10s %-30s %-25s %-12s %-15s %-8s\n",
            "Codigo", "Titulo", "Autor", "Costo", "Disponibilidad", "Stock");
        printf("------------------------------------------------------------------------------------\n");

    for (int i = 0; i < cantidad; i++) {
         printf("%-10d %-30s %-25s $%-11.2f %-15s %-8d\n",
               Libros[i].ID,
               Libros[i].Titulo,
               Libros[i].autor,
               Libros[i].costo,
             Libros[i].disponibilidad ? "Disponible" : "No disponible",
             Libros[i].stock);
    }
}

void buscarLibroPorID(libros Libros[], int cantidad) {
    int idBuscado;

    if (cantidad <= 0) {
        printf("No hay libros registrados para buscar.\n");
        return;
    }

    printf("Ingrese el ID del libro que desea buscar: ");
    scanf("%d", &idBuscado);

    for (int i = 0; i < cantidad; i++) {
        if (Libros[i].ID == idBuscado) {
            printf("\nLibro encontrado:\n");
            printf("Codigo: %d\n", Libros[i].ID);
            printf("Titulo: %s\n", Libros[i].Titulo);
            printf("Autor: %s\n", Libros[i].autor);
            printf("Costo: $%.2f\n", Libros[i].costo);
            printf("Disponibilidad: %s\n",
                   Libros[i].disponibilidad ? "Disponible" : "No disponible");
                 printf("Stock: %d\n", Libros[i].stock);
            return;
        }
    }

    printf("No se encontro un libro con el ID %d.\n", idBuscado);
}

int realizarVenta(libros Libros[], int cantidad, double *ingresosAcumulados,
                  int *numeroVentas) {
    int idBuscado;
    int cantidadVenta;

    if (cantidad <= 0) {
        printf("No hay libros registrados para vender.\n");
        return 0;
    }

    printf("Ingrese el ID del libro que desea vender: ");
    if (scanf("%d", &idBuscado) != 1) {
        printf("ID invalido.\n");
        return 0;
    }

    for (int i = 0; i < cantidad; i++) {
        if (Libros[i].ID == idBuscado) {
            printf("Ingrese la cantidad a vender: ");
            if (scanf("%d", &cantidadVenta) != 1 || cantidadVenta <= 0) {
                printf("La cantidad debe ser un numero mayor que cero.\n");
                return 0;
            }

            if (cantidadVenta > Libros[i].stock) {
                printf("Stock insuficiente. Stock disponible: %d\n", Libros[i].stock);
                return 0;
            }

            double subtotal = Libros[i].costo * cantidadVenta;
            double totalVenta = cantidadVenta >= 3 ? subtotal * 0.90 : subtotal;

            Libros[i].stock -= cantidadVenta;
            Libros[i].unidadesVendidas += cantidadVenta;
            Libros[i].disponibilidad = Libros[i].stock > 0;
            *ingresosAcumulados += totalVenta;
            (*numeroVentas)++;

            return 1;
        }
    }

    printf("No se encontro un libro con el ID %d.\n", idBuscado);
    return 0;
}

libros *obtenerLibroMasVendido(libros Libros[], int cantidad) {
    if (cantidad <= 0) {
        return NULL;
    }

    int indiceMasVendido = 0;
    for (int i = 1; i < cantidad; i++) {
        if (Libros[i].unidadesVendidas > Libros[indiceMasVendido].unidadesVendidas) {
            indiceMasVendido = i;
        }
    }

    if (Libros[indiceMasVendido].unidadesVendidas == 0) {
        return NULL;
    }
    return &Libros[indiceMasVendido];
}

int main(void) {
    libros Libros[100] = {0};
    int cantidadLibros = 0;
    int opcion;
    double ingresosAcumulados = 0.0;
    int numeroVentas = 0;

    do {
        printf("\n--- Menu de biblioteca ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro por ID\n");
        printf("4. Registrar venta\n");
        printf("0. Cierre de caja y salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Opcion invalida.\n");
            return 1;
        }

        switch (opcion) {
            case 1:
                if (cantidadLibros < 100) {
                    registrarLibros(&Libros[cantidadLibros]);
                    cantidadLibros++;
                } else {
                    printf("No se pueden registrar mas libros.\n");
                }
                break;
            case 2:
                mostrarLibros(Libros, cantidadLibros);
                break;
            case 3:
                buscarLibroPorID(Libros, cantidadLibros);
                break;
            case 4:
                if (realizarVenta(Libros, cantidadLibros,
                                  &ingresosAcumulados, &numeroVentas)) {
                    printf("Venta realizada con exito.\n");
                }
                break;
            case 0: {
                libros *masVendido = obtenerLibroMasVendido(Libros, cantidadLibros);

                printf("-------- Cierre de Caja --------\n");
                printf("Ingresos totales: $%.2f\n", ingresosAcumulados);
                printf("Numero de ventas realizadas: %d\n", numeroVentas);
                printf("Libro mas vendido: ");
                if (masVendido != NULL) {
                    printf("%s (ID: %d), %d unidades\n",
                           masVendido->Titulo, masVendido->ID,
                           masVendido->unidadesVendidas);
                } else {
                    printf("No se realizaron ventas de libros.\n");
                }
                break;
            }
            default:
                printf("Opcion no valida. Elija entre 0 y 4.\n");
        }
    } while (opcion != 0);

    return 0;
}



