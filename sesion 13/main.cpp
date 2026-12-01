// Gestion de calificaciones con matrices en C++
// Matriz de 5 estudiantes x 3 cortes, notas entre 0 y 5, aprueba con >= 3.0

#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

const int ESTUDIANTES = 5;
const int CORTES = 3;
const double NOTA_MIN = 0.0;
const double NOTA_MAX = 5.0;
const double NOTA_APROBAR = 3.0;

// Pide un numero y repite hasta que sea valido (entre 0 y 5)
double leerNota(int estudiante, int corte) {
    double nota;
    while (true) {
        cout << "Estudiante " << estudiante + 1 << " - Corte " << corte + 1 << ": ";
        if (cin >> nota && nota >= NOTA_MIN && nota <= NOTA_MAX) {
            return nota;
        }
        cout << "  Nota invalida. Ingrese un numero entre 0 y 5 (use punto decimal).\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    double notas[ESTUDIANTES][CORTES];
    double promEst[ESTUDIANTES];
    double promCorte[CORTES];

    // 1 y 2. Captura por teclado con validacion
    cout << "=== Ingreso de calificaciones ===\n";
    for (int i = 0; i < ESTUDIANTES; i++) {
        for (int j = 0; j < CORTES; j++) {
            notas[i][j] = leerNota(i, j);
        }
    }

    // 3. Mostrar la matriz completa
    cout << fixed << setprecision(2);
    cout << "\n=== Matriz de calificaciones ===\n";
    cout << left << setw(12) << "Estudiante";
    for (int j = 0; j < CORTES; j++) {
        cout << setw(10) << "Corte " + to_string(j + 1);
    }
    cout << "\n";
    for (int i = 0; i < ESTUDIANTES; i++) {
        cout << setw(12) << i + 1;
        for (int j = 0; j < CORTES; j++) {
            cout << setw(10) << notas[i][j];
        }
        cout << "\n";
    }

    // 4. Promedio de cada estudiante (el acumulador se reinicia por fila)
    // 5. Mejor promedio, 7. Aprobados y reprobados
    int aprobados = 0, reprobados = 0;
    int mejor = 0;
    double sumaGeneral = 0;

    cout << "\n=== Promedio por estudiante ===\n";
    for (int i = 0; i < ESTUDIANTES; i++) {
        double suma = 0;
        for (int j = 0; j < CORTES; j++) {
            suma += notas[i][j];
        }
        promEst[i] = suma / CORTES;
        sumaGeneral += promEst[i];

        bool aprueba = promEst[i] >= NOTA_APROBAR;
        if (aprueba) aprobados++; else reprobados++;
        if (promEst[i] > promEst[mejor]) mejor = i;

        cout << "Estudiante " << i + 1 << ": " << promEst[i]
             << " - " << (aprueba ? "Aprobado" : "Reprobado") << "\n";
    }

    // 5. Estudiante con el promedio mas alto
    cout << "\nMejor promedio: estudiante " << mejor + 1
         << " (" << promEst[mejor] << ")\n";

    // 6. Promedio general del grupo
    cout << "Promedio general del grupo: " << sumaGeneral / ESTUDIANTES << "\n";

    // 7. Aprobados y reprobados
    cout << "Aprobados: " << aprobados << "\n";
    cout << "Reprobados: " << reprobados << "\n";

    // 8. Promedio de cada corte (se recorre por columnas)
    cout << "\n=== Promedio por corte ===\n";
    for (int j = 0; j < CORTES; j++) {
        double suma = 0;
        for (int i = 0; i < ESTUDIANTES; i++) {
            suma += notas[i][j];
        }
        promCorte[j] = suma / ESTUDIANTES;
        cout << "Corte " << j + 1 << ": " << promCorte[j] << "\n";
    }

    return 0;
}
