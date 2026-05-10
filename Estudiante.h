#pragma once
#include "Persona.h"
#include "ConexionBD.h"
#include <iostream>
#include <mysql.h>
#include <string>

using namespace std;

class Estudiante : Persona {
private:
    string codigo;
    int id_estudiante = 0;

    // FUNCIÓN DE SEGURIDAD: Evita inyección SQL básica escapando comillas
    string limpiar(string valor) {
        string resultado = "";
        for (char c : valor) {
            if (c == '\'') resultado += "\\'";
            else resultado += c;
        }
        return resultado;
    }

public:
    Estudiante() {}
    Estudiante(string nom, string ape, string dir, int tel, string fn, int id_ts, string cod, int id_e)
        : Persona(nom, ape, dir, tel, fn, id_ts) {
        codigo = cod;
        id_estudiante = id_e;
    }

    // --- MÉTODOS GET Y SET ---
    void setId_estudiante(int e) { id_estudiante = e; }
    void setCodigo(string c) { codigo = c; }
    void setNombres(string n) { nombres = n; }
    void setApellidos(string a) { apellidos = a; }
    void setDireccion(string d) { direccion = d; }
    void setTelefono(int t) { telefono = t; }
    void setFecha_Nacimiento(string f) { fecha_nacimiento = f; }
    void setId_Tipo_Sangre(int ts) { id_tipo_sangre = ts; }

    int getId_estudiante() { return id_estudiante; }
    string getNombres() { return nombres; }
    string getApellidos() { return apellidos; }

    // --- MÉTODOS CRUD ---
    bool existeCodigo(string cod) {
        int q_estado = 0;
        ConexionBD cn = ConexionBD();
        cn.abrir_conexion();
        bool existe = false;
        if (cn.getConector()) {
            string consulta = "SELECT id_estudiante FROM estudiantes WHERE codigo = '" + cod + "'";
            const char* c = consulta.c_str();
            q_estado = mysql_query(cn.getConector(), c);
            if (!q_estado) {
                MYSQL_RES* resultado = mysql_store_result(cn.getConector());
                if (mysql_num_rows(resultado) > 0) {
                    existe = true;
                }
                mysql_free_result(resultado);
            }
        }
        cn.cerrar_conexion();
        return existe;
    }

    void mostrarTiposSangre() {
        int q_estado = 0;
        ConexionBD cn = ConexionBD();
        MYSQL_ROW fila;
        MYSQL_RES* resultado;
        cn.abrir_conexion();
        if (cn.getConector()) {
            string consulta = "SELECT id_tipo_sangre, sangre FROM tipos_sangre;";
            const char* c = consulta.c_str();
            q_estado = mysql_query(cn.getConector(), c);
            if (!q_estado) {
                resultado = mysql_store_result(cn.getConector());
                cout << "\n--- Elija el tipo de sangre disponible en la Lista ---" << endl;
                while (fila = mysql_fetch_row(resultado)) {
                    cout << "ID: " << fila[0] << " (" << fila[1] << ")" << endl;
                }
                cout << "--------------------------" << endl;
            }
        }
        cn.cerrar_conexion();
    }

    void crear() {
        int q_estado = 0;
        ConexionBD cn = ConexionBD();
        cn.abrir_conexion();
        if (cn.getConector()) {
            // Aplicamos limpieza a los campos de texto por seguridad
            string c_limpio = limpiar(codigo);
            string n_limpio = limpiar(nombres);
            string a_limpio = limpiar(apellidos);
            string d_limpio = limpiar(direccion);

            string t = to_string(telefono);
            string id_ts = to_string(id_tipo_sangre);

            // IMPORTANTE: No enviamos id_estudiante porque es auto_increment
            string consulta = "INSERT INTO estudiantes(codigo,nombres,apellidos,direccion,telefono,fecha_nacimiento,id_tipo_sangre) VALUES ('" + c_limpio + "','" + n_limpio + "','" + a_limpio + "','" + d_limpio + "'," + t + ",'" + fecha_nacimiento + "'," + id_ts + ");";

            const char* c = consulta.c_str();
            q_estado = mysql_query(cn.getConector(), c);
            if (!q_estado) {
                cout << "Ingreso de Datos Exitoso...." << endl;
            }
            else {
                cout << "Error: No se pudo ingresar. Verifique si el codigo ya existe o el tipo de sangre es valido." << endl;
            }
        }
        else {
            cout << " xxxx Conexion Fallida xxxx " << endl;
        }
        cn.cerrar_conexion();
    }

    void leer() {
        int q_estado = 0;
        ConexionBD cn = ConexionBD();
        MYSQL_ROW fila;
        MYSQL_RES* resultado;
        cn.abrir_conexion();
        if (cn.getConector()) {
            cout << "\n----------- LISTADO DE ESTUDIANTES -----------" << endl;
            string consulta = "SELECT e.id_estudiante, e.codigo, e.nombres, e.apellidos, e.direccion, e.telefono, e.fecha_nacimiento, ts.sangre FROM estudiantes as e INNER JOIN tipos_sangre as ts ON e.id_tipo_sangre = ts.id_tipo_sangre;";
            const char* c = consulta.c_str();
            q_estado = mysql_query(cn.getConector(), c);
            if (!q_estado) {
                resultado = mysql_store_result(cn.getConector());
                while (fila = mysql_fetch_row(resultado)) {
                    cout << "ID: " << fila[0] << " | Cod: " << fila[1] << " | " << fila[2] << " " << fila[3] << " | Dir: " << fila[4] << " | Tel: " << fila[5] << " | F.Nac: " << fila[6] << " | Sangre: " << fila[7] << endl;
                }
            }
            else {
                cout << " xxx Consulta Fallida xxx" << endl;
            }
        }
        cn.cerrar_conexion();
    }

    void actualizar() {
        int q_estado = 0;
        ConexionBD cn = ConexionBD();
        cn.abrir_conexion();
        if (cn.getConector()) {
            string c_limpio = limpiar(codigo);
            string n_limpio = limpiar(nombres);
            string a_limpio = limpiar(apellidos);
            string d_limpio = limpiar(direccion);
            string t = to_string(telefono);
            string id_ts = to_string(id_tipo_sangre);
            string id_e = to_string(id_estudiante);

            string consulta = "UPDATE estudiantes SET codigo = '" + c_limpio + "', nombres = '" + n_limpio + "', apellidos='" + a_limpio + "', direccion='" + d_limpio + "', telefono=" + t + ", fecha_nacimiento = '" + fecha_nacimiento + "', id_tipo_sangre=" + id_ts + " WHERE id_estudiante = " + id_e;

            const char* c = consulta.c_str();
            q_estado = mysql_query(cn.getConector(), c);
            if (!q_estado) {
                cout << "Modificacion de Datos Exitosa...." << endl;
            }
            else {
                cout << "xxxxx Error al Actualizar xxxxx" << endl;
            }
        }
        cn.cerrar_conexion();
    }

    void borrar() {
        int q_estado = 0;
        ConexionBD cn = ConexionBD();
        cn.abrir_conexion();
        if (cn.getConector()) {
            string id_e = to_string(id_estudiante);
            string consulta = "DELETE FROM estudiantes WHERE id_estudiante = " + id_e;
            const char* c = consulta.c_str();
            q_estado = mysql_query(cn.getConector(), c);
            if (!q_estado) {
                cout << "Eliminacion de Datos Exitosa...." << endl;
            }
            else {
                cout << "xxxxx Error al Eliminar xxxxx" << endl;
            }
        }
        cn.cerrar_conexion();
    }
};