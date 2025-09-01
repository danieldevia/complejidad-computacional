#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void burbuja(int *arr, int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (*(arr + j) > *(arr + j + 1)) {
                temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

void shellSort(int *arr, int n) {
    // gap comienza en n/2 y se reduce a la mitad en cada iteración
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = *(arr + i); // valor actual
            int j = i;

            // desplazamos elementos mayores hacia adelante usando punteros
            while (j >= gap && *(arr + j - gap) > temp) {
                *(arr + j) = *(arr + j - gap);
                j -= gap;
            }

            // insertamos temp en su posición
            *(arr + j) = temp;
        }
    }
}

void insertionSort(int *arr, int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = *(arr + i);
        j = i - 1;

        while (j >= 0 && *(arr + j) > key) {
            *(arr + j + 1) = *(arr + j);
            j--;
        }
        *(arr + j + 1) = key;
    }
}

void quickSort(int *arr, int low, int high) {
    if (low < high) {
        int pivot = *(arr + high);
        int i = low - 1;
        int temp;

        for (int j = low; j < high; j++) {
            if (*(arr + j) < pivot) {
                i++;
                temp = *(arr + i);
                *(arr + i) = *(arr + j);
                *(arr + j) = temp;
            }
        }

        // Intercambia el pivote con *(arr + i + 1)
        temp = *(arr + i + 1);
        *(arr + i + 1) = *(arr + high);
        *(arr + high) = temp;

        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void imprimirArreglo(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int leerDatosDesdeArchivo(const char *nombreArchivo, int *arr, int n) {
    FILE *archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        perror("Error al abrir el archivo");
        return -1;
    }

    int num, count = 0;
    while (fscanf(archivo, "%d", &num) == 1 && count < n) {
        *(arr + count) = num;
        count++;
    }

    fclose(archivo);
    return count;
}

int main() {
	
    int n, m;
    int cantidad;

    printf("Ingrese la cantidad de numeros a ordenar: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Cantidad invalida.\n");
        return 1;
    }

    int *arreglo = (int *)malloc(n * sizeof(int));
    if (arreglo == NULL) {
        printf("Error al asignar memoria.\n");
        return 1;
    }

    cantidad = leerDatosDesdeArchivo("datos.txt", arreglo, n);
    if (cantidad == -1) {
        free(arreglo);  // buena práctica liberar memoria
        return 1;
    }
    
    clock_t start, end;
    double cpu_time_used;
	
	printf("Seleccione el metodo de ordenamiento: ");
    printf("Menu \n1. Burbuja\n2. Insercion\n3. Shellshort\n4. Quicksort\n");

    scanf("%d", &m);

    switch (m) {
        case 1:
            start = clock();
            burbuja(arreglo, cantidad);
            end = clock();
            break;
        case 2:
            start = clock();
            insertionSort(arreglo, cantidad);
            end = clock();
            break;
        case 3:
            start = clock();
            shellSort(arreglo, cantidad);
            end = clock();
            break;
        case 4:
            start = clock();
            quickSort(arreglo, 0, cantidad - 1);
            end = clock();
            break;
        default:
            printf("Opción invalida.\n");
            free(arreglo);
            return 1;
    }

    cpu_time_used = ((double) (end - start) / CLOCKS_PER_SEC) * 1000;

    printf("Datos ordenados:\n");
    //imprimirArreglo(arreglo, cantidad);

	printf("Tiempo de ejecucion: %f milisegundos\n", cpu_time_used);
	 
    free(arreglo);
    return 0;
}