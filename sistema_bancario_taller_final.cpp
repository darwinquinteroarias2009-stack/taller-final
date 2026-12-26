#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Datos de cada movimiento
struct Movimiento {
    int cuenta;
    string tipo, concepto;
    double valor;
};

// Clase para los usuarios del banco
class Usuario {
private:
    int id;
    string nombre, usuario, clave, rol;
    bool activo;

public:
    Usuario() {
        id = 0;
        activo = true;
    }

    Usuario(int i, string n, string u, string c, string r) {
        id = i;
        nombre = n;
        usuario = u;
        clave = c;
        rol = r;
        activo = true;
    }

    ~Usuario() {}

    int getId() { return id; }
    string getNombre() { return nombre; }
    string getUsuario() { return usuario; }
    string getClave() { return clave; }
    string getRol() { return rol; }
    bool getActivo() { return activo; }
    void setActivo(bool estado) { activo = estado; }
    void setClave(string nueva) { clave = nueva; }
};

// Clase para las cuentas bancarias
class Cuenta {
private:
    int numero, idCliente;
    string tipo, estado;
    double saldo;

public:
    Cuenta() {
        numero = 0;
        idCliente = 0;
        saldo = 0;
        estado = "ACTIVA";
    }

    Cuenta(int n, int id, string t) {
        numero = n;
        idCliente = id;
        tipo = t;
        saldo = 0;
        estado = "ACTIVA";
    }

    ~Cuenta() {}

    int getNumero() { return numero; }
    int getIdCliente() { return idCliente; }
    string getTipo() { return tipo; }
    string getEstado() { return estado; }
    double getSaldo() { return saldo; }
    void setEstado(string e) { estado = e; }

    void depositar(double valor) {
        if (valor > 0) saldo += valor;
    }

    bool retirar(double valor) {
        if (valor > 0 && valor <= saldo) {
            saldo -= valor;
            return true;
        }
        return false;
    }
};

// Clase principal del banco
class Banco {
private:
    Usuario usuarios[100];
    Cuenta cuentas[200];
    Movimiento movimientos[500];
    int totalUsuarios = 0, totalCuentas = 0, totalMovimientos = 0;
    int siguienteCuenta = 100001;

    int buscarUsuario(string nombreUsuario) {
        for (int i = 0; i < totalUsuarios; i++)
            if (usuarios[i].getUsuario() == nombreUsuario) return i;
        return -1;
    }

    int buscarId(int id) {
        for (int i = 0; i < totalUsuarios; i++)
            if (usuarios[i].getId() == id) return i;
        return -1;
    }

    int buscarCuenta(int numero, int idCliente) {
        for (int i = 0; i < totalCuentas; i++)
            if (cuentas[i].getNumero() == numero &&
                cuentas[i].getIdCliente() == idCliente) return i;
        return -1;
    }

    void registrarMovimiento(int cuenta, string tipo,
                             double valor, string concepto) {
        if (totalMovimientos >= 500) {
            cout << "No se pueden guardar mas movimientos.\n";
            return;
        }
        movimientos[totalMovimientos].cuenta = cuenta;
        movimientos[totalMovimientos].tipo = tipo;
        movimientos[totalMovimientos].valor = valor;
        movimientos[totalMovimientos].concepto = concepto;
        totalMovimientos++;
    }

    void listarCuentas(int idCliente) {
        bool hay = false;
        cout << "\n--- CUENTAS ---\n";
        for (int i = 0; i < totalCuentas; i++) {
            if (cuentas[i].getIdCliente() == idCliente) {
                cout << "Numero: " << cuentas[i].getNumero()
                     << " | Tipo: " << cuentas[i].getTipo()
                     << " | Saldo: $" << fixed << setprecision(2)
                     << cuentas[i].getSaldo()
                     << " | Estado: " << cuentas[i].getEstado() << "\n";
                hay = true;
            }
        }
        if (!hay) cout << "No tiene cuentas.\n";
    }

    void crearUsuario(string rol) {
        if (totalUsuarios >= 100) {
            cout << "Limite de usuarios alcanzado.\n";
            return;
        }

        string nombre, usuario, clave;
        cout << "Nombre completo: ";
        getline(cin, nombre);
        cout << "Nombre de usuario: ";
        getline(cin, usuario);

        if (buscarUsuario(usuario) != -1) {
            cout << "Ese usuario ya existe.\n";
            return;
        }

        cout << "Contrasena: ";
        getline(cin, clave);

        usuarios[totalUsuarios] =
            Usuario(totalUsuarios + 1, nombre, usuario, clave, rol);
        cout << "Registro exitoso. ID: " << totalUsuarios + 1 << "\n";
        totalUsuarios++;
    }

    void listarUsuarios(string rol) {
        bool hay = false;
        for (int i = 0; i < totalUsuarios; i++) {
            if (usuarios[i].getRol() == rol) {
                cout << "ID: " << usuarios[i].getId()
                     << " | Nombre: " << usuarios[i].getNombre()
                     << " | Usuario: " << usuarios[i].getUsuario()
                     << " | Estado: "
                     << (usuarios[i].getActivo() ? "ACTIVO" : "INACTIVO")
                     << "\n";
                hay = true;
            }
        }
        if (!hay) cout << "No hay registros.\n";
    }

    void abrirCuenta() {
        int id, opcion;
        cout << "ID del cliente: ";
        cin >> id;
        cout << "1. Ahorros\n2. Corriente\nTipo de cuenta: ";
        cin >> opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int p = buscarId(id);
        if (p == -1 || usuarios[p].getRol() != "CLIENTE") {
            cout << "Cliente no encontrado.\n";
            return;
        }
        if (opcion != 1 && opcion != 2) {
            cout << "Opcion incorrecta.\n";
            return;
        }
        if (totalCuentas >= 200) {
            cout << "Limite de cuentas alcanzado.\n";
            return;
        }

        string tipo = (opcion == 1) ? "AHORROS" : "CORRIENTE";
        cuentas[totalCuentas] = Cuenta(siguienteCuenta, id, tipo);
        cout << "Cuenta creada. Numero: " << siguienteCuenta << "\n";
        siguienteCuenta++;
        totalCuentas++;
    }

    void cambiarEstadoCuenta() {
        int numero, opcion;
        cout << "Numero de cuenta: ";
        cin >> numero;
        cout << "1. Bloquear\n2. Desbloquear\nOpcion: ";
        cin >> opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < totalCuentas; i++) {
            if (cuentas[i].getNumero() == numero) {
                if (opcion == 1) cuentas[i].setEstado("BLOQUEADA");
                else if (opcion == 2) cuentas[i].setEstado("ACTIVA");
                else {
                    cout << "Opcion incorrecta.\n";
                    return;
                }
                cout << "Estado actualizado.\n";
                return;
            }
        }
        cout << "Cuenta no encontrada.\n";
    }

    void menuAdmin() {
        int op;
        do {
            cout << "\n--- ADMINISTRADOR ---\n"
                 << "1. Crear trabajador\n"
                 << "2. Listar trabajadores\n"
                 << "3. Desactivar trabajador\n"
                 << "0. Cerrar sesion\nOpcion: ";
            cin >> op;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (op == 1) crearUsuario("TRABAJADOR");
            else if (op == 2) listarUsuarios("TRABAJADOR");
            else if (op == 3) {
                int id;
                cout << "ID del trabajador: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                int p = buscarId(id);
                if (p != -1 && usuarios[p].getRol() == "TRABAJADOR") {
                    usuarios[p].setActivo(false);
                    cout << "Trabajador desactivado.\n";
                } else cout << "Trabajador no encontrado.\n";
            }
            else if (op != 0) cout << "Opcion incorrecta.\n";
        } while (op != 0);
    }

    void menuTrabajador() {
        int op;
        do {
            cout << "\n--- TRABAJADOR ---\n"
                 << "1. Registrar cliente\n"
                 << "2. Abrir cuenta\n"
                 << "3. Listar clientes\n"
                 << "4. Listar cuentas\n"
                 << "5. Bloquear/desbloquear cuenta\n"
                 << "0. Cerrar sesion\nOpcion: ";
            cin >> op;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (op == 1) crearUsuario("CLIENTE");
            else if (op == 2) abrirCuenta();
            else if (op == 3) listarUsuarios("CLIENTE");
            else if (op == 4) {
                for (int i = 0; i < totalCuentas; i++)
                    cout << cuentas[i].getNumero()
                         << " | Cliente ID: " << cuentas[i].getIdCliente()
                         << " | " << cuentas[i].getTipo()
                         << " | $" << cuentas[i].getSaldo()
                         << " | " << cuentas[i].getEstado() << "\n";
                if (totalCuentas == 0) cout << "No hay cuentas.\n";
            }
            else if (op == 5) cambiarEstadoCuenta();
            else if (op != 0) cout << "Opcion incorrecta.\n";
        } while (op != 0);
    }

    void depositar(int id) {
        int numero;
        double valor;
        listarCuentas(id);
        cout << "Numero de cuenta: ";
        cin >> numero;
        cout << "Valor a depositar: ";
        cin >> valor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int p = buscarCuenta(numero, id);
        if (p == -1) cout << "Cuenta no encontrada.\n";
        else if (cuentas[p].getEstado() != "ACTIVA")
            cout << "La cuenta esta bloqueada.\n";
        else if (valor <= 0) cout << "Valor incorrecto.\n";
        else {
            cuentas[p].depositar(valor);
            registrarMovimiento(numero, "DEPOSITO", valor, "Deposito");
            cout << "Deposito realizado. Saldo: $" << cuentas[p].getSaldo() << "\n";
        }
    }

    void retirar(int id) {
        int numero;
        double valor;
        listarCuentas(id);
        cout << "Numero de cuenta: ";
        cin >> numero;
        cout << "Valor a retirar: ";
        cin >> valor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int p = buscarCuenta(numero, id);
        if (p == -1) cout << "Cuenta no encontrada.\n";
        else if (cuentas[p].getEstado() != "ACTIVA")
            cout << "La cuenta esta bloqueada.\n";
        else if (cuentas[p].retirar(valor)) {
            registrarMovimiento(numero, "RETIRO", valor, "Retiro");
            cout << "Retiro realizado. Saldo: $" << cuentas[p].getSaldo() << "\n";
        } else cout << "Valor incorrecto o saldo insuficiente.\n";
    }

    void transferir(int id) {
        int origen, destino;
        double valor;
        listarCuentas(id);
        cout << "Cuenta de origen: ";
        cin >> origen;
        cout << "Cuenta de destino: ";
        cin >> destino;
        cout << "Valor a transferir: ";
        cin >> valor;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int a = buscarCuenta(origen, id);
        int b = buscarCuenta(destino, id);

        if (a == -1 || b == -1) cout << "Las cuentas deben ser propias.\n";
        else if (a == b) cout << "Seleccione cuentas diferentes.\n";
        else if (cuentas[a].getEstado() != "ACTIVA" ||
                 cuentas[b].getEstado() != "ACTIVA")
            cout << "Las cuentas deben estar activas.\n";
        else if (cuentas[a].retirar(valor)) {
            cuentas[b].depositar(valor);
            registrarMovimiento(origen, "TRANSFERENCIA ENVIADA", valor,
                                "A cuenta " + to_string(destino));
            registrarMovimiento(destino, "TRANSFERENCIA RECIBIDA", valor,
                                "Desde cuenta " + to_string(origen));
            cout << "Transferencia realizada.\n";
        } else cout << "Valor incorrecto o saldo insuficiente.\n";
    }

    void verMovimientos(int id) {
        int numero;
        listarCuentas(id);
        cout << "Numero de cuenta: ";
        cin >> numero;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (buscarCuenta(numero, id) == -1) {
            cout << "Cuenta no encontrada.\n";
            return;
        }

        bool hay = false;
        for (int i = 0; i < totalMovimientos; i++) {
            if (movimientos[i].cuenta == numero) {
                cout << movimientos[i].tipo << " | $"
                     << fixed << setprecision(2) << movimientos[i].valor
                     << " | " << movimientos[i].concepto << "\n";
                hay = true;
            }
        }
        if (!hay) cout << "No hay movimientos.\n";
    }

    void cambiarClave(int id) {
        string actual, nueva;
        cout << "Contrasena actual: ";
        getline(cin, actual);
        int p = buscarId(id);

        if (p == -1 || usuarios[p].getClave() != actual) {
            cout << "Contrasena incorrecta.\n";
            return;
        }

        cout << "Nueva contrasena: ";
        getline(cin, nueva);
        if (nueva.length() < 4) cout << "Debe tener minimo 4 caracteres.\n";
        else {
            usuarios[p].setClave(nueva);
            cout << "Contrasena cambiada.\n";
        }
    }

    void menuCliente(int id) {
        int op;
        do {
            cout << "\n--- CLIENTE ---\n"
                 << "1. Consultar cuentas y saldos\n"
                 << "2. Depositar dinero\n"
                 << "3. Retirar dinero\n"
                 << "4. Transferir entre mis cuentas\n"
                 << "5. Consultar movimientos\n"
                 << "6. Cambiar contrasena\n"
                 << "0. Cerrar sesion\nOpcion: ";
            cin >> op;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (op) {
                case 1: listarCuentas(id); break;
                case 2: depositar(id); break;
                case 3: retirar(id); break;
                case 4: transferir(id); break;
                case 5: verMovimientos(id); break;
                case 6: cambiarClave(id); break;
                case 0: cout << "Sesion cerrada.\n"; break;
                default: cout << "Opcion incorrecta.\n";
            }
        } while (op != 0);
    }

public:
    Banco() {
        usuarios[0] = Usuario(1, "Administrador", "admin",
                             "admin123", "ADMIN");
        totalUsuarios = 1;
    }

    ~Banco() {}

    void iniciarSesion() {
        string usuario, clave;
        cout << "\nUsuario: ";
        getline(cin, usuario);
        cout << "Contrasena: ";
        getline(cin, clave);

        int p = buscarUsuario(usuario);
        if (p == -1 || usuarios[p].getClave() != clave ||
            !usuarios[p].getActivo()) {
            cout << "Datos incorrectos o usuario inactivo.\n";
            return;
        }

        cout << "Bienvenido, " << usuarios[p].getNombre() << "\n";
        if (usuarios[p].getRol() == "ADMIN") menuAdmin();
        else if (usuarios[p].getRol() == "TRABAJADOR") menuTrabajador();
        else menuCliente(usuarios[p].getId());
    }

    void ejecutar() {
        int op;
        do {
            cout << "\n===== SISTEMA BANCARIO =====\n"
                 << "1. Iniciar sesion\n"
                 << "0. Salir\nOpcion: ";
            cin >> op;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (op == 1) iniciarSesion();
            else if (op != 0) cout << "Opcion incorrecta.\n";
        } while (op != 0);

        cout << "Programa finalizado.\n";
    }
};

int main() {
    Banco banco;
    banco.ejecutar();
    return 0;
}
