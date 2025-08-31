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

void selectionSort(int *arr, int n) {
    int i, j, min_idx, temp;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (*(arr + j) < *(arr + min_idx)) {
                min_idx = j;
            }
        }
        // Intercambio
        temp = *(arr + i);
        *(arr + i) = *(arr + min_idx);
        *(arr + min_idx) = temp;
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

    start = clock();
	
	printf("Seleccione el metodo de ordenamiento: ");
    printf("Menu \n1. Burbuja\n2. Insercion\n3. Shellshort\n4. Quicksort\n");

    scanf("%d", &m);

    switch (m) {
        case 1:
            burbuja(arreglo, cantidad);
            break;
        case 2:
            insertionSort(arreglo, cantidad);
            break;
        case 3:
            selectionSort(arreglo, cantidad);
            break;
        case 4:
            quickSort(arreglo, 0, cantidad - 1);
            break;
        default:
            printf("Opción invalida.\n");
            free(arreglo);
            return 1;
    }
    
     end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Datos ordenados:\n");
    imprimirArreglo(arreglo, cantidad);

	printf("Tiempo de ejecucion: %f segundos\n", cpu_time_used);
	 
    free(arreglo);
    return 0;
}