#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_ROWS = 100;
const int MAX_COLS = 100;

class Matrix
{
public:
    int matrixData[MAX_ROWS][MAX_COLS];
    int matrixSize;

    Matrix(int sizeInput)
    {
        matrixSize = sizeInput;
        for (int i = 0; i < MAX_ROWS; i++)
        {
            for (int j = 0; j < MAX_COLS; j++)
            {
                matrixData[i][j] = 0;
            }
        }
    }

    void readValuesFromFile(ifstream &fileReader)
    {
        for (int r = 0; r < matrixSize; r++)
        {
            for (int c = 0; c < matrixSize; c++)
            {
                fileReader >> matrixData[r][c];
            }
        }
    }

    void printMatrix()
    {
        for (int i = 0; i < matrixSize; i++)
        {
            for (int j = 0; j < matrixSize; j++)
            {
                cout << matrixData[i][j] << " ";
            }
            cout << endl;
        }
    }

    Matrix operator+(const Matrix &otherMatrix)
    {
        Matrix result(matrixSize);
        for (int i = 0; i < matrixSize; i++)
        {
            for (int j = 0; j < matrixSize; j++)
            {
                result.matrixData[i][j] = matrixData[i][j] + otherMatrix.matrixData[i][j];
            }
        }
        return result;
    }

    Matrix operator*(const Matrix &otherMatrix)
    {
        Matrix result(matrixSize);
        for (int i = 0; i < matrixSize; i++)
        {
            for (int j = 0; j < matrixSize; j++)
            {
                int runningTotal = 0;
                for (int k = 0; k < matrixSize; k++)
                {
                    runningTotal = runningTotal + (matrixData[i][k] * otherMatrix.matrixData[k][j]);
                }
                result.matrixData[i][j] = runningTotal;
            }
        }
        return result;
    }

    void calculateDiagonals()
    {
        int leftToRightSum = 0;
        for (int i = 0; i < matrixSize; i++)
        {
            leftToRightSum = leftToRightSum + matrixData[i][i];
        }
        int rightToLeftSum = 0;
        for (int i = 0; i < matrixSize; i++)
        {
            rightToLeftSum = rightToLeftSum + matrixData[i][matrixSize - 1 - i];
        }
        cout << "Main Diagonal Sum: " << leftToRightSum << endl;
        cout << "Secondary Diagonal Sum: " << rightToLeftSum << endl;
    }

    void swapTwoRows(int row1, int row2)
    {
        if (row1 >= 0 && row1 < matrixSize && row2 >= 0 && row2 < matrixSize)
        {
            for (int j = 0; j < matrixSize; j++)
            {
                int temp = matrixData[row1][j];
                matrixData[row1][j] = matrixData[row2][j];
                matrixData[row2][j] = temp;
            }
        }
    }
};

int main()
{
    ifstream myInputFile("matrix_data.txt");
    if (!myInputFile.is_open())
    {
        cout << "Could not find matrix_data.txt" << endl;
        return 1;
    }

    int N;
    myInputFile >> N;

    Matrix matA(N);
    matA.readValuesFromFile(myInputFile);
    Matrix matB(N);
    matB.readValuesFromFile(myInputFile);
    myInputFile.close();

    cout << "Matrix A:" << endl;
    matA.printMatrix();
    cout << "Matrix B:" << endl;
    matB.printMatrix();

    cout << "\nResults of Addition:" << endl;
    Matrix sumMat = matA + matB;
    sumMat.printMatrix();

    cout << "\nResults of Multiplication:" << endl;
    Matrix prodMat = matA * matB;
    prodMat.printMatrix();

    cout << "\nDiagonal Totals:" << endl;
    matA.calculateDiagonals();

    cout << "\nMatrix A after swapping row 0 and row 1:" << endl;
    matA.swapTwoRows(0, 1);
    matA.printMatrix();

    return 0;
}