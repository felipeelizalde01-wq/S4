/*
Nombre: Felipe Elizalde
Fecha: 2025 - 05 - 03
Descripción: Este programa permite gestionar el inventario de productos. 
             El recibe los nombres de los productos y sus precios, para luego realizar varias operaciones, tales como:
            • Calcular el precio total del inventario.
            • Encontrar el producto más caro y el más barato.
            • Calcular el precio promedio de todos los productos.
            • Buscar un producto por su nombre y mostrar su precio.
*/



#include <stdio.h>
#include <string.h>

void productocaro(float datospro[10], char nombrespro[10][50], int cont);
int validarrangoenteros(int a, int b);
float validarflotantepositivo();

int main (int argc, char *argv[]) {
    char nombrespro[10][50]; 
    float datospro[10];
    int opc = 0;
    int opc2 = 0;
    int cont = 0;
    float suma = 0;

    do {
        printf("\n-----Ingrese una opcion-----\n");
        printf("1. Ingresar producto\n");
        printf("2. Calcular precio total\n");
        printf("3. Precio promedio de todos los productos\n");
        printf("4. Encontrar el producto mas caro\n");
        printf("5. Buscar un producto por su nombre y precio\n");
        printf(">> "); 
        opc = validarrangoenteros(1, 5);
        
        switch (opc) {
            case 1: { 
                int cant;
                printf("\nCuantos productos desea ingresar? (Espacio disponible: %d): ", 10 - cont);
                cant = validarrangoenteros(1, 10 - cont);  
                
                int limite = cont + cant;
                
                for (int i = cont; i < limite; i++) {
                    printf("Ingrese el nombre del producto %d: ", i + 1);
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    fgets(nombrespro[i], 50, stdin);
                    nombrespro[i][strcspn(nombrespro[i], "\n")] = 0;
                    
                    printf("Ingrese el precio del producto %d: ", i + 1);
                    datospro[i] = validarflotantepositivo();
                    
                    cont++; 
                }
                break;
            }
            case 2: {
                printf("\n<<<Precio total>>>\n");
                suma = 0;
                for (int i = 0; i < cont; i++) {
                    suma += datospro[i];
                }
                printf("El precio total es: %.2f\n", suma); 
                break;
            }
            case 3: {
                printf("\n-----Precio Prom-----\n");
                float prom = 0;
                if (cont > 0) {
                    prom = suma / cont;
                }
                printf("El precio promedio es: %.2f\n", prom); 
                break;
            }
            case 4: {
                if (cont > 0) {
                    productocaro(datospro, nombrespro, cont);
                } else {
                    printf("No hay productos ingresados.\n");
                }
                break;
            }
            case 5: {
                char busqueda[50];
                int encontrado = 0;
                printf("Ingrese el nombre del producto a buscar: ");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                fgets(busqueda, 50, stdin);
                busqueda[strcspn(busqueda, "\n")] = 0;

                for (int i = 0; i < cont; i++) {
                    if (strcmp(nombrespro[i], busqueda) == 0) {
                        printf("Producto encontrado: %s - Precio: %.2f\n", nombrespro[i], datospro[i]);
                        encontrado = 1;
                        break;
                    }
                }
                if (encontrado == 0) {
                    printf("Producto no encontrado.\n");
                }
                break;
            }
            default:
                break;
        }
        
        printf("\nDesea continuar? (1. Si || 2. No): "); 
        opc2 = validarrangoenteros(1, 2);
    } while (opc2 == 1);

    return 0;
}

void productocaro(float datospro[10], char nombrespro[10][50], int cont) {
    float precioMax = datospro[0];
    int caro = 0;
    for (int i = 0; i < cont; i++) {
        if (precioMax < datospro[i]) {
            precioMax = datospro[i];
            caro = i;
        }
    }
    printf("El producto mas caro es %s con un valor de: %.2f\n", nombrespro[caro], precioMax);
}

int validarrangoenteros(int a, int b){
    int n = 0;
    int aux = 0;
    do {
        aux = scanf("%d", &n);
        if(aux != 1 || n < a || n > b){
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Dato erroneo. Ingrese nuevamente: ");
        }
    } while (aux != 1 || n < a || n > b);
    return n;
}

float validarflotantepositivo() {
    float n = 0;
    int aux = 0;
    do {
        aux = scanf("%f", &n);
        if(aux != 1 || n < 0){
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Dato erroneo. Ingrese un precio valido (positivo): ");
        }
    } while (aux != 1 || n < 0);
    return n;
}