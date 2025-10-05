#include <iostream>
#include <fstream>
#include <Windows.h>
using namespace std;

int edges[100][2];
int A[50][50];
int B[50][50];

void readGraph(int& n, int& m, int edges[][2], string filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        exit(1);
    }

    fin >> n >> m;
    for (int i = 0; i < m; i++) {
        fin >> edges[i][0] >> edges[i][1];
    }
    fin.close();
}

void buildAdjacencyMatrix(int n, int m, int edges[][2], int A[50][50]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A[i][j] = 0;

    for (int k = 0; k < m; k++) {
        int v = edges[k][0] - 1;
        int u = edges[k][1] - 1;
        A[v][u] = 1;
    }
}

void buildIncidenceMatrix(int n, int m, int edges[][2], int B[50][50]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            B[i][j] = 0;

    for (int k = 0; k < m; k++) {
        int v = edges[k][0] - 1;
        int u = edges[k][1] - 1;
        B[v][k] = 1;
        B[u][k] = -1;
    }
}

void printMatrixToConsole(int n, int m, int M[50][50], bool incidence) {
    if (incidence)
        cout << "\nМатриця інцидентності (" << n << "x" << m << "):\n";
    else
        cout << "\nМатриця суміжності (" << n << "x" << n << "):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < (incidence ? m : n); j++)
            cout << M[i][j] << " ";
        cout << endl;
    }
}

void saveMatrixToFile(int n, int m, int M[50][50], bool incidence, string filename) {
    ofstream fout(filename, ios::app);
    if (!fout.is_open()) {
        cout << "Помилка запису у файл!\n";
        return;
    }

    if (incidence)
        fout << "Матриця інцидентності (" << n << "x" << m << "):\n";
    else
        fout << "Матриця суміжності (" << n << "x" << n << "):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < (incidence ? m : n); j++)
            fout << M[i][j] << " ";
        fout << endl;
    }
    fout.close();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string inputFile, outputFile;
    int n, m;

    cout << "Введіть ім'я вхідного файлу (наприклад graph.txt): ";
    cin >> inputFile;

    readGraph(n, m, edges, inputFile);
    buildAdjacencyMatrix(n, m, edges, A);
    buildIncidenceMatrix(n, m, edges, B);

    printMatrixToConsole(n, m, A, false);
    printMatrixToConsole(n, m, B, true);

    cout << "\nВведіть ім'я вихідного файлу для запису матриць: ";
    cin >> outputFile;

    saveMatrixToFile(n, m, A, false, outputFile);
    saveMatrixToFile(n, m, B, true, outputFile);

    cout << "\nМатриці успішно збережено у файл " << outputFile << endl;
    return 0;
}

