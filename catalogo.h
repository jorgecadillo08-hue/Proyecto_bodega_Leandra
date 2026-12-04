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
int leer_numero_catalogo() {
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
float leer_decimal_catalogo() {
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

// PERMITE CONFIRMAR ANTES DE REALIZAR UNA ACCION EN EL CATALOGO
bool pedir_confirmacion_catalogo(char respuesta) {
    if (respuesta == 'S' || respuesta == 's') {
        return true;
    }

    return false;
}

// PERMITE CALCULAR EL VALOR DEL PRODUCTO SIN IGV (18%)
float calcular_valor_sin_igv(float precio) {
    float base;

    base = precio / 1.18;

    return base;
}

// PERMITE CALCULAR EL IGV (18%) DE UN PRECIO DE VENTA
float calcular_igv_producto(float precio) {
    float igv;

    igv = precio - calcular_valor_sin_igv(precio);

    return igv;
}

// PERMITE VERIFICAR QUE EL PRECIO SEA POSITIVO Y VALIDO
bool validar_precio_positivo(float precio) {
    if (precio <= 0) {
        cout << "ERROR, INGRESE UN PRECIO MAYOR A CERO" << endl;
        return false;
    }

    return true;
}

// PERMITE VALIDAR QUE EL CODIGO DE BARRAS TENGA 8 DIGITOS NUMERICOS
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
bool validar_descripcion_producto(string descripcion) {
    if (descripcion.length() == 0) {
        cout << "ERROR, LA DESCRIPCION NO PUEDE ESTAR VACIA" << endl;
        return false;
    }

    return true;
}

// PERMITE VERIFICAR SI EL CODIGO YA EXISTE EN EL CATALOGO
bool existe_producto_codigo(const vector<producto> &catalogo, string codigo) {
    int total = catalogo.size();

    for (int i = 0; i < total; i++) {
        if (catalogo[i].codigo_de_barras == codigo) {
            return true;
        }
    }

    return false;
}

// PERMITE BUSCAR EL INDICE DE UN PRODUCTO POR CODIGO DE BARRAS
int buscar_indice_producto(const vector<producto> &catalogo, string codigo) {
    int total = catalogo.size();

    for (int i = 0; i < total; i++) {
        if (catalogo[i].codigo_de_barras == codigo) {
            return i;
        }
    }

    return -1;
}

// PERMITE ELEGIR LA CATEGORIA DEL PRODUCTO
string elegir_categoria_producto() {
    int opcion;

    cout << "CATEGORIA DEL PRODUCTO:" << endl;
    cout << "1. ABARROTES" << endl;
    cout << "2. BEBIDAS" << endl;
    cout << "3. LACTEOS" << endl;
    cout << "4. LIMPIEZA" << endl;
    cout << "SELECCIONE LA CATEGORIA: ";
    opcion = leer_numero_catalogo();

    while (opcion < 1 || opcion > 4) {
        cout << "ERROR, SELECCIONE 1, 2, 3 o 4: ";
        opcion = leer_numero_catalogo();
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
string elegir_unidad_medida() {
    int opcion;

    cout << "UNIDAD DE MEDIDA:" << endl;
    cout << "1. UNIDAD (und)" << endl;
    cout << "2. KILOGRAMO (kg)" << endl;
    cout << "3. LITRO (lt)" << endl;
    cout << "SELECCIONE LA UNIDAD: ";
    opcion = leer_numero_catalogo();

    while (opcion < 1 || opcion > 3) {
        cout << "ERROR, SELECCIONE 1, 2 o 3: ";
        opcion = leer_numero_catalogo();
    }

    if (opcion == 1) {
        return "und";
    } else if (opcion == 2) {
        return "kg";
    }

    return "lt";
}

// PERMITE ELEGIR EL CAMPO A MODIFICAR DE UN PRODUCTO
int elegir_campo_edicion() {
    int opcion;

    cout << "CAMPO A EDITAR:" << endl;
    cout << "1. PRECIO DE VENTA" << endl;
    cout << "2. CATEGORIA" << endl;
    cout << "3. UNIDAD DE MEDIDA" << endl;
    cout << "4. DESCRIPCION" << endl;
    cout << "SELECCIONE EL CAMPO: ";
    opcion = leer_numero_catalogo();

    while (opcion < 1 || opcion > 4) {
        cout << "ERROR, SELECCIONE 1, 2, 3 o 4: ";
        opcion = leer_numero_catalogo();
    }

    return opcion;
}

// PERMITE REGISTRAR LOS DATOS DE UN NUEVO PRODUCTO
void registrar_datos_producto(producto &p) {
    cout << "--- DATOS DEL PRODUCTO ---" << endl;
    cout << "CODIGO DE BARRAS (8 DIGITOS): ";
    cin >> p.codigo_de_barras;

    while (validar_codigo_barras(p.codigo_de_barras) == false) {
        cout << "ERROR, EL CODIGO DE BARRAS DEBE TENER 8 DIGITOS NUMERICOS: ";
        cin >> p.codigo_de_barras;
    }

    p.categoria = elegir_categoria_producto();

    cin.ignore(1000, '\n');
    cout << "DESCRIPCION DEL PRODUCTO: ";
    getline(cin, p.descripcion);

    while (validar_descripcion_producto(p.descripcion) == false) {
        cout << "INGRESE DESCRIPCION DEL PRODUCTO: ";
        getline(cin, p.descripcion);
    }

    p.unidad_medida = elegir_unidad_medida();

    cout << "PRECIO DE VENTA (S/.): ";
    p.precio_venta = leer_decimal_catalogo();

    while (validar_precio_positivo(p.precio_venta) == false) {
        cout << "INGRESE PRECIO DE VENTA (S/.): ";
        p.precio_venta = leer_decimal_catalogo();
    }
}

// PERMITE MOSTRAR LA FICHA DE UN PRODUCTO
void mostrar_producto(const producto &p) {
    cout << "       FICHA DE CATALOGO - PRODUCTO     " << endl;
    cout << "Codigo de Barras : " << p.codigo_de_barras << endl;
    cout << "Categoria        : " << p.categoria << endl;
    cout << "Descripcion      : " << p.descripcion << endl;
    cout << "Unidad de Medida : " << p.unidad_medida << endl;
    cout << "Precio de Venta  : S/. " << fixed << setprecision(2) << p.precio_venta << endl;
    cout << "Valor sin IGV    : S/. " << fixed << setprecision(2) << calcular_valor_sin_igv(p.precio_venta) << endl;
    cout << "IGV (18%)        : S/. " << fixed << setprecision(2) << calcular_igv_producto(p.precio_venta) << endl;
    cout << "----------------------------------------" << endl;
}

// PERMITE REALIZAR EL REGISTRO DE UN PRODUCTO EN EL CATALOGO
bool ejecutar_registro_producto(vector<producto> &catalogo) {
    producto p;
    registrar_datos_producto(p);

    if (existe_producto_codigo(catalogo, p.codigo_de_barras) == true) {
        cout << "ERROR, YA EXISTE UN PRODUCTO CON ESE CODIGO DE BARRAS" << endl;
        return false;
    }

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI REGISTRAR PRODUCTO O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_catalogo(caracter);

    if (respuesta == false) {
        cout << "REGISTRO CANCELADO." << endl;
        return false;
    }

    catalogo.push_back(p);
    cout << "PRODUCTO REGISTRADO CORRECTAMENTE EN EL CATALOGO" << endl;
    return true;
}

// PERMITE EDITAR UN PRODUCTO EXISTENTE DEL CATALOGO
bool ejecutar_edicion_producto(vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "ERROR, EL CATALOGO ESTA VACIO" << endl;
        return false;
    }

    string codigo;
    cout << "INGRESE CODIGO DE BARRAS DEL PRODUCTO A EDITAR: ";
    cin >> codigo;

    int indice = buscar_indice_producto(catalogo, codigo);

    if (indice == -1) {
        cout << "ERROR, PRODUCTO NO ENCONTRADO EN EL CATALOGO" << endl;
        return false;
    }

    mostrar_producto(catalogo[indice]);

    int campo = elegir_campo_edicion();

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI MODIFICAR PRODUCTO O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_catalogo(caracter);

    if (respuesta == false) {
        cout << "EDICION CANCELADA." << endl;
        return false;
    }

    if (campo == 1) {
        float nuevo_precio;
        cout << "NUEVO PRECIO DE VENTA (S/.): ";
        nuevo_precio = leer_decimal_catalogo();

        while (validar_precio_positivo(nuevo_precio) == false) {
            cout << "NUEVO PRECIO DE VENTA (S/.): ";
            nuevo_precio = leer_decimal_catalogo();
        }

        catalogo[indice].precio_venta = nuevo_precio;
        cout << "PRECIO ACTUALIZADO CORRECTAMENTE" << endl;
    } else if (campo == 2) {
        catalogo[indice].categoria = elegir_categoria_producto();
        cout << "CATEGORIA ACTUALIZADA CORRECTAMENTE" << endl;
    } else if (campo == 3) {
        catalogo[indice].unidad_medida = elegir_unidad_medida();
        cout << "UNIDAD DE MEDIDA ACTUALIZADA CORRECTAMENTE" << endl;
    } else {
        string nueva_desc;
        cin.ignore(1000, '\n');
        cout << "NUEVA DESCRIPCION: ";
        getline(cin, nueva_desc);

        while (validar_descripcion_producto(nueva_desc) == false) {
            cout << "NUEVA DESCRIPCION: ";
            getline(cin, nueva_desc);
        }

        catalogo[indice].descripcion = nueva_desc;
        cout << "DESCRIPCION ACTUALIZADA CORRECTAMENTE" << endl;
    }

    return true;
}

// PERMITE ELIMINAR UN PRODUCTO DEL CATALOGO
bool ejecutar_eliminacion_producto(vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "ERROR, EL CATALOGO ESTA VACIO" << endl;
        return false;
    }

    string codigo;
    cout << "INGRESE CODIGO DE BARRAS DEL PRODUCTO A ELIMINAR: ";
    cin >> codigo;

    int indice = buscar_indice_producto(catalogo, codigo);

    if (indice == -1) {
        cout << "ERROR, PRODUCTO NO ENCONTRADO EN EL CATALOGO" << endl;
        return false;
    }

    mostrar_producto(catalogo[indice]);

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI ELIMINAR PRODUCTO O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_catalogo(caracter);

    if (respuesta == false) {
        cout << "ELIMINACION CANCELADA." << endl;
        return false;
    }

    catalogo.erase(catalogo.begin() + indice);
    cout << "PRODUCTO ELIMINADO CORRECTAMENTE DEL CATALOGO" << endl;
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

    int indice = buscar_indice_producto(catalogo, codigo_buscado);

    if (indice != -1) {
        cout << "\n[ENCONTRADO] ¡Producto localizado en el sistema!" << endl;
        mostrar_producto(catalogo[indice]);
    } else {
        cout << "\n[ERROR] El codigo de barras ingresado no se encuentra registrado." << endl;
    }
}

// PERMITE FILTRAR PRODUCTOS POR CATEGORIA
void filtrar_catalogo_categoria(const vector<producto> &catalogo) {
    if (catalogo.empty()) {
        cout << "\n[AVISO] El catalogo esta vacio." << endl;
        return;
    }

    string categoria = elegir_categoria_producto();
    int total = catalogo.size();
    int encontrados = 0;

    cout << "\n--- PRODUCTOS EN CATEGORIA: " << categoria << " ---" << endl;
    for (int i = 0; i < total; i++) {
        if (catalogo[i].categoria == categoria) {
            encontrados++;
            cout << encontrados << ". " << catalogo[i].codigo_de_barras
                 << " - " << catalogo[i].descripcion
                 << " (" << catalogo[i].unidad_medida << ")"
                 << " - S/. " << fixed << setprecision(2) << catalogo[i].precio_venta << endl;
        }
    }

    if (encontrados == 0) {
        cout << "[AVISO] No hay productos en esa categoria." << endl;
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

    float resultado;
    resultado = ((static_cast<float>(contador)) / total) * 100;

    return resultado;
}

// FUNICION PRINCIPAL DE OPERACION DE CATALOGO
bool estado_operacion_catalogo(vector<producto> &catalogo, int tipo_operacion) {
    switch (tipo_operacion) {
        case 1: {
            bool registro;
            registro = ejecutar_registro_producto(catalogo);
            return registro;
        }
        case 2: {
            bool edicion;
            edicion = ejecutar_edicion_producto(catalogo);
            return edicion;
        }
        case 3: {
            bool eliminacion;
            eliminacion = ejecutar_eliminacion_producto(catalogo);
            return eliminacion;
        }
        default: {
            cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
            return false;
        }
    }
}

// LLAMADA DIRECTA DESDE MAIN PARA REGISTRAR UN PRODUCTO
void registrar_producto(vector<producto> &catalogo) {
    estado_operacion_catalogo(catalogo, 1);
}

#endif
