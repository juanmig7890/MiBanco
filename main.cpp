#include<iostream>
#include<string>
using namespace std;

struct cliente {
    string nombre;
    double saldo;
};

cliente clientes[100];
int total_clientes = 0;

int buscar_cliente(string nombre) {
    for (int i = 0; i < total_clientes; i++) {
        if (clientes[i].nombre == nombre) {
            return i;
        }
    }
    return -1; // No encontrado
}

void agregar_cliente() {
    if (total_clientes >= 100) {
        cout << "numero maximo de clientes" << endl;
        return;
    }
    string nombre;
    cout << "ingrese el nombre del cliente: ";
    cin >> nombre;
    if (buscar_cliente(nombre) != -1) { // corregido
        cout << "el cliente ya existe" << endl;
        return;
    }
    clientes[total_clientes].nombre = nombre;
    clientes[total_clientes].saldo = 0;
    total_clientes++;
    cout << "cliente agregado existosamente" << endl;
}

void lista_clientes() {
    if (total_clientes == 0) {
        cout << "no hay clientes." << endl;
        return;
    }
    for (int i = 0; i < total_clientes; i++) {
        cout << "cliente: " << clientes[i].nombre
             << " saldo: " << clientes[i].saldo << endl;
    }
}

void consignar() {
    string nombre;
    double monto;
    cout << "ingrese el nombre del cliente: ";
    cin >> nombre;
    int buscar = buscar_cliente(nombre);
    if (buscar == -1) {
        cout << "el cliente no existe" << endl;
        return;
    }
    cout << "ingrese el monto a consignar: ";
    cin >> monto;
    clientes[buscar].saldo += monto;
    cout << "monto depositado." << endl;
}

void retirar() {
    string nombre;
    double monto;
    cout << "ingrese el nombre del cliente: ";
    cin >> nombre;
    int buscar = buscar_cliente(nombre);
    if (buscar == -1) {
        cout << "el cliente no existe" << endl;
        return;
    }
    cout << "ingrese el monto a retirar: ";
    cin >> monto;
    if (clientes[buscar].saldo < monto) { // validación
        cout << "saldo insuficiente" << endl;
        return;
    }
    clientes[buscar].saldo -= monto;
    cout << "monto retirado." << endl;
}

void transferir() {
    string salida, entrada;
    double monto;
    cout << "nombre del cliente origen: ";
    cin >> salida;
    cout << "nombre del cliente destino: ";
    cin >> entrada;
    int buscar = buscar_cliente(salida);
    int buscar2 = buscar_cliente(entrada);
    if (buscar == -1 || buscar2 == -1) {
        cout << "alguno de los 2 clientes no existe" << endl;
        return;
    }
    cout << "ingrese el monto a transferir: ";
    cin >> monto;
    if (clientes[buscar].saldo < monto) {
        cout << "el cliente origen no tiene saldo suficiente" << endl;
        return;
    }
    clientes[buscar].saldo -= monto;
    clientes[buscar2].saldo += monto;
    cout << "transferencia exitosa." << endl;
}

void total() {
    double suma = 0;
    for (int i = 0; i < total_clientes; i++) {
        suma += clientes[i].saldo;
    }
    cout << "el total de la suma es: " << suma << endl;
}

int main() {
    int opcion;
    do {
        cout << "\nMENU MI BANCO\n";
        cout << " 1. agregar cliente \n";
        cout << " 2. lista de clientes\n";
        cout << " 3. consignar\n";
        cout << " 4. retirar\n";
        cout << " 5. transferir\n";
        cout << " 6. totales\n";
        cout << " 0. salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: agregar_cliente(); break;
            case 2: lista_clientes(); break;
            case 3: consignar(); break;
            case 4: retirar(); break;
            case 5: transferir(); break;
            case 6: total(); break;
            case 0: cout << "saliendo del sistema." << endl; break;
            default: cout << "opcion invalida." << endl; break;
        }
    } while (opcion != 0);
    return 0;
}
