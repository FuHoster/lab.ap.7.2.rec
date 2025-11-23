// Lab_7_2_2.cpp
// Романчук Артем
// Лабораторна робота № 7.2.2
// Опрацювання багатовимірних масивів рекурсивними способами
// Варіант 12

#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void CreateRow(int** a, int row, int n, int Low, int High, int col);
void Create(int** a, int k, int n, int Low, int High, int row);

void PrintRow(int** a, int row, int n, int col);
void Print(int** a, int k, int n, int row);

void MaxInColumn(int** a, int k, int col, int row, int& maxVal);
void ProcessOddColumns(int** a, int k, int n, int col, bool& found, int& minOfMax);

int main()
{
    srand((unsigned)time(NULL));

    int k, n;
    cout << "k (rows) = "; cin >> k;
    cout << "n (cols) = "; cin >> n;

    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    int Low = -20, High = 50;

    Create(a, k, n, Low, High, 0);
    Print(a, k, n, 0);

    bool found = false;
    int answer;

    ProcessOddColumns(a, k, n, 1, found, answer);

    if (found)
        cout << "Result (min of max in neparne columns) = " << answer << endl;
    else
        cout << "There are no neparni columns!" << endl;

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void CreateRow(int** a, int row, int n, int Low, int High, int col)
{
    a[row][col] = Low + rand() % (High - Low + 1);

    if (col < n - 1)
        CreateRow(a, row, n, Low, High, col + 1);
}

void Create(int** a, int k, int n, int Low, int High, int row)
{
    CreateRow(a, row, n, Low, High, 0);

    if (row < k - 1)
        Create(a, k, n, Low, High, row + 1);
}

void PrintRow(int** a, int row, int n, int col)
{
    cout << setw(4) << a[row][col];

    if (col < n - 1)
        PrintRow(a, row, n, col + 1);
    else
        cout << endl;
}

void Print(int** a, int k, int n, int row)
{
    PrintRow(a, row, n, 0);

    if (row < k - 1)
        Print(a, k, n, row + 1);
    else
        cout << endl;
}

void MaxInColumn(int** a, int k, int col, int row, int& maxVal)
{
    if (row == 0)
        maxVal = a[0][col];

    if (a[row][col] > maxVal)
        maxVal = a[row][col];

    if (row < k - 1)
        MaxInColumn(a, k, col, row + 1, maxVal);
}

void ProcessOddColumns(int** a, int k, int n, int col, bool& found, int& minOfMax)
{
    if (col >= n)
        return;

    int maxVal;
    MaxInColumn(a, k, col, 0, maxVal);

    if (!found)
    {
        minOfMax = maxVal;
        found = true;
    }
    else if (maxVal < minOfMax)
        minOfMax = maxVal;

    ProcessOddColumns(a, k, n, col + 2, found, minOfMax);
}
