#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define arraySize 288
#define intervalsCount 18
#define intervalsSize (arraySize/intervalsCount)

int isAnomaly(int value) { // функция для проверки аномалий
    return ((2>=value && value>=0) || (300>=value && value>=100));
}
float percentageOfAnomalies(int anomaliesCount) {//функция подсчета процента аномалий в массиве
    return (float)anomaliesCount / arraySize * 100;
}
float average(int ourArray[]) {//функция подсчета среднего арифметического
    int sumDucksArray = 0;
    for (int i = 0; i < arraySize; i++) {
        sumDucksArray += ourArray[i];
    }
    return (float)sumDucksArray/arraySize;
}
float median(int ourArray[]) { //функция для вычисления медианы
    if (arraySize%2 == 0) {
        return (ourArray[arraySize/2]+ourArray[arraySize/2-1])/2.0f;
    }else{
        return ourArray[arraySize/2];
    }
}
int minCorrect(int ourArray[], int size) { // функция минимально корректное
    int minCorrectNum=1000;
    for (int i = 0; i < size; i++) {
        if (ourArray[i]<minCorrectNum) {
            minCorrectNum = ourArray[i];
        }
    }
    return minCorrectNum;
}
int maxCorrect(int ourArray[], int size) { // функция максимально корректное
    int maxCorrectNum = -1;
    for (int i = 0; i < size; i++) {
        if (ourArray[i]>maxCorrectNum) {
            maxCorrectNum = ourArray[i];
        }
    }
    return maxCorrectNum;
}
void dataDistributionChart (int ourArray[], int size) { // функция вывода гистограммы распределения аномалий по интервалам
    int maxOurArray = maxCorrect(ourArray, size);
    printf("Number of anomalies\n");
    for (int level = maxOurArray; level >0; level--) {
        printf(" %2d | ", level);
        for (int j = 0; j < size; j++) {
            if (ourArray[j] >= level) {
                printf(" # ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
    printf("    +");
    for (int j = 0; j < size; j++) {
        printf("---");
    }
    printf(" Interval number");
    printf("\n  0  ");
    for (int i = 1; i<=size;i++) {
        printf(" %2d", i);
    }
}
int main(void) {
    srand(time(NULL));
    int ducks[arraySize];
    for (int i = 0; i < arraySize; i++) { //заполняем массив нормальными данными
        ducks[i] = rand()%(25-5+1)+5;
    }
    int acceptableAnomalies[arraySize] = {0};
    int realAcceptableAnomalies = 0;
    for (int i = 0; i < arraySize; i++) { //находим какое количество аномалий допустимо, чтобы получить после округления 5%
        if (percentageOfAnomalies(i) >=4.5 && percentageOfAnomalies(i) < 5.5) {
            acceptableAnomalies[i] = i;
            realAcceptableAnomalies += 1; //считаем количество подходящих значений
        } else {
            acceptableAnomalies[i] = 0; //если не подходит, обнуляем
        }
    }
    int finalAcceptableAnomalies[realAcceptableAnomalies]; //создаем массив для сбора ненулевых значений из массива acceptableAnomalies
    int index = 0;
    for (int i = 0; i < arraySize; i++) {
        if (acceptableAnomalies[i] > 0) {
            finalAcceptableAnomalies[index] = acceptableAnomalies[i];
            index += 1;
        }
    }
    int anomaliesCounter = 0;
    int targetAnomalies = finalAcceptableAnomalies[rand()%realAcceptableAnomalies]; // определяем количество аномалий для текущей компилляции
    while (anomaliesCounter < targetAnomalies) { // вносим аномалии в массив
        ducks[rand()%arraySize] = rand()%(300-100+1)+100;
        anomaliesCounter += 1;
        if (anomaliesCounter<targetAnomalies) {
            ducks[rand()%arraySize] = rand()%(2-0+1);
            anomaliesCounter += 1;
        }
    }
    printf("THE FIRST 50 ELEMENTS OF THE ORIGINAL ARRAY\n"); //выводим первые 50 элементов исходного массива
    int counter = 0;
    printf("+------+-------+------+\n");
    printf("| The original array  |\n");
    printf("+------+-------+------+\n");
    printf("| Item | Value | Ok?  |\n");
    for (int i = 0; i < 50; i++) {
        printf("+------+-------+------+\n");
        counter += 1;
        if (isAnomaly(ducks[i])){
            printf("|  %2d  |  %3d  |  !!  | \n", counter, ducks[i]);
        }
        if (25>=ducks[i] && ducks[i]>=5) {
            printf("|  %2d  |  %3d  |      | \n", counter, ducks[i]);
        }
    }
    printf("+------+-------+------+\n");
    printf("\n---------------------------------------------------------------------------------------------------\n");
    int anomaliesIntervalOriginal[intervalsCount] = {0};// создадим массив с распределением аномалий по промежуткам по 16
    for (int j = 0; j<intervalsSize; j++) {
        for (int i = j*intervalsSize; i<(j+1)*intervalsSize; i++){
            if (isAnomaly(ducks[i])){
                anomaliesIntervalOriginal[j]+=1;
            }
        }
    }
    printf("VISUALIZATION OF THE DISTRIBUTION OF ANOMALIES BEFORE SORTING\n");
    dataDistributionChart(anomaliesIntervalOriginal, 18); // вывод графика количества аномалий по интервалам (исходный массив)
    printf("\n---------------------------------------------------------------------------------------------------\nVISUALIZATION OF THE DISTRIBUTION OF ANOMALIES AFTER SORTING\n");
    int ducksSorted[arraySize]; // создание копии исходного массива
    for (int i = 0; i < arraySize; i++) {
        ducksSorted[i] = ducks[i];
    }
    for (int i = 0; i < arraySize-1; i++) { //упорядочивание массива методом пузырька
        for (int j = 0; j < arraySize-i-1; j++) {
            if (ducksSorted[j]>ducksSorted[j+1]) {
                int temp = ducksSorted[j];
                ducksSorted[j] = ducksSorted[j+1];
                ducksSorted[j+1] = temp;
            }
        }
    }
    int anomaliesIntervalSorted[intervalsCount] = {0};// создадим массив с распределением аномалий по промежуткам по 16
    for (int j = 0; j<intervalsCount; j++) {
        for (int i = j*intervalsSize; i<(j+1)*intervalsSize; i++){
            if (isAnomaly(ducksSorted[i])){
                anomaliesIntervalSorted[j]+=1;
            }
        }
    }
    dataDistributionChart(anomaliesIntervalSorted, 18);
    int ducksFilter[arraySize];// создадим основу для массива без аномалий
    for (int i = 0; i < arraySize; i++) {
        ducksFilter[i] = ducks[i];
    }
    for (int i = 0; i < arraySize; i++) { // фильтрация аномалий заменой на медиану окружности
        if (isAnomaly(ducksFilter[i])) {
            ducksFilter[i] = median(ducksSorted);
        }
    }
    for (int i = 0; i < arraySize-1; i++) { //упорядочивание массива методом пузыря
        for (int j = 0; j < arraySize-i-1; j++) {
            if (ducksFilter[j]>ducksFilter[j+1]) {
                int temp = ducksFilter[j];
                ducksFilter[j] = ducksFilter[j+1];
                ducksFilter[j+1] = temp;
            }
        }
    }
    printf("\n---------------------------------------------------------------------------------------------------\n");
    printf("Anomalies found: %d\nThis represents %f percent of the total\nAll anomalies have been replaced by the median of the neighborhood equal to %f\n", anomaliesCounter, percentageOfAnomalies(anomaliesCounter), median(ducksSorted));
    printf("\nCOMPARISON OF STATISTICAL INDICATORS BEFORE AND AFTER FILTERING\n");
    printf("+---------------------+------------------+------------------+------------------+------------------+\n");
    printf("| %-19s | %-16s | %-16s | %-16s | %-16s |\n", " ","Arithmetic mean", "Median", "Minimum value", "Maximum value");
    printf("+---------------------+------------------+------------------+------------------+------------------+\n");
    printf("| %-19s | %16f | %16f | %16d | %16d |\n", "Array before filter", average(ducks), median(ducksSorted), minCorrect(ducks, arraySize), maxCorrect(ducks, arraySize));
    printf("+---------------------+------------------+------------------+------------------+------------------+\n");
    printf("| %-19s | %16f | %16f | %16d | %16d |\n", "Array after filter", average(ducksFilter), median(ducksFilter), minCorrect(ducksFilter, arraySize), maxCorrect(ducksFilter, arraySize));
    printf("+---------------------+------------------+------------------+------------------+------------------+\n");
    return 0;
}