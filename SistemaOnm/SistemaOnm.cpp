// SistemaOnm.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;


const int NMESES = 12;
const string MESES[NMESES] = {
    "Ene","Feb","Mar","Abr","May","Jun","Jul","Ago","Sep","Oct","Nov","Dic"
};
const string DEPTOS[3] = { "Santander","Guajira","Narino" };


double promedioAnual(const double v[], int n);
int mesMasCaliente(const double v[], int n);
double maximo(const double v[], int n);
double promedioNacional(const double a[], const double b[], const double c[], int n);
double promedioPicos(const double a[], const double b[], const double c[], int n);
int deptoMayorPromedio(const double pa, const double pb, const double pc);
void maximaGlobal(const double a[], const double b[], const double c[], int n,
    double& valor, int& idDepto, int& idMes);
double desviacionEstandarPoblacional(const double v[], int n);


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double sant[NMESES], guaj[NMESES], nari[NMESES];


    cout << fixed << setprecision(2);
    cout << "== ONM: Temperaturas mensuales ==\n";
    for (int i = 0; i < NMESES; ++i) {
        cout << "Santander " << MESES[i] << ": ";
        cin >> sant[i];
    }
    for (int i = 0; i < NMESES; ++i) {
        cout << "Guajira " << MESES[i] << ": ";
        cin >> guaj[i];
    }
    for (int i = 0; i < NMESES; ++i) {
        cout << "Narino " << MESES[i] << ": ";
        cin >> nari[i];
    }


    double pSant = promedioAnual(sant, NMESES);
    double pGuaj = promedioAnual(guaj, NMESES);
    double pNari = promedioAnual(nari, NMESES);

    double pNacional = promedioNacional(sant, guaj, nari, NMESES);

    int mSant = mesMasCaliente(sant, NMESES);
    int mGuaj = mesMasCaliente(guaj, NMESES);
    int mNari = mesMasCaliente(nari, NMESES);

    double pPicos = promedioPicos(sant, guaj, nari, NMESES);

    int idMayor = deptoMayorPromedio(pSant, pGuaj, pNari);

    double vmax; int idD, idM;
    maximaGlobal(sant, guaj, nari, NMESES, vmax, idD, idM);

    double sdSant = desviacionEstandarPoblacional(sant, NMESES);
    double sdGuaj = desviacionEstandarPoblacional(guaj, NMESES);
    double sdNari = desviacionEstandarPoblacional(nari, NMESES);


    cout << "\n================= INFORME ONM =================\n";
    cout << "Promedio anual por departamento:\n";
    cout << "  Santander: " << pSant << " °C\n";
    cout << "  Guajira  : " << pGuaj << " °C\n";
    cout << "  Narino   : " << pNari << " °C\n";

    cout << "\nPromedio nacional (36 lecturas): " << pNacional << " °C\n";

    cout << "\nMes mas caliente por departamento:\n";
    cout << "  Santander: " << MESES[mSant] << " (" << sant[mSant] << " °C)\n";
    cout << "  Guajira  : " << MESES[mGuaj] << " (" << guaj[mGuaj] << " °C)\n";
    cout << "  Narino   : " << MESES[mNari] << " (" << nari[mNari] << " °C)\n";

    cout << "\nPromedio de picos (max de cada depto): " << pPicos << " °C\n";

    cout << "\nDepartamento con mayor promedio anual: "
        << DEPTOS[idMayor] << "\n";

    cout << "\nMaxima anual global: " << vmax << " °C"
        << " en " << DEPTOS[idD] << " - " << MESES[idM] << "\n";

    cout << "\nDesviacion estandar (poblacional) por departamento:\n";
    cout << "  Santander: " << sdSant << " °C\n";
    cout << "  Guajira  : " << sdGuaj << " °C\n";
    cout << "  Narino   : " << sdNari << " °C\n";
    cout << "===============================================\n";

    return 0;
}


double promedioAnual(const double v[], int n) {
    double s = 0.0;
    for (int i = 0; i < n; ++i) s += v[i];
    return s / n;
}

int mesMasCaliente(const double v[], int n) {
    int idx = 0;
    for (int i = 1; i < n; ++i) {
        if (v[i] > v[idx]) idx = i;
    }
    return idx;
}

double maximo(const double v[], int n) {
    int idx = mesMasCaliente(v, n);
    return v[idx];
}

double promedioNacional(const double a[], const double b[], const double c[], int n) {
    double s = 0.0;
    for (int i = 0; i < n; ++i) s += a[i];
    for (int i = 0; i < n; ++i) s += b[i];
    for (int i = 0; i < n; ++i) s += c[i];
    return s / (3.0 * n);
}

double promedioPicos(const double a[], const double b[], const double c[], int n) {
    double ma = maximo(a, n);
    double mb = maximo(b, n);
    double mc = maximo(c, n);
    return (ma + mb + mc) / 3.0;
}

int deptoMayorPromedio(const double pa, const double pb, const double pc) {

    int id = 0;
    double best = pa;
    if (pb > best) { best = pb; id = 1; }
    if (pc > best) { best = pc; id = 2; }
    return id;
}

void maximaGlobal(const double a[], const double b[], const double c[], int n,
    double& valor, int& idDepto, int& idMes) {

    valor = a[0]; idDepto = 0; idMes = 0;

    for (int i = 1; i < n; ++i) {
        if (a[i] > valor) { valor = a[i]; idDepto = 0; idMes = i; }
    }

    for (int i = 0; i < n; ++i) {
        if (b[i] > valor) { valor = b[i]; idDepto = 1; idMes = i; }
    }

    for (int i = 0; i < n; ++i) {
        if (c[i] > valor) { valor = c[i]; idDepto = 2; idMes = i; }
    }
}

double desviacionEstandarPoblacional(const double v[], int n) {
    double mu = promedioAnual(v, n);
    double sum2 = 0.0;
    for (int i = 0; i < n; ++i) {
        double d = v[i] - mu;
        sum2 += d * d;
    }
    return sqrt(sum2 / n);
}