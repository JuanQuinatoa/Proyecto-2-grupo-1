#ifndef OPTIMIZACION_H
#define OPTIMIZACION_H

#include <vector>

struct Punto {
    double x1, x2;
};

struct Restriccion {
    double coef_x1;
    double coef_x2;
    double limite;
};

extern double p1, p2;
extern std::vector<Restriccion> restricciones;

void ingresarPrecios();
void ingresarRestricciones();
void mostrarFuncionGanancia();
bool cumpleRestricciones(const Punto &p);
std::vector<Punto> calcularVerticesFactibles();
void calcularSolucionOptima(bool graficar);

#endif