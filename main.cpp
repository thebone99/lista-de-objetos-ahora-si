#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    Computadora(string codigo, string marca, int memoriaRAM) {
        this->codigo = codigo;
        this->marca = marca;
        if (memoriaRAM > 0) {
            this->memoriaRAM = memoriaRAM;
        } else {
            this->memoriaRAM = 1;
        }
        this->disponible = true;
        this->danada = false;
    }

    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    void setCodigo(string codigo) {
        if (!codigo.empty()) {
            this->codigo = codigo;
        }
    }

    void setMarca(string marca) {
        if (!marca.empty()) {
            this->marca = marca;
        }
    }

    bool setMemoriaRAM(int ram) {
        if (ram > 0) {
            this->memoriaRAM = ram;
            return true;
        } else {
            cout << "[Error] La memoria RAM debe ser mayor que cero." << endl;
            return false;
        }
    }

    void setDisponible(bool disponible) {
        this->disponible = disponible;
    }

    void setDanada(bool danada) {
        this->danada = danada;
    }

    void asignar() {
        if (danada) {
            cout << "[Aviso] No se puede asignar el equipo " << codigo
                 << ": esta reportado como danado." << endl;
        } else if (!disponible) {
            cout << "[Aviso] No se puede asignar el equipo " << codigo
                 << ": ya se encuentra ocupado." << endl;
        } else {
            disponible = false;
            cout << "[OK] Equipo " << codigo << " asignado correctamente." << endl;
        }
    }

    void liberar() {
        if (disponible) {
            cout << "[Aviso] No se puede liberar el equipo " << codigo
                 << ": ya esta disponible." << endl;
        } else {
            disponible = true;
            cout << "[OK] Equipo " << codigo << " liberado. Ahora esta disponible." << endl;
        }
    }

    void reportarDano() {
        if (danada) {
            cout << "[Aviso] El equipo " << codigo
                 << " ya estaba marcado como danado." << endl;
        } else {
            danada = true;
            if (!disponible) {
                disponible = true;
                cout << "[OK] Dano reportado en " << codigo
                     << ". Se libero su uso actual y quedo fuera de servicio." << endl;
            } else {
                cout << "[OK] Dano reportado en " << codigo
                     << ". El equipo quedo fuera de servicio." << endl;
            }
        }
    }

    void reparar() {
        if (!danada) {
            cout << "[Aviso] No se puede reparar el equipo " << codigo
                 << ": no presenta danos." << endl;
        } else {
            danada = false;
            cout << "[OK] Equipo " << codigo
                 << " reparado correctamente. Ya puede volver a asignarse." << endl;
        }
    }

    void mostrarInformacion() const {
        cout << "----------------------------------------" << endl;
        cout << "Codigo      : " << codigo << endl;
        cout << "Marca       : " << marca << endl;
        cout << "Memoria RAM : " << memoriaRAM << " GB" << endl;
        cout << "Uso         : " << (disponible ? "Disponible" : "Ocupada") << endl;
        cout << "Estado      : " << (danada ? "Danada" : "Sin danos") << endl;
        cout << "----------------------------------------" << endl;
    }
};

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        } else {
            cout << "[Error] Entrada invalida. Ingrese un numero entero." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string leerTextoNoVacio(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        getline(cin, texto);
        if (!texto.empty()) {
            return texto;
        }
        cout << "[Error] Este campo no puede quedar vacio." << endl;
    }
}

bool codigoExiste(const vector<Computadora>& lista, const string& codigo) {
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == codigo) {
            return true;
        }
    }
    return false;
}

void registrarComputadora(vector<Computadora>& lista, int numeroRegistro) {
    cout << "\n--- Registro de Computadora #" << numeroRegistro << " ---" << endl;

    string codigo;
    while (true) {
        codigo = leerTextoNoVacio("Codigo del equipo (ej. PC-01): ");
        if (!codigoExiste(lista, codigo)) {
            break;
        }
        cout << "[Error] Ya existe una computadora con ese codigo." << endl;
    }

    string marca = leerTextoNoVacio("Marca (ej. Dell, HP, Lenovo): ");

    int ram = 0;
    while (true) {
        ram = leerEntero("Memoria RAM en GB (mayor que 0): ");
        if (ram > 0) {
            break;
        }
        cout << "[Error] La memoria RAM debe ser mayor que cero." << endl;
    }

    Computadora nuevaPC(codigo, marca, ram);
    lista.push_back(nuevaPC);
    cout << "[OK] Computadora agregada al laboratorio." << endl;
}

void mostrarTodas(const vector<Computadora>& lista) {
    cout << "\n===== EQUIPOS DEL LABORATORIO LOS SABIOS =====" << endl;
    for (size_t i = 0; i < lista.size(); i++) {
        cout << "Equipo #" << (i + 1) << endl;
        lista[i].mostrarInformacion();
    }
}

int seleccionarEquipo(const vector<Computadora>& lista) {
    cout << "\n--- Seleccione un equipo ---" << endl;
    for (size_t i = 0; i < lista.size(); i++) {
        cout << (i + 1) << ". [" << lista[i].getCodigo() << "] "
             << lista[i].getMarca() << " (" << lista[i].getMemoriaRAM() << " GB) - "
             << (lista[i].getDanada() ? "Danada" : (lista[i].getDisponible() ? "Disponible" : "Ocupada"))
             << endl;
    }
    cout << "0. Volver al menu principal" << endl;

    int seleccion = leerEntero("Numero de equipo: ");
    if (seleccion == 0) {
        return -1;
    }
    if (seleccion < 1 || seleccion > static_cast<int>(lista.size())) {
        cout << "[Error] Seleccion fuera de rango." << endl;
        return -1;
    }
    return seleccion - 1;
}

void menuOperacionesEquipo(Computadora& pc) {
    int op = 0;
    do {
        cout << "\n=== Gestionando [" << pc.getCodigo() << " - " << pc.getMarca() << "] ===" << endl;
        cout << "1. Asignar equipo" << endl;
        cout << "2. Liberar equipo" << endl;
        cout << "3. Reportar dano" << endl;
        cout << "4. Reparar equipo" << endl;
        cout << "5. Actualizar memoria RAM" << endl;
        cout << "6. Mostrar informacion" << endl;
        cout << "0. Volver al menu principal" << endl;

        op = leerEntero("Elija una opcion: ");

        switch (op) {
            case 1:
                pc.asignar();
                break;
            case 2:
                pc.liberar();
                break;
            case 3:
                pc.reportarDano();
                break;
            case 4:
                pc.reparar();
                break;
            case 5: {
                int nuevaRAM = leerEntero("Ingrese la nueva memoria RAM (GB): ");
                if (pc.setMemoriaRAM(nuevaRAM)) {
                    cout << "[OK] Memoria RAM actualizada a " << pc.getMemoriaRAM() << " GB." << endl;
                }
                break;
            }
            case 6:
                pc.mostrarInformacion();
                break;
            case 0:
                cout << "Volviendo al menu principal..." << endl;
                break;
            default:
                cout << "[Error] Opcion invalida." << endl;
                break;
        }
    } while (op != 0);
}

int main() {
    vector<Computadora> laboratorio;

    cout << "================================================" << endl;
    cout << "  LABORATORIO DE INFORMATICA - LOS SABIOS" << endl;
    cout << "     Control de Inventario y Asignacion" << endl;
    cout << "================================================" << endl;

    int cantidadInicial = 0;
    while (cantidadInicial < 3) {
        cantidadInicial = leerEntero("Cuantas computadoras desea registrar inicialmente? (Minimo 3): ");
        if (cantidadInicial < 3) {
            cout << "[Aviso] Debe registrar al menos 3 computadoras." << endl;
        }
    }

    for (int i = 1; i <= cantidadInicial; i++) {
        registrarComputadora(laboratorio, i);
    }

    int opcion = 0;
    do {
        cout << "\n========== MENU PRINCIPAL ==========" << endl;
        cout << "1. Elegir un equipo y ejecutar operaciones" << endl;
        cout << "2. Mostrar todos los equipos" << endl;
        cout << "3. Registrar nueva computadora" << endl;
        cout << "4. Salir" << endl;

        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: {
                int indice = seleccionarEquipo(laboratorio);
                if (indice != -1) {
                    menuOperacionesEquipo(laboratorio[indice]);
                }
                break;
            }
            case 2:
                mostrarTodas(laboratorio);
                break;
            case 3:
                registrarComputadora(laboratorio, static_cast<int>(laboratorio.size()) + 1);
                break;
            case 4:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "[Error] Opcion no valida." << endl;
                break;
        }
    } while (opcion != 4);

    return 0;
}
