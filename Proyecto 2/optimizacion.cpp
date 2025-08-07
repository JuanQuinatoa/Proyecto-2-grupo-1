#include <iostream>
#include <limits>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "optimizacion.h"

using namespace std;

double p1 = 0.0;
double p2 = 0.0;
vector<Restriccion> restricciones;

const string X1 = "Mesas";
const string X2 = "Sillas";

// Opcion 1: Ingreso de precios de venta  
void ingresarPrecios() {
    cout << "\n--- Ingreso de Precios de Venta ---\n";
    while (true) {
        cout << "Ingrese el precio de cada " << X1 << ": ";
        cin >> p1;
        if (cin.fail() || p1 <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: valor invalido.\n";
        } else break;
    }
    while (true) {
        cout << "Ingrese el precio de cada " << X2 << ": ";
        cin >> p2;
        if (cin.fail() || p2 <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: valor invalido.\n";
        } else break;
    }
}

void mostrarRestricciones() {
    cout << "\n--- Restricciones Ingresadas ---\n";
    for (size_t i = 0; i < restricciones.size(); ++i) {
        cout << i + 1 << ". ";
        if (restricciones[i].coef_x1 != 0) {
            cout << restricciones[i].coef_x1 << "*" << X1;
        }
        if (restricciones[i].coef_x2 != 0) {
            if (restricciones[i].coef_x1 != 0) {
                cout << " + ";
            }
            cout << restricciones[i].coef_x2 << "*" << X2;
        }
        cout << " <= " << restricciones[i].limite << endl;
    }
    cout << restricciones.size() + 1 << ". " << X1 << " >= 0" << endl;
    cout << restricciones.size() + 2 << ". " << X2 << " >= 0" << endl;
    cout << restricciones.size() + 3 << ". " << X2 << " <= 60" << endl;
}

// Opcion 2: Ingreso de restricciones de la produccion  
void ingresarRestricciones() {
    if (p1 == 0 || p2 == 0) {
        cout << "\nPrimero debe ingresar precios (opcion 1).\n";
        return;
    }
    int n;
    cout << "\n--- Ingreso de Restricciones ---\n";
    cout << "Formato de restriccion: A*X1 + B*X2 <= C" << endl;
    cout << "\n";
    cout << "Recuerde que los valores representan horas no ingrese valores negativos\n";
    cout << "Ingrese la  cantidad de restricciones: ";
    cin >> n;
    if (cin.fail() || n <= 0) {
        cout << "Error: cantidad de restricciones debe ser un entero positivo.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    restricciones.clear();
    for (int i = 0; i < n; ++i) {
        Restriccion r;
        cout << "Restriccion " << i + 1 << ":\n";
        cout << "A: "; cin >> r.coef_x1;
        cout << "B: "; cin >> r.coef_x2;
        cout << "C: "; cin >> r.limite;
        
        if (cin.fail() || r.coef_x1 < 0 || r.coef_x2 < 0 || r.limite < 0) {
            cout << "Error: Los valores deben ser no negativos.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            --i; // Vuelve a pedir la misma restriccion
            continue;
        }

        restricciones.push_back(r);
    }
    mostrarRestricciones();
}

// Opcion 3: Ingreso de la funcion ganancia    
void mostrarFuncionGanancia() {
    if (p1 == 0 || p2 == 0) {
        cout << "\nPrimero ingrese los precios.\n";
        return;
    }
    cout << fixed << setprecision(2);
    cout << "\nFuncion de ganancia a maximizar:\n";
    cout << "Z = " << p1 << "*" << X1 << " + " << p2 << "*" << X2 << "\n";
}

bool cumpleRestricciones(const Punto &p) {
    for (auto &r : restricciones) {
        if (r.coef_x1 * p.x1 + r.coef_x2 * p.x2 > r.limite + 1e-6)
            return false;
    }
    // Agregamos las restricciones de no negatividad y la de X2 <= 60
    if (p.x1 < -1e-6 || p.x2 < -1e-6 || p.x2 > 60 + 1e-6) {
        return false;
    }
    return true;
}

vector<Punto> calcularVerticesFactibles() {
    vector<Punto> candidatos;
    
    // Intersecciones entre restricciones
    for (size_t i = 0; i < restricciones.size(); i++) {
        for (size_t j = i + 1; j < restricciones.size(); j++) {
            auto r1 = restricciones[i];
            auto r2 = restricciones[j];
            double det = r1.coef_x1 * r2.coef_x2 - r2.coef_x1 * r1.coef_x2;
            if (fabs(det) < 1e-9) continue;

            double x = (r1.limite * r2.coef_x2 - r2.limite * r1.coef_x2) / det;
            double y = (r1.coef_x1 * r2.limite - r2.coef_x1 * r1.limite) / det;

            if (x >= -1e-6 && y >= -1e-6) {
                x = max(x, 0.0);
                y = max(y, 0.0);
                candidatos.push_back({x, y});
            }
        }
    }

    // Intersecciones con ejes
    for (auto &r : restricciones) {
        if (r.coef_x1 != 0) {
            double x = r.limite / r.coef_x1;
            if (x >= -1e-6) {
                x = max(x, 0.0);
                candidatos.push_back({x, 0});
            }
        }
        if (r.coef_x2 != 0) {
            double y = r.limite / r.coef_x2;
            if (y >= -1e-6) {
                y = max(y, 0.0);
                candidatos.push_back({0, y});
            }
        }
    }
    
    // Intersecciones con la nueva restricción X2 <= 60
    for(auto &r : restricciones) {
        if(r.coef_x1 != 0) {
            double x = (r.limite - r.coef_x2 * 60) / r.coef_x1;
            if(x >= -1e-6 && 60 >= -1e-6) {
                x = max(x, 0.0);
                candidatos.push_back({x, 60});
            }
        }
    }

    // Punto de origen
    candidatos.push_back({0, 0});
    candidatos.push_back({0, 60}); // La restricción X2=60 intersecta con el eje Y en (0, 60)

    // Ordenar y eliminar duplicados
    sort(candidatos.begin(), candidatos.end(), [](const Punto& a, const Punto& b) {
        return a.x1 < b.x1 || (a.x1 == b.x1 && a.x2 < b.x2);
    });

    candidatos.erase(unique(candidatos.begin(), candidatos.end(), [](const Punto& a, const Punto& b) {
        return fabs(a.x1 - b.x1) < 1e-6 && fabs(a.x2 - b.x2) < 1e-6;
    }), candidatos.end());

    // Filtrar puntos factibles
    vector<Punto> factibles;
    for (auto &p : candidatos) {
        if (cumpleRestricciones(p)) {
            factibles.push_back(p);
        }
    }

    // Si el area factible es un poligono, necesitamos ordenar los vertices
    if (factibles.size() > 2) {
        // Encontrar el centro del poligono
        Punto centro = {0, 0};
        for (const auto& p : factibles) {
            centro.x1 += p.x1;
            centro.x2 += p.x2;
        }
        centro.x1 /= factibles.size();
        centro.x2 /= factibles.size();

        // Ordenar por angulo alrededor del centro
        sort(factibles.begin(), factibles.end(), [&](const Punto& a, const Punto& b) {
            return atan2(a.x2 - centro.x2, a.x1 - centro.x1) < atan2(b.x2 - centro.x2, b.x1 - centro.x1);
        });
    }

    return factibles;
}

void generarGraficoGnuplot(const vector<Punto>& factibles, const Punto& opt, bool mostrarOptimo) {
    ofstream gp("graficas.gnuplot");

    // Configuracion basica del grafico
    gp << "set title 'Area Factible y Solucion Optima'\n";
    gp << "set xlabel '" << X1 << "'\n";
    gp << "set ylabel '" << X2 << "'\n";
    gp << "set grid\n";
    gp << "set key outside\n";
    gp << "set style fill transparent solid 0.3\n";
    gp << "set xrange [0:60]\n"; // Rango X fijo a 60
    gp << "set yrange [0:*]\n";

    // Definir la restriccion adicional X2 <= 60
    gp << "$R_X2_60 << EOD\n";
    gp << "0 60\n";
    gp << "1000 60\n"; // Un valor grande para X1 para que se extienda horizontalmente
    gp << "EOD\n";

    // Definir las restricciones ingresadas por el usuario
    for (size_t i = 0; i < restricciones.size(); ++i) {
        auto& r = restricciones.at(i);
        double x_intercept = (r.coef_x1 != 0) ? r.limite / r.coef_x1 : 0;
        double y_intercept = (r.coef_x2 != 0) ? r.limite / r.coef_x2 : 0;

        gp << "$R" << i << " << EOD\n";
        gp << "0 " << y_intercept << "\n";
        gp << x_intercept << " 0\n";
        gp << "EOD\n";
    }

    // Definir el area factible
    if (!factibles.empty()) {
        gp << "$Area << EOD\n";
        for (const auto& p : factibles) gp << p.x1 << " " << p.x2 << "\n";
        gp << factibles.front().x1 << " " << factibles.front().x2 << "\nEOD\n";
    }

    // Definir el punto optimo si es necesario
    if (mostrarOptimo && !factibles.empty()) {
        gp << "$Opt << EOD\n" << opt.x1 << " " << opt.x2 << "\nEOD\n";
    }

    // Comando de plot
    gp << "plot ";

    // Restricciones
    for (size_t i = 0; i < restricciones.size(); ++i) {
        gp << "$R" << i << " with lines lc " << i + 1 << " lw 2 title 'Restriccion " << i + 1 << "', ";
    }
    
    // Restriccion adicional X2 <= 60
    gp << "$R_X2_60 with lines lc rgb 'blue' lw 2 title '" << X2 << " <= 60'";

    // Area factible
    if (!factibles.empty()) {
        gp << ", $Area with filledcurves closed lc rgb 'green' title 'Area Factible'";
        if (mostrarOptimo) {
            gp << ", ";
        }
    }

    // Punto optimo
    if (mostrarOptimo && !factibles.empty()) {
        gp << "$Opt with points pt 7 ps 2 lc rgb 'red' title 'Punto Optimo'";
    }

    gp << "\n";

    // Configuraciones adicionales para mejor visualizacion
    if (mostrarOptimo && !factibles.empty()) {
        gp << fixed << setprecision(2);
        gp << "set label 'Z = " << p1 * opt.x1 + p2 * opt.x2 << "' at " << opt.x1 << "," << opt.x2 << " offset 1,1\n";
        gp << "set label '(" << opt.x1 << "," << opt.x2 << ")' at " << opt.x1 << "," << opt.x2 << " offset 1,-1\n";
    }

    gp.close();
}


// Opcion 4: calcular los puntos de solucion optima
void calcularSolucionOptima(bool graficar) {
    if (p1 == 0 || p2 == 0) {
        cout << "\nPrimero ingrese los precios.\n";
        return;
    }
    if (restricciones.empty()) {
        cout << "\nPrimero ingrese las restricciones.\n";
        return;
    }

    auto factibles = calcularVerticesFactibles();
    if (factibles.empty()) {
        cout << "\nNo hay solucion factible.\n";
        if (graficar) {
            // Generar grafico de area no factible si se pide
            Punto dummy{0, 0};
            generarGraficoGnuplot(factibles, dummy, false);
            system("gnuplot -persist graficas.gnuplot");
        }
        return;
    }
    
    double mejor = -1e9;
    Punto opt{0, 0};
    for (auto &p : factibles) {
        double z = p1 * p.x1 + p2 * p.x2;
        if (z > mejor) {
            mejor = z;
            opt = p;
        }
    }
    cout << fixed << setprecision(2);
    cout << "\n--- Solucion Optima ---\n";
    cout << "Numero de " << X1 << ": " << opt.x1 << "\n";
    cout << "Numero de " << X2 << ": " << opt.x2 << "\n";
    cout << "Ganancia maxima: USD " << mejor << "\n";

    if (graficar) {
        generarGraficoGnuplot(factibles, opt, true);
        system("gnuplot -persist graficas.gnuplot");
    }
}

// Opcion 5: Dibujar el area factible
void dibujarAreaFactible() {
    if (restricciones.empty()) {
        cout << "\nPrimero ingrese las restricciones.\n";
        return;
    }

    auto factibles = calcularVerticesFactibles();
    if (factibles.empty()) {
        cout << "\nNo hay area factible con las restricciones dadas.\n";
        Punto dummy{0, 0};
        generarGraficoGnuplot(factibles, dummy, false);
        system("gnuplot -persist graficas.gnuplot");
        return;
    }

    Punto dummy{ 0, 0 };
    generarGraficoGnuplot(factibles, dummy, false);
    system("gnuplot -persist graficas.gnuplot");
}


int main() {
    int opcion;
    do {
        cout << "\n--- Bienvenidos al sistema de optimizacion de Flair Furniture Company ---\n";
        cout << "\n--- Menu del sistema de aplicacion ---\n";
        cout << "1. Ingresar precios de venta\n";
        cout << "2. Ingresar restricciones\n";
        cout << "3. Mostrar funcion de ganancia\n";
        cout << "4. Calcular solucion optima\n";
        cout << "5. Graficar area factible\n";
        cout << "6. Salir del programa \n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida.\n";
            continue;
        }

        switch (opcion) {
            case 1: ingresarPrecios(); break;
            case 2: ingresarRestricciones(); break;
            case 3: mostrarFuncionGanancia(); break;
            case 4: calcularSolucionOptima(true); break;
            case 5: dibujarAreaFactible(); break;
            case 6: cout << "Muchas gracias por usar nuestro sistema de optimizacion.Regrese pronto :D \n"; break;
            default: cout << "La opcion ingresada es invalida, por favor ingrese una opcion entre  (1-6)\n"; break;
        }
    } while (opcion != 6);

    return 0;
}