#include <stdio.h>
#include <stdlib.h>

int primitiveNumber(int number, int euler, int modul, int divider);
//нахождение первообразных корней


int isPrime(int n)
{
    int i=0;
    if (n > 1)
    {
        for (i = 2; i < n; i++)
            if (n % i == 0){
                printf("Делитель: %d\n", i);
                return 0;
            }
        return 1;
    }
    else return 0;
}

int phi (int n) {
    int result = n;
    for (int i=2; i*i<=n; ++i)
        if (n % i == 0) {
            while (n % i == 0)
                n /= i;
            result -= result / i;
        }
    if (n > 1)
        result -= result / n;
    return result;
}

int gcd(int m, int n){
    int result;
    if(m == 0) return n;
    else if (n == 0) return m;
    else if (m == n) return m;
    else if ((m == 1) && (n != 1)) return m;
    else if ((m != 1) && (n == 1)) return n;
    else if ((m % 2 == 0) && (n % 2 == 0)) result = 2 * gcd (m/2, n/2);
    else if ((m % 2 == 0) && (n % 2 != 0)) result = gcd(m/2, n);
    else if ((m % 2 != 0) && (n % 2 == 0)) result = gcd(m, n/2);
    else if ((m % 2 != 0) && (n % 2 != 0)){
        if(m>n) result = gcd((m-n)/2, n);
        else if (m<n) result = gcd(m, (n-m)/2);
    }
    return result;
}

int sub(int number, int modul){
    while(number >= modul) number -= modul;
    return number;
}

int add(int number, int modul){
    while(number < 0) number += modul;
    return number;
}

int degree(int baseNumber, int degreeNumber){
    int result = 1;
    for(int i = 0; i < degreeNumber; i++){
        result *= baseNumber;
    }
    return result;
}

int factorization(int mainNumber, int euler, int modul){
    int massiveSize = 3;
    int currentPos = 0;
    int counter = 0;
    int number = euler;

    int *massive = calloc(massiveSize, sizeof(int));
    for(int i = 2; i <= number; i++){
        while(number % i == 0){
            number /= i;
            for(int j = 0; j < massiveSize; j++){
                if(i == massive[j]){
                    counter ++;
                }
            }
            if(counter == 0){
                massive[currentPos] = i;
                currentPos++;
                if(currentPos == massiveSize){
                    massiveSize += 3;
                    massive = realloc(massive, massiveSize * sizeof(int));
                    for(int k = currentPos; k < massiveSize; k++){
                        massive[k] = 0;
                    }
                }
            }
            counter = 0;
        }
    }

    counter = 0;

    for(int i = 0; i < massiveSize; i++){
        if(massive[i] != 0) counter++;
    }
    if(counter != 0){
        massive = realloc(massive, counter * sizeof(int));
        massiveSize = counter;
    }

    printf("Делители числа %d:", euler);
    for(int i = 0; i < massiveSize; i++){
        printf(" %d ", massive[i]);
    }
    printf("\n");

    counter = 0;

    for(int i = 0; i < massiveSize; i++){
        if(primitiveNumber(mainNumber, euler, modul, massive[i]) != 0){
            return 1;
        }
    }

    free(massive);
    return 0;
}

int primitiveNumber(int number, int euler, int modul, int divider){
    int result = add(sub(degree(number, euler / divider), modul), modul);
    if(result == 1){
        return 1;
    }
    printf("%d^(%d/%d) = %d mod(%d)\n", number, euler, divider, result, modul);
    return 0;
}

int isModul_pk(int modul){
    for(int i = 3; i * i <= modul; i += 2){
        if(isPrime(i) == 0){
            int j = modul;
            while(j % i == 0) j /= i;
            if(j == 1) return 1;
        }
    }
    return isPrime(modul) && modul != 2;
}

int isModul_2pk(int modul){
    if (modul % 2 != 0) return 0;
    int i = modul / 2;
    return isModul_pk(i);
}

int main(){
    int modul, number, resultGCD, euler;
    
    printf("Введите число (от -2147483648 до 2147483647): ");
    if(scanf("%d", &number) != 1) return 4;

    printf("Введите модуль (от 2 до 2147483647): ");
    if(scanf("%d", &modul) != 1) return 4;
    if(modul <= 1){
        printf("Модуль должен быть больше 1\n");
        return 3;
    }
    
    if (isPrime(modul) != 0){}
    else{
        if (isModul_pk(modul) == 0){
            printf("Модуль не является p^k или 2p^k\n");
            return 1;
        }
        if (isModul_2pk(modul) == 0){
            printf("Модуль не является p^k или 2p^k\n");
            return 1;
        }
    }
    printf("Число = %d\nМодуль = %d\n", number, modul);

    if(number >= modul){
        number = sub(number, modul);
        printf("Число после вычитания модуля = %d\n", number);
    }

    if(number < 0){
        number = add(number, modul);
        printf("Число после прибавления модуля = %d\n", number);
    }
    
    if ((number == 1) && (modul == 2)){
        printf("Число %d является первообразным корнем по модулю %d\n", number, modul);
        return 0;
    }
    if((number == 1) || (number == 0)){
        printf("Ошибка. Число не должно быть равно 0 или 1. Введите другое число\n");
        return 2;
    }

    resultGCD = gcd(number, modul);
    printf("НОД: %d\n", resultGCD);
    if (resultGCD != 1){
        printf("Ошибка, числа не взаимнопросты\n");
        return 1;
    }
    
    euler = phi(modul);
    printf("phi(%d) = %d\n", modul, euler);

    if(factorization(number, euler, modul) != 0){
        printf("Число %d не является первообразным корнем по модулю %d\n", number, modul);
        return 1;
    }
    else printf("Число %d является первообразным корнем по модулю %d\n", number, modul);
    return 0;
}
