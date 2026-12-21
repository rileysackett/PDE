// Problem: u_t = alpha * u_xx on [0, L], u(0,t) = u(L,t) = 0, u(x,0) = sin(pi x / L)
// Exact solution: u(x,t) = exp(-alpha * (pi/L)^2 * t) * sin(pi x / L)
//
// Refining dx and dt together (Nt = Nx) should cut the max error by about 4x
// each time N doubles, i.e. an observed order of ~2.

#define _USE_MATH_DEFINES
#include "CrankNicolson1D.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <streambuf>
#include <vector>

using namespace std;

const double ALPHA = 1.0;
const double L_ROD = 1.0;
const double T_END = 0.1;

double exact(double x, double t) {
    double k = M_PI / L_ROD;
    return exp(-ALPHA * k * k * t) * sin(k * x);
}

// Max absolute error over the interior grid points at time T_END.
double maxError(int Nx, int Nt) {
    auto ic   = [](double x) { return exact(x, 0.0); };
    auto zero = [](double) { return 0.0; };

    // The solver's constructor prints a few lines; silence them for the table.
    streambuf* saved = cout.rdbuf(nullptr);
    CrankNicolson1D solver(ALPHA, L_ROD, T_END, Nx, Nt, ic, zero, zero);
    cout.rdbuf(saved);

    vector<double> U = solver.solve();

    double dx = L_ROD / Nx;
    double worst = 0.0;
    for (size_t i = 0; i < U.size(); ++i) {
        double x = (i + 1) * dx;
        worst = max(worst, fabs(U[i] - exact(x, T_END)));
    }
    return worst;
}

int main() {
    cout << "Crank-Nicolson verification: u(x,t) = exp(-pi^2 t) sin(pi x), T = " << T_END << "\n";
    cout << "Refining dx and dt together (Nt = Nx)\n\n";
    cout << setw(6) << "N" << setw(16) << "max error" << setw(12) << "order" << "\n";

    double prev = 0.0;
    double lastOrder = 0.0;
    for (int N : {10, 20, 40, 80, 160}) {
        double err = maxError(N, N);
        cout << setw(6) << N << setw(16) << scientific << setprecision(4) << err;
        if (prev > 0.0) {
            lastOrder = log2(prev / err);
            cout << setw(12) << fixed << setprecision(2) << lastOrder;
        } else {
            cout << setw(12) << "-";
        }
        cout << "\n";
        prev = err;
    }

    // Pass/fail so the check can run in CI or from `make verify`.
    bool ok = lastOrder > 1.9 && lastOrder < 2.1;
    cout << "\n" << (ok ? "PASS" : "FAIL") << ": observed order " << fixed << setprecision(2)
         << lastOrder << " (expected ~2.00)\n";
    return ok ? 0 : 1;
}