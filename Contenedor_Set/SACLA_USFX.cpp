#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
using namespace std;
class Estudiante {
    string codigo;
    string nombre;
    string carrera;
    set<string> permisos;
public:
    Estudiante(string c = "", string n = "", string ca = "")
        : codigo(c), nombre(n), carrera(ca) {
    }
    bool operator<(const Estudiante& otro) const {
        return codigo < otro.codigo;
    }
    const string& getCodigo() const { return codigo; }
    const string& getNombre() const { return nombre; }
    const set<string>& getPermisos() const { return permisos; }
    void agregarPermiso(const string& permiso) {
        permisos.insert(permiso);
    }
    void mostrar() const {
        cout << codigo << " | " << nombre << " | " << carrera << "\n";
        cout << "Permisos: ";
        if (permisos.empty()) cout << "Ninguno";
        for (const auto& p : permisos) cout << p << " ";
        cout << "\n";
    }
};
class Laboratorio {
    string nombre;
    set<string> requisitos;
public:
    Laboratorio(string n = "") : nombre(n) {}
    bool operator<(const Laboratorio& otro) const {
        return nombre < otro.nombre;
    }
    const string& getNombre() const { return nombre; }
    const set<string>& getRequisitos() const { return requisitos; }
    void agregarRequisito(const string& requisito) {
        requisitos.insert(requisito);
    }
    void mostrar() const {
        cout << nombre << " | Requiere: ";
        if (requisitos.empty()) cout << "Ninguno";
        for (const auto& r : requisitos) cout << r << " ";
        cout << "\n";
    }
};
string leer(const string& mensaje) {
    cout << mensaje;
    string dato;
    getline(cin, dato);
    return dato;
}
void registrarEstudiante(set<Estudiante>& estudiantes) {
    string codigo = leer("Codigo: ");
    string nombre = leer("Nombre: ");
    string carrera = leer("Carrera: ");
    auto resultado = estudiantes.insert(Estudiante(codigo, nombre, carrera));
    cout << (resultado.second ? "Estudiante registrado.\n"
        : "El codigo ya existe.\n");
}
void asignarPermiso(set<Estudiante>& estudiantes) {
    string codigo = leer("Codigo del estudiante: ");
    auto it = estudiantes.find(Estudiante(codigo));
    if (it == estudiantes.end()) {
        cout << "Estudiante no encontrado.\n";
        return;
    }
    Estudiante actualizado = *it;
    estudiantes.erase(it);
    actualizado.agregarPermiso(leer("Permiso: "));
    estudiantes.insert(actualizado);
    cout << "Permiso asignado.\n";
}
void registrarLaboratorio(set<Laboratorio>& laboratorios) {
    string nombre = leer("Nombre del laboratorio: ");
    Laboratorio lab(nombre);
    string requisito;
    cout << "Ingrese requisitos. Escriba FIN para terminar.\n";
    while (true) {
        requisito = leer("Requisito: ");
        if (requisito == "FIN") break;
        if (!requisito.empty()) lab.agregarRequisito(requisito);
    }
    auto resultado = laboratorios.insert(lab);
    cout << (resultado.second ? "Laboratorio registrado.\n"
        : "El laboratorio ya existe.\n");
}
void verificarAcceso(const set<Estudiante>& estudiantes, const set<Laboratorio>& laboratorios) {
    string codigo = leer("Codigo del estudiante: ");
    string nombreLab = leer("Laboratorio: ");
    auto e = estudiantes.find(Estudiante(codigo));
    auto l = laboratorios.find(Laboratorio(nombreLab));
    if (e == estudiantes.end() || l == laboratorios.end()) {
        cout << "Estudiante o laboratorio no encontrado.\n";
        return;
    }
    const auto& permisos = e->getPermisos();
    const auto& requisitos = l->getRequisitos();
    bool autorizado = includes(permisos.begin(), permisos.end(), requisitos.begin(), requisitos.end());
    cout << (autorizado ? "ACCESO AUTORIZADO\n" : "ACCESO DENEGADO\n");
    if (!autorizado) {
        set<string> faltantes;
        set_difference(requisitos.begin(), requisitos.end(), permisos.begin(), permisos.end(),
            inserter(faltantes, faltantes.begin()));
        cout << "Permisos faltantes: ";
        for (const auto& p : faltantes) cout << p << " ";
        cout << "\n";
    }
}
void compararPermisos(const set<Estudiante>& estudiantes) {
    string c1 = leer("Codigo estudiante 1: ");
    string c2 = leer("Codigo estudiante 2: ");
    auto e1 = estudiantes.find(Estudiante(c1));
    auto e2 = estudiantes.find(Estudiante(c2));
    if (e1 == estudiantes.end() || e2 == estudiantes.end()) {
        cout << "Estudiante no encontrado.\n";
        return;
    }
    const auto& a = e1->getPermisos();
    const auto& b = e2->getPermisos();
    set<string> unionP, comunes, soloPrimero, exclusivos;
    set_union(a.begin(), a.end(), b.begin(), b.end(), inserter(unionP, unionP.begin()));
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), inserter(comunes, comunes.begin()));
    set_difference(a.begin(), a.end(), b.begin(), b.end(), inserter(soloPrimero, soloPrimero.begin()));
    set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(),
        inserter(exclusivos, exclusivos.begin()));
    auto imprimir = [](const string& titulo, const set<string>& datos) {
        cout << titulo << ": ";
        if (datos.empty()) cout << "Ninguno";
        for (const auto& x : datos) cout << x << " ";
        cout << "\n";
        };
    imprimir("Union", unionP);
    imprimir("Interseccion", comunes);
    imprimir("Solo estudiante 1", soloPrimero);
    imprimir("Diferencia simetrica", exclusivos);
}
void listar(const set<Estudiante>& estudiantes, const set<Laboratorio>& laboratorios) {
    cout << "\nESTUDIANTES\n";
    if (estudiantes.empty()) cout << "Sin registros.\n";
    for (const auto& e : estudiantes) e.mostrar();
    cout << "\nLABORATORIOS\n";
    if (laboratorios.empty()) cout << "Sin registros.\n";
    for (const auto& l : laboratorios) l.mostrar();
}
int main() {
    set<Estudiante> estudiantes;
    set<Laboratorio> laboratorios;
    string opcion;
    do {
        cout << "\n===== SACLA-USFX =====\n"
            << "1. Registrar estudiante\n"
            << "2. Asignar permiso\n"
            << "3. Registrar laboratorio\n"
            << "4. Verificar acceso\n"
            << "5. Comparar permisos\n"
            << "6. Listar datos\n"
            << "0. Salir\n";
        opcion = leer("Opcion: ");
        if (opcion == "1") registrarEstudiante(estudiantes);
        else if (opcion == "2") asignarPermiso(estudiantes);
        else if (opcion == "3") registrarLaboratorio(laboratorios);
        else if (opcion == "4") verificarAcceso(estudiantes, laboratorios);
        else if (opcion == "5") compararPermisos(estudiantes);
        else if (opcion == "6") listar(estudiantes, laboratorios);
        else if (opcion != "0") cout << "Opcion invalida.\n";
    } while (opcion != "0");
    cout << "Fin del programa.\n";
    return 0;
}
