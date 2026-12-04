#ifndef CATALOGO_H
#define CATALOGO_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct producto {
    string codigo_de_barras;
    string categoria;
    string descripcion;
    string unidad_medida;
    float precio_venta;
};

// PERMITE QUE SOLO PUEDA LEER NUMEROS ENTEROS, MAS NO CARACTERES
int leer_numero_cat() {
    int numero;

    cin >> numero;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "ERROR, INGRESE SOLO NUMEROS: ";
        cin >> numero;
    }

    return numero;
}

// PERMITE QUE SOLO PUEDA LEER DECIMALES, MAS NO CARACTERES
float leer_decimal_cat() {
    float numero;

    cin >> numero;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "ERROR, INGRESE SOLO NUMEROS: ";
        cin >> numero;
    }

    return numero;
}

// PERMITE CALCULAR EL VALOR DEL PRODUCTO SIN IGV (18%)
float calcular_valor_sin_igv(float precio) {
    float base;

    base = precio / 1.18;

    return base;
}

// PERMITE CALCULAR EL IGV (18%) DEL PRECIO DE VENTA
float calcular_igv(float precio) {
    float igv;

    igv = precio - calcular_valor_sin_igv(precio);

    return igv;
}

// PERMITE VERIFICAR QUE EL PRECIO SEA POSITIVO
bool validar_precio_positivo(float precio) {
    if (precio <= 0) {
        cout << "ERROR, INGRESAR UN PRECIO ADECUADO" << endl;
        return false;
    }

    return true;
}

// PERMITE CONFIRMAR ANTES DE REALIZAR LAS ACCIONES DEL CATALOGO
bool pedir_confirmacion_cat(char respuesta) {
    if (respuesta == 'S' || respuesta == 's') {
        return true;
    }

    return false;
}

// PERMITE VALIDAR QUE EL CODIGO DE BARRAS SEA ESCRITO Y CONTADO CORRECTAMENTE (8 DIGITOS)
bool validar_codigo_barras(string codigo) {
    if (codigo.length() != 8) {
        return false;
    }

    for (int i = 0; i < 8; i++) {
        if (codigo[i] < '0' || codigo[i] > '9') {
            return false;
        }
    }

    return true;
}

// PERMITE VALIDAR QUE LA DESCRIPCION NO ESTE VACIA
bool validar_descripcion(string descripcion) {
    if (descripcion.length() == 0) {
        cout << "ERROR, LA DESCRIPCION NO PUEDE ESTAR VACIA" << endl;
        return false;
    }

    return true;
}

// PERMITE VERIFICAR SI EL CODIGO DE BARRAS YA EXISTE EN EL CATALOGO
bool existe_codigo_en_catalogo(const vector<producto> &catalogo, string codigo) {
    int total = catalogo.size();

    for (int i = 0; i < total; i++) {
        if (catalogo[i].codigo_de_barras == codigo) {
            return true;
        }
    }

    return false;
}

// PERMITE BUSCAR LA POSICION DE UN PRODUCTO POR CODIGO DE BARRAS
int buscar_indice_por_codigo(const vector<producto> &catalogo, string codigo) {
    int total = catalogo.size();

    for (int i = 0; i < total; i++) {
        if (catalogo[i].codigo_de_barras == codigo) {
            return i;
        }
    }

    return -1;
}

// PERMITE ELEGIR LA CATEGORIA DEL PRODUCTO
string pedir_categoria_producto() {
    int opcion;

    cout << "CATEGORIA DEL PRODUCTO:" << endl;
    cout << "1. ABARROTES" << endl;
    cout << "2. BEBIDAS" << endl;
    cout << "3. LACTEOS" << endl;
    cout << "4. LIMPIEZA" << endl;
    cout << "SELECCIONE LA CATEGORIA: ";
    opcion = leer_numero_cat();

    while (opcion < 1 || opcion > 4) {
        cout << "ERROR, SELECCIONE 1, 2, 3 o 4: ";
        opcion = leer_numero_cat();
    }

    if (opcion == 1) {
        return "Abarrotes";
    } else if (opcion == 2) {
        return "Bebidas";
    } else if (opcion == 3) {
        return "Lacteos";
    }

    return "Limpieza";
}

// PERMITE ELEGIR LA UNIDAD DE MEDIDA DEL PRODUCTO
string pedir_unidad_medida() {
    int opcion;

    cout << "UNIDAD DE MEDIDA:" << endl;
    cout << "1. UNIDAD (und)" << endl;
    cout << "2. KILOGRAMO (kg)" << endl;
    cout << "3. LITRO (lt)" << endl;
    cout << "SELECCIONE LA UNIDAD: ";
    opcion = leer_numero_cat();

    while (opcion < 1 || opcion > 3) {
        cout << "ERROR, SELECCIONE 1, 2 o 3: ";
        opcion = leer_numero_cat();
    }

    if (opcion == 1) {
        return "und";
    } else if (opcion == 2) {
        return "kg";
    }

    return "lt";
}

// PERMITE ELEGIR EL DATO A MODIFICAR DE UN PRODUCTO
int pedir_campo_modificar() {
    int opcion;

    cout << "DATO A MODIFICAR:" << endl;
    cout << "1. PRECIO DE VENTA" << endl;
    cout << "2. CATEGORIA" << endl;
    cout << "3. UNIDAD DE MEDIDA" << endl;
    cout << "4. DESCRIPCION" << endl;
    cout << "SELECCIONE LA OPCION: ";
    opcion = leer_numero_cat();

    while (opcion < 1 || opcion > 4) {
        cout << "ERROR, SELECCIONE 1, 2, 3 o 4: ";
        opcion = leer_numero_cat();
    }

    return opcion;
}

// PERMITE REGISTRAR LOS DATOS DEL PRODUCTO
void registrar_datos_producto(producto &p) {
    cout << "--- DATOS DEL PRODUCTO ---" << endl;
    cout << "CODIGO DE BARRAS (8 DIGITOS): ";
    cin >> p.codigo_de_barras;

    while (validar_codigo_barras(p.codigo_de_barras) == false) {
        cout << "ERROR, EL CODIGO DE BARRAS DEBE TENER 8 DIGITOS NUMERICOS: ";
        cin >> p.codigo_de_barras;
    }

    p.categoria = pedir_categoria_producto();

    cin.ignore(1000, '\n');
    cout << "DESCRIPCION DEL PRODUCTO: ";
    getline(cin, p.descripcion);

    while (validar_descripcion(p.descripcion) == false) {
        cout << "INGRESE DESCRIPCION DEL PRODUCTO: ";
        getline(cin, p.descripcion);
    }

    p.unidad_medida = pedir_unidad_medida();

    cout << "PRECIO DE VENTA (S/.): ";
    p.precio_venta = leer_decimal_cat();

    while (validar_precio_positivo(p.precio_venta) == false) {
        cout << "INGRESE PRECIO DE VENTA (S/.): ";
        p.precio_venta = leer_decimal_cat();
    }
}

// PERMITE MOSTRAR LA FICHA COMPLETA DE UN PRODUCTO
void mostrar_producto(const producto &p) {
    cout << "       FICHA DE CATALOGO - PRODUCTO     " << endl;
    cout << "Codigo de Barras : " << p.codigo_de_barras << endl;
    cout << "Categoria        : " << p.categoria << endl;
    cout << "Descripcion      : " << p.descripcion << endl;
    cout << "Unidad de Medida : " << p.unidad_medida << endl;
    cout << "Precio de Venta  : S/. " << fixed << setprecision(2) << p.precio_venta << endl;
    cout << "Valor sin IGV    : S/. " << fixed << setprecision(2) << calcular_valor_sin_igv(p.precio_venta) << endl;
    cout << "IGV (18%)        : S/. " << fixed << setprecision(2) << calcular_igv(p.precio_venta) << endl;
    cout << "----------------------------------------" << endl;
}

// PERMITE REALIZAR LA OPERACION DE REGISTRO EN EL CATALOGO
bool ejecutar_registro(vector<producto> &catalogo) {
    producto p;
    registrar_datos_producto(p);

    if (existe_codigo_en_catalogo(catalogo, p.codigo_de_barras) == true) {
        cout << "ERROR, EL CODIGO DE BARRAS YA EXISTE EN EL CATALOGO" << endl;
        return false;
    }

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI REGISTRAR PRODUCTO O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_cat(caracter);

    if (respuesta == false) {
        cout << "OPERACION DE REGISTRO CANCELADA." << endl;
        return false;
    }

    catalogo.push_back(p);
    cout << "SE REGISTRO EL PRODUCTO EN EL CATALOGO CORRECTAMENTE" << endl;
    return true;
}

// PERMITE REALIZAR LA OPERACION DE MODIFICAR UN PRODUCTO
bool ejecutar_modificacion(vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "ERROR, EL CATALOGO ESTA VACIO" << endl;
        return false;
    }

    string codigo;
    cout << "INGRESE CODIGO DE BARRAS A MODIFICAR: ";
    cin >> codigo;

    int indice = buscar_indice_por_codigo(catalogo, codigo);

    if (indice == -1) {
        cout << "ERROR, PRODUCTO NO ENCONTRADO EN EL CATALOGO" << endl;
        return false;
    }

    mostrar_producto(catalogo[indice]);

    int campo = pedir_campo_modificar();

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI MODIFICAR PRODUCTO O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_cat(caracter);

    if (respuesta == false) {
        cout << "OPERACION DE MODIFICACION CANCELADA." << endl;
        return false;
    }

    if (campo == 1) {
        float nuevo_precio;
        cout << "NUEVO PRECIO DE VENTA (S/.): ";
        nuevo_precio = leer_decimal_cat();

        while (validar_precio_positivo(nuevo_precio) == false) {
            cout << "NUEVO PRECIO DE VENTA (S/.): ";
            nuevo_precio = leer_decimal_cat();
        }

        catalogo[indice].precio_venta = nuevo_precio;
        cout << "PRECIO ACTUALIZADO CORRECTAMENTE" << endl;
    } else if (campo == 2) {
        catalogo[indice].categoria = pedir_categoria_producto();
        cout << "CATEGORIA ACTUALIZADA CORRECTAMENTE" << endl;
    } else if (campo == 3) {
        catalogo[indice].unidad_medida = pedir_unidad_medida();
        cout << "UNIDAD DE MEDIDA ACTUALIZADA CORRECTAMENTE" << endl;
    } else {
        string nueva_desc;
        cin.ignore(1000, '\n');
        cout << "NUEVA DESCRIPCION: ";
        getline(cin, nueva_desc);

        while (validar_descripcion(nueva_desc) == false) {
            cout << "NUEVA DESCRIPCION: ";
            getline(cin, nueva_desc);
        }

        catalogo[indice].descripcion = nueva_desc;
        cout << "DESCRIPCION ACTUALIZADA CORRECTAMENTE" << endl;
    }

    return true;
}

// PERMITE REALIZAR LA OPERACION DE ELIMINAR UN PRODUCTO
bool ejecutar_eliminacion(vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "ERROR, EL CATALOGO ESTA VACIO" << endl;
        return false;
    }

    string codigo;
    cout << "INGRESE CODIGO DE BARRAS A ELIMINAR: ";
    cin >> codigo;

    int indice = buscar_indice_por_codigo(catalogo, codigo);

    if (indice == -1) {
        cout << "ERROR, PRODUCTO NO ENCONTRADO EN EL CATALOGO" << endl;
        return false;
    }

    mostrar_producto(catalogo[indice]);

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI ELIMINAR PRODUCTO O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_cat(caracter);

    if (respuesta == false) {
        cout << "OPERACION DE ELIMINACION CANCELADA." << endl;
        return false;
    }

    catalogo.erase(catalogo.begin() + indice);
    cout << "SE ELIMINO EL PRODUCTO DEL CATALOGO CORRECTAMENTE" << endl;
    return true;
}

// PERMITE LISTAR TODOS LOS PRODUCTOS DEL CATALOGO
void listar_catalogo(const vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "\n[AVISO] El catalogo de productos esta actualmente vacio." << endl;
        return;
    }

    int total = catalogo.size();

    cout << "\n         LISTADO GENERAL DE CATALOGO    " << endl;
    for (int i = 0; i < total; i++) {
        cout << "Producto #" << (i + 1) << endl;
        cout << " - Codigo      : " << catalogo[i].codigo_de_barras << endl;
        cout << " - Categoria   : " << catalogo[i].categoria << endl;
        cout << " - Descripcion : " << catalogo[i].descripcion << endl;
        cout << " - Unidad      : " << catalogo[i].unidad_medida << endl;
        cout << " - Precio      : S/. " << fixed << setprecision(2) << catalogo[i].precio_venta << endl;
    }
}

// PERMITE BUSCAR UN PRODUCTO POR SU CODIGO DE BARRAS
void buscar_producto_por_codigo(const vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "\n[AVISO] No hay productos registrados para buscar." << endl;
        return;
    }

    string codigo_buscado;
    cout << "\nIngrese el codigo de barras a buscar: ";
    cin >> codigo_buscado;

    int indice = buscar_indice_por_codigo(catalogo, codigo_buscado);

    if (indice != -1) {
        cout << "\n[ENCONTRADO] ¡Producto localizado en el sistema!" << endl;
        mostrar_producto(catalogo[indice]);
    } else {
        cout << "\n[ERROR] El codigo de barras ingresado no se encuentra registrado." << endl;
    }
}

// PERMITE FILTRAR PRODUCTOS POR CATEGORIA
void filtrar_por_categoria(const vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "\n[AVISO] El catalogo esta vacio." << endl;
        return;
    }

    string categoria = pedir_categoria_producto();
    int total = catalogo.size();
    int contador = 0;

    cout << "\n--- PRODUCTOS EN CATEGORIA: " << categoria << " ---" << endl;
    for (int i = 0; i < total; i++) {
        if (catalogo[i].categoria == categoria) {
            contador++;
            cout << contador << ". " << catalogo[i].codigo_de_barras
                 << " - " << catalogo[i].descripcion
                 << " (" << catalogo[i].unidad_medida << ")"
                 << " - S/. " << fixed << setprecision(2) << catalogo[i].precio_venta << endl;
        }
    }

    if (contador == 0) {
        cout << "[AVISO] No hay productos registrados en esa categoria." << endl;
    }
}

// PERMITE CALCULAR EL PORCENTAJE DE PRODUCTOS DE UNA CATEGORIA
float porcentaje_categoria(const vector<producto> &catalogo, string categoria) {
    int total = catalogo.size();

    if (total == 0) {
        return 0.0;
    }

    int contador = 0;
    for (int i = 0; i < total; i++) {
        if (catalogo[i].categoria == categoria) {
            contador++;
        }
    }

    float resultado_porcentaje;
    resultado_porcentaje = ((static_cast<float>(contador)) / total) * 100;

    return resultado_porcentaje;
}

// LA PRINCIPAL DE ESTE MODULO
bool estado_operacion_catalogo(vector<producto> &catalogo, int tipo_operacion) {
    switch (tipo_operacion) {
        case 1: {
            bool registro;
            registro = ejecutar_registro(catalogo);
            return registro;
        }
        case 2: {
            bool modificacion;
            modificacion = ejecutar_modificacion(catalogo);
            return modificacion;
        }
        case 3: {
            bool eliminacion;
            eliminacion = ejecutar_eliminacion(catalogo);
            return eliminacion;
        }
        default: {
            cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
            return false;
        }
    }
}

#endif
