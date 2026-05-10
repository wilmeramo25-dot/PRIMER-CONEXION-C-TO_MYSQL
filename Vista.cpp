
#include <iostream>
#include "Estudiante.h"
#include <regex>
//#include "ConexionBD.h"
using namespace std;
// -- - FUNCIONES DE VALIDACIÓN-- -

bool validarCodigo(string c) {
    // Formato E001, E002, etc. Máximo 4 caracteres.
    return regex_match(c, regex("E[0-9]{3}"));
}

bool validarSoloLetras(string s, int maxLen) {
    // Solo letras y espacios, respetando el largo máximo
    if (s.empty() || s.length() > maxLen) return false;
    return regex_match(s, regex("^[a-zA-ZáéíóúÁÉÍÓÚñÑ ]+$"));
}

bool validarTelefono(int t) {
    // Valida que sea un número de exactamente 8 dígitos
    return (t >= 10000000 && t <= 99999999);
}

bool validarFecha(string f) {
    // Formato AAAA-MM-DD
    return regex_match(f, regex("^[0-9]{4}-(0[1-9]|1[0-2])-(0[1-9]|[12][0-9]|3[01])$"));
}

// Función para capturar datos con validación (reutilizable para crear y actualizar)
void capturarDatos(string& cod, string& nom, string& ape, string& dir, int& tel, string& fn, int& ts) {
    do {
        cout << "Ingrese Codigo (Ej: E001): ";
        cin >> cod;

        Estudiante aux;
        if (!validarCodigo(cod)) {
            cout << ">>> ERROR: Formato invalido intente nuevamente." << endl;
        }
        else if (aux.existeCodigo(cod)) { // <--- NUEVA VALIDACIÓN
            cout << ">>> ERROR: El codigo '" << cod << "' ya pertenece a otro estudiante." << endl;
            cod = ""; // Limpiamos para que repita el ciclo
        }
    } while (cod == "" || !validarCodigo(cod));

    cin.ignore();
    do {
        cout << "Ingrese Nombres (solo letras): "; getline(cin, nom);
        if (!validarSoloLetras(nom, 60)) {
            cout << ">>> ERROR: Dato invalido. Solo se permiten letras y espacios (Max. 60 caracteres)." << endl;
        }
    } while (!validarSoloLetras(nom, 60));

    do {
        cout << "Ingrese Apellidos (solo letras): "; getline(cin, ape);
        if (!validarSoloLetras(ape, 60)) {
            cout << ">>> ERROR: Dato invalido. Solo se permiten letras y espacios (Max. 60 caracteres)." << endl;
        }
    } while (!validarSoloLetras(ape, 60));

    do {
        cout << "Ingrese Direccion: "; getline(cin, dir);
        if (dir.empty() || dir.length() > 100) {
            cout << ">>> ERROR: La direccion no puede estar vacia ni superar los 100 caracteres." << endl;
        }
    } while (dir.empty() || dir.length() > 100);

    do {
        cout << "Ingrese Telefono (8 digitos): ";
        if (!(cin >> tel)) { // Por si ingresan letras donde va un numero
            cin.clear();
            cin.ignore(1000, '\n');
            tel = 0;
        }
            if (!validarTelefono(tel)) {
                cout << ">>> ERROR: Debe ingresar un numero de exactamente 8 digitos." << endl;
            }
        } while (!validarTelefono(tel));

    cin.ignore();
    do {
        cout << "Ingrese Fecha Nacimiento (AAAA-MM-DD): "; getline(cin, fn);
        if (!validarFecha(fn)) {
            cout << ">>> ERROR: Formato de fecha invalido. Use AAAA-MM-DD (Ej: 1995-05-20)." << endl;
        }
    } while (!validarFecha(fn));

    Estudiante aux; // Objeto auxiliar para llamar al método
    aux.mostrarTiposSangre(); // <--- El usuario ve la lista aquí

    //cout << "Ingrese ID Tipo Sangre: "; cin >> ts;
    cout << "Ingrese ID Tipo Sangre: ";
    while (!(cin >> ts)) { // Validación simple para que no rompan el programa con letras
        cout << ">>> ERROR: Ingrese un ID numerico valido: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// --- MAIN PRINCIPAL ---

int main() {
    int opcion;
    string codigo, nombres, apellidos, direccion, fecha_nacimiento;
    int telefono = 0, id_tipo_sangre = 0, id_estudiante = 0;
    Estudiante e;

    do {
        cout << "\n******* MENU REGISTRO ESTUDIANTES *******" << endl;
        cout << "1. Leer registros" << endl;
        cout << "2. Crear estudiante" << endl;
        cout << "3. Actualizar estudiante" << endl;
        cout << "4. Borrar estudiante" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            e.leer();
            break;

        case 2:
            cout << "\n--- Nuevo Registro ---" << endl;
            capturarDatos(codigo, nombres, apellidos, direccion, telefono, fecha_nacimiento, id_tipo_sangre);
            // El id_estudiante se envía como 0 porque es AUTO_INCREMENT
            e = Estudiante(nombres, apellidos, direccion, telefono, fecha_nacimiento, id_tipo_sangre, codigo, 0);
            e.crear();
            break;

        case 3:
            e.leer();
            cout << "\nIngrese el ID del estudiante a modificar: ";
            cin >> id_estudiante;
            cout << "--- Ingrese los nuevos datos ---" << endl;
            capturarDatos(codigo, nombres, apellidos, direccion, telefono, fecha_nacimiento, id_tipo_sangre);

            e.setId_estudiante(id_estudiante);
            e.setCodigo(codigo);
            e.setNombres(nombres);
            e.setApellidos(apellidos);
            e.setDireccion(direccion);
            e.setTelefono(telefono);
            e.setFecha_Nacimiento(fecha_nacimiento);
            e.setId_Tipo_Sangre(id_tipo_sangre);
            e.actualizar();
            break;

        case 4:
            e.leer();
            cout << "\nIngrese el ID del estudiante a eliminar: ";
            cin >> id_estudiante;
            e.setId_estudiante(id_estudiante);
            e.borrar();
            break;

        case 5:
            cout << "Saliendo del sistema..." << endl;
            break;

        default:
            cout << "Opcion invalida, intente de nuevo." << endl;
            break;
        }

    } while (opcion != 5);

    return 0;
}