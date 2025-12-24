#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

// Функция для обработки входных данных
bool processInput(char* inputFilename, char* outputFilename) {
    cout << "Введите имя входного файла (например: input.txt): ";
    cin.getline(inputFilename, MAX_FILENAME);

    // Добавляем расширение .txt если его нет
    addTxtExtension(inputFilename);

    // Создаем имя выходного файла
    createOutputFilename(inputFilename, outputFilename);

    return true;
}

// Функция для обработки матрицы
bool processMatrix(const char* inputFilename, int matrix[MAX_SIZE][MAX_SIZE], int& N) {
    if (!readMatrixFromFile(inputFilename, matrix, N)) {
        return false;
    }

    cout << "Успешно прочитан файл. Создана матрица " << N << "x" << N << endl;
    return true;
}

// Основная функция
int main() {
    setConsoleEncoding();

    char inputFilename[MAX_FILENAME];
    char outputFilename[MAX_FILENAME];
    int matrix[MAX_SIZE][MAX_SIZE];
    int N, sum;
    bool isEven;

    // Обработка ввода
    if (!processInput(inputFilename, outputFilename)) {
        return 1;
    }

    // Чтение и обработка матрицы
    if (!processMatrix(inputFilename, matrix, N)) {
        return 1;
    }

    // Основные расчеты через функцию calc
    calc(matrix, N, sum, isEven);

    // Запись результатов в файл
    if (!writeResultsToFile(outputFilename, matrix, N, sum, isEven)) {
        return 1;
    }

    // Открываем файл с результатами
    cout << "Результаты сохранены в файле " << outputFilename << endl;
    cout << "Открываю файл..." << endl;

    openFileInNotepad(outputFilename);

    return 0;
}
