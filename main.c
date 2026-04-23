#include <stdio.h>
#include <stdlib.h>
#include "operaciones.h"

int main(void) {
    int opcion;
    float num1, num2, resultado;

    printf("=======================================\n");
    printf("   Calculadora automatizada\n");
    printf("=======================================\n");
    printf("1. Sumar\n2. Restar\n3. Multiplicar\n4. Dividir\n");
    printf("Elige una opcion (1-4): ");
    
    // 1. Validar que ingrese un número entero y no letras/símbolos
    if (scanf("%d", &opcion) != 1) {
        printf("\n[ERROR] Ingresaste un caracter invalido. No intentes romperme.\nTerminando programa...\n");
        return 1;
    }

    // 2. Validar que la opción exista en el menú
    if (opcion < 1 || opcion > 4) {
        printf("\n[ERROR] Opcion fuera de rango. Solo acepto del 1 al 4.\nTerminando programa...\n");
        return 1;
    }

    // 3. Pedir el primer número y validar que no meta letras
    printf("Ingresa el primer numero: ");
    if (scanf("%f", &num1) != 1) {
        printf("\n[ERROR] Eso no es un numero valido.\nTerminando programa...\n");
        return 1;
    }

    // 4. Pedir el segundo número y validar que no meta letras
    printf("Ingresa el segundo numero: ");
    if (scanf("%f", &num2) != 1) {
        printf("\n[ERROR] Eso no es un numero valido.\nTerminando programa...\n");
        return 1;
    }

    printf("\nProcesando...\n");

    // Ejecución segura de la operación
    switch(opcion) {
        case 1: 
            resultado = sumar(num1, num2); 
            printf("Resultado: %.2f + %.2f = %.2f\n", num1, num2, resultado); 
            break;
        case 2: 
            resultado = restar(num1, num2); 
            printf("Resultado: %.2f - %.2f = %.2f\n", num1, num2, resultado); 
            break;
        case 3: 
            resultado = multiplicar(num1, num2); 
            printf("Resultado: %.2f * %.2f = %.2f\n", num1, num2, resultado); 
            break;
        case 4: 
            if (num2 == 0) {
                printf("[ERROR FATAL] No puedes dividir entre cero. El universo implosionara.\n");
            } else { 
                resultado = dividir(num1, num2); 
                printf("Resultado: %.2f / %.2f = %.2f\n", num1, num2, resultado); 
            }
            break;
    }
    
    printf("=======================================\n");
    return 0;
}