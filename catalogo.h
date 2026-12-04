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

// PERMITE LEER SOLO NUMEROS ENTEROS SIN QUE FALLE EL PROGRAMA
int leer_entero_catalogo() {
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

// PERMITE LEER PRECIOS DECIMALES DE FORMA SEGURA
float leer_decimal_catalogo() {
    float numero;
    cin >> numero;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "ERROR, INGRESE UN PRECIO NUMERICO VALIDO: ";
        cin >> numero;
    }

    return numero;
}

// PERMITE CONFIRMAR UNA ACCION CON S O N
bool confirmar_accion_catalogo(char respuesta) {
    if (respuesta == 'S' || respuesta == 's') {
        return true;
    }
    return false;
}

// PERMITE VALIDAR QUE EL PRECIO DE VENTA SEA MAYOR A CERO
bool validar_precio(float precio) {
    if (precio <= 0) {
        cout << "ERROR, EL PRECIO DE VENTA DEBE SER MAYOR A CERO" << endl;
        return false;
    }
    if (precio > 10000) {
        cout << "ERROR, EL PRECIO EXCEDE EL LIMITE PERMITIDO EN BODEGA" << endl;
        return false;
    }
    return true;
}

// PERMITE VALIDAR QUE EL CODIGO DE BARRAS TENGA SOLO DIGITOS Y LONGITUD ADECUADA
bool validar_codigo_barras(string codigo) {
    int longitud = codigo.length();

    if (longitud < 4 || longitud > 13) {
        cout << "ERROR, EL CODIGO DE BARRAS DEBE TENER ENTRE 4 Y 13 DIGITOS" << endl;
        return false;
    }

    for (int i = 0; i < longitud; i++) {
        if (codigo[i] < '0' || codigo[i] > '9') {
            cout << "ERROR, EL CODIGO DE BARRAS SOLO DEBE CONTENER NUMEROS" << endl;
            return false;
        }
    }

    return true;
}

// PERMITE VERIFICAR SI UN CODIGO YA EXISTE EN EL CATALOGO
bool verificar_codigo_repetido(vector<producto> &catalogo, string codigo) {
    int total = catalogo.size();

    for (int i = 0; i < total; i++) {
        if (catalogo[i].codigo_de_barras == codigo) {
            return true;
        }
    }

    return false;
}

// PERMITE OBTENER LA POSICION DE UN PRODUCTO EN EL VECTOR
int buscar_indice_catalogo(const vector<producto> &catalogo, string codigo_buscado) {
    int total = catalogo.size();

    for (int i = 0; i < total; i++) {
        if (catalogo[i].codigo_de_barras == codigo_buscado) {
            return i;
        }
    }

    return -1;
}

// PERMITE ELEGIR UNA CATEGORIA DE LA BODEGA
string elegir_categoria_producto() {
    int opcion;

    cout << "SELECCIONE LA CATEGORIA:" << endl;
    cout << "1. Abarrotes" << endl;
    cout << "2. Bebidas" << endl;
    cout << "3. Lacteos" << endl;
    cout << "4. Limpieza" << endl;
    cout << "5. Golosinas" << endl;
    cout << "6. Otros" << endl;
    cout << "OPCION: ";
    opcion = leer_entero_catalogo();

    while (opcion < 1 || opcion > 6) {
        cout << "ERROR, SELECCIONE UNA OPCION DEL 1 AL 6: ";
        opcion = leer_entero_catalogo();
    }

    if (opcion == 1) {
        return "Abarrotes";
    } else if (opcion == 2) {
        return "Bebidas";
    } else if (opcion == 3) {
        return "Lacteos";
    } else if (opcion == 4) {
        return "Limpieza";
    } else if (opcion == 5) {
        return "Golosinas";
    }

    return "Otros";
}

// PERMITE ELEGIR LA UNIDAD DE MEDIDA DEL PRODUCTO
string elegir_unidad_producto() {
    int opcion;

    cout << "SELECCIONE LA UNIDAD DE MEDIDA:" << endl;
    cout << "1. Unidad (und)" << endl;
    cout << "2. Kilogramo (kg)" << endl;
    cout << "3. Litro (lt)" << endl;
    cout << "4. Paquete (paq)" << endl;
    cout << "OPCION: ";
    opcion = leer_entero_catalogo();

    while (opcion < 1 || opcion > 4) {
        cout << "ERROR, SELECCIONE UNA OPCION DEL 1 AL 4: ";
        opcion = leer_entero_catalogo();
    }

    if (opcion == 1) {
        return "und";
    } else if (opcion == 2) {
        return "kg";
    } else if (opcion == 3) {
        return "lt";
    }

    return "paq";
}

// PERMITE REGISTRAR UN NUEVO PRODUCTO EN EL CATALOGO
void registrar_producto(vector<producto> &catalogo) {
    producto p;
    bool codigo_ok = false;

    cout << "\n--- REGISTRO DE NUEVO PRODUCTO ---" << endl;

    while (codigo_ok == false) {
        cout << "INGRESE EL CODIGO DE BARRAS: ";
        cin >> p.codigo_de_barras;

        if (validar_codigo_barras(p.codigo_de_barras) == false) {
            codigo_ok = false;
        } else if (verificar_codigo_repetido(catalogo, p.codigo_de_barras) == true) {
            cout << "ERROR, ESE CODIGO DE BARRAS YA ESTA REGISTRADO" << endl;
            codigo_ok = false;
        } else {
            codigo_ok = true;
        }
    }

    p.categoria = elegir_categoria_producto();

    cin.ignore(1000, '\n');
    cout << "INGRESE DESCRIPCION DEL PRODUCTO: ";
    getline(cin, p.descripcion);

    while (p.descripcion.length() < 2) {
        cout << "ERROR, INGRESE UNA DESCRIPCION VALIDA: ";
        getline(cin, p.descripcion);
    }

    p.unidad_medida = elegir_unidad_producto();

    do {
        cout << "INGRESE PRECIO DE VENTA (S/.): ";
        p.precio_venta = leer_decimal_catalogo();
    } while (validar_precio(p.precio_venta) == false);

    char respuesta;
    cout << "CONFIRMAR REGISTRO DEL PRODUCTO (S/N): ";
    cin >> respuesta;

    if (confirmar_accion_catalogo(respuesta) == true) {
        catalogo.push_back(p);
        cout << "PRODUCTO REGISTRADO EXITOSAMENTE EN EL CATALOGO" << endl;
    } else {
        cout << "REGISTRO CANCELADO POR EL USUARIO" << endl;
    }
}

// PERMITE MOSTRAR LA FICHA DETALLADA DE UN PRODUCTO
void mostrar_producto(const producto &p) {
    float valor_sin_igv = p.precio_venta / 1.18;
    float igv = p.precio_venta - valor_sin_igv;

    cout << "----------------------------------------" << endl;
    cout << "FICHA DE CATALOGO - PRODUCTO" << endl;
    cout << "Codigo de Barras : " << p.codigo_de_barras << endl;
    cout << "Categoria        : " << p.categoria << endl;
    cout << "Descripcion      : " << p.descripcion << endl;
    cout << "Unidad de Medida : " << p.unidad_medida << endl;
    cout << "Precio de Venta  : S/. " << fixed << setprecision(2) << p.precio_venta << endl;
    cout << "Valor Base       : S/. " << fixed << setprecision(2) << valor_sin_igv << endl;
    cout << "IGV (18%)        : S/. " << fixed << setprecision(2) << igv << endl;
    cout << "----------------------------------------" << endl;
}

// PERMITE LISTAR TODOS LOS PRODUCTOS REGISTRADOS EN EL CATALOGO
void listar_catalogo(const vector<producto> &catalogo) {
    int total = catalogo.size();

    if (total == 0) {
        cout << "\nEL CATALOGO DE PRODUCTOS ESTA ACTUALMENTE VACIO" << endl;
        return;
    }

    cout << "\n--- LISTADO GENERAL DE CATALOGO ---" << endl;
    for (int i = 0; i < total; i++) {
        cout << "Producto #" << (i + 1) << endl;
        cout << " - Codigo      : " << catalogo[i].codigo_de_barras << endl;
        cout << " - Categoria   : " << catalogo[i].categoria << endl;
        cout << " - Descripcion : " << catalogo[i].descripcion << endl;
        cout << " - Unidad      : " << catalogo[i].unidad_medida << endl;
        cout << " - Precio      : S/. " << fixed << setprecision(2) << catalogo[i].precio_venta << endl;
    }
    cout << "TOTAL DE PRODUCTOS REGISTRADOS: " << total << endl;
}

// PERMITE BUSCAR UN PRODUCTO POR SU CODIGO DE BARRAS
void buscar_producto_por_codigo(const vector<producto> &catalogo) {
    int total = catalogo.size();

    if (total == 0) {
        cout << "\nNO HAY PRODUCTOS REGISTRADOS PARA BUSCAR" << endl;
        return;
    }

    string codigo_buscado;
    cout << "\nINGRESE EL CODIGO DE BARRAS A BUSCAR: ";
    cin >> codigo_buscado;

    int posicion = buscar_indice_catalogo(catalogo, codigo_buscado);

    if (posicion != -1) {
        cout << "\nPRODUCTO LOCALIZADO EN EL SISTEMA:" << endl;
        mostrar_producto(catalogo[posicion]);
    } else {
        cout << "\nERROR, EL CODIGO DE BARRAS NO SE ENCUENTRA REGISTRADO" << endl;
    }
}

// PERMITE MODIFICAR EL PRECIO O LA DESCRIPCION DE UN PRODUCTO
void editar_producto_catalogo(vector<producto> &catalogo) {
    int total = catalogo.size();

    if (total == 0) {
        cout << "\nNO HAY PRODUCTOS EN EL CATALOGO PARA EDITAR" << endl;
        return;
    }

    string codigo;
    cout << "\nINGRESE EL CODIGO DE BARRAS DEL PRODUCTO A MODIFICAR: ";
    cin >> codigo;

    int posicion = buscar_indice_catalogo(catalogo, codigo);

    if (posicion == -1) {
        cout << "ERROR, PRODUCTO NO ENCONTRADO" << endl;
        return;
    }


    mostrar_producto(catalogo[posicion]);


    int opcion;
    cout << "QUE DESEA MODIFICAR?" << endl;
    cout << "1. Precio de venta" << endl;
    cout << "2. Descripcion" << endl;
    cout << "3. Categoria" << endl;
    cout << "4. Cancelar" << endl;
    cout << "SELECCIONE: ";
    opcion = leer_entero_catalogo();


    if (opcion == 1) {
        float nuevo_precio;
        do {
            cout << "INGRESE EL NUEVO PRECIO DE VENTA (S/.): ";
            nuevo_precio = leer_decimal_catalogo();
        } while (validar_precio(nuevo_precio) == false);

        catalogo[posicion].precio_venta = nuevo_precio;
        cout << "PRECIO ACTUALIZADO CORRECTAMENTE" << endl;
    } else if (opcion == 2) {
        string nueva_descripcion;
        cin.ignore(1000, '\n');
        cout << "INGRESE LA NUEVA DESCRIPCION: ";
        getline(cin, nueva_descripcion);

        while (nueva_descripcion.length() < 2) {
            cout << "ERROR, INGRESE UNA DESCRIPCION VALIDA: ";
            getline(cin, nueva_descripcion);
        }

        catalogo[posicion].descripcion = nueva_descripcion;
        cout << "DESCRIPCION ACTUALIZADA CORRECTAMENTE" << endl;
    } else if (opcion == 3) {
        catalogo[posicion].categoria = elegir_categoria_producto();
        cout << "CATEGORIA ACTUALIZADA CORRECTAMENTE" << endl;
    } else {
        cout << "OPERACION CANCELADA" << endl;
    }
}


// PERMITE ELIMINAR UN PRODUCTO DEL CATALOGO
void eliminar_producto_catalogo(vector<producto> &catalogo) {
    int total = catalogo.size();

    if (total == 0) {
        cout << "\nEL CATALOGO ESTA VACIO" << endl;
        return;
    }


    string codigo;
    cout << "\nINGRESE EL CODIGO DE BARRAS DEL PRODUCTO A ELIMINAR: ";
    cin >> codigo;


    int posicion = buscar_indice_catalogo(catalogo, codigo);


    if (posicion == -1) {
        cout << "ERROR, NO SE ENCONTRO EL PRODUCTO" << endl;
        return;
    }


    mostrar_producto(catalogo[posicion]);


    char respuesta;
    cout << "ESTA SEGURO DE ELIMINAR ESTE PRODUCTO? (S/N): ";
    cin >> respuesta;


    if (confirmar_accion_catalogo(respuesta) == true) {
        catalogo.erase(catalogo.begin() + posicion);
        cout << "PRODUCTO ELIMINADO DEL CATALOGO CORRECTAMENTE" << endl;
    } else {
        cout << "ELIMINACION CANCELADA" << endl;
    }
}


// PERMITE FILTRAR PRODUCTOS POR SU CATEGORIA
void filtrar_por_categoria(const vector<producto> &catalogo) {
    int total = catalogo.size();


    if (total == 0) {
        cout << "\nEL CATALOGO ESTA VACIO" << endl;
        return;
    }


    string categoria_buscada = elegir_categoria_producto();
    int contador = 0;


    cout << "\n--- PRODUCTOS DE LA CATEGORIA: " << categoria_buscada << " ---" << endl;
    for (int i = 0; i < total; i++) {
        if (catalogo[i].categoria == categoria_buscada) {
            contador++;
            cout << contador << ". [" << catalogo[i].codigo_de_barras << "] "
                 << catalogo[i].descripcion << " - S/. "
                 << fixed << setprecision(2) << catalogo[i].precio_venta << endl;
        }
    }


    if (contador == 0) {
        cout << "NO HAY PRODUCTOS REGISTRADOS EN ESTA CATEGORIA" << endl;
    }
}


// PERMITE BUSCAR PRODUCTOS DENTRO DE UN RANGO DE PRECIOS
void filtrar_por_rango_precio(const vector<producto> &catalogo) {
    int total = catalogo.size();

    if (total == 0) {
        cout << "\nEL CATALOGO ESTA VACIO" << endl;
        return;
    }


    float precio_minimo, precio_maximo;
    cout << "\nINGRESE PRECIO MINIMO (S/.): ";
    precio_minimo = leer_decimal_catalogo();
    cout << "INGRESE PRECIO MAXIMO (S/.): ";
    precio_maximo = leer_decimal_catalogo();

    if (precio_minimo < 0 || precio_maximo < precio_minimo) {
        cout << "ERROR, EL RANGO DE PRECIOS NO ES VALIDO" << endl;
        return;
    }


    int contador = 0;
    cout << "\n--- PRODUCTOS ENTRE S/. " << fixed << setprecision(2)
         << precio_minimo << " Y S/. " << precio_maximo << " ---" << endl;

    for (int i = 0; i < total; i++) {
        if (catalogo[i].precio_venta >= precio_minimo && catalogo[i].precio_venta <= precio_maximo) {
            contador++;
            cout << contador << ". [" << catalogo[i].codigo_de_barras << "] "
                 << catalogo[i].descripcion << " - S/. "
                 << fixed << setprecision(2) << catalogo[i].precio_venta << endl;
        }
    }


    if (contador == 0) {
        cout << "NO SE ENCONTRARON PRODUCTOS EN ESE RANGO DE PRECIOS" << endl;
    }
}


// PERMITE MOSTRAR UN RESUMEN GENERAL DE PRECIOS DEL CATALOGO
void resumen_estadistico_catalogo(const vector<producto> &catalogo) {
    int total = catalogo.size();

    if (total == 0) {
        cout << "\nNO HAY PRODUCTOS PARA CALCULAR ESTADISTICAS" << endl;
        return;
    }


    float suma_precios = 0;
    float mayor_precio = catalogo[0].precio_venta;
    float menor_precio = catalogo[0].precio_venta;
    int pos_mayor = 0;
    int pos_menor = 0;

    for (int i = 0; i < total; i++) {
        suma_precios = suma_precios + catalogo[i].precio_venta;

        if (catalogo[i].precio_venta > mayor_precio) {
            mayor_precio = catalogo[i].precio_venta;
            pos_mayor = i;
        }

        if (catalogo[i].precio_venta < menor_precio) {
            menor_precio = catalogo[i].precio_venta;
            pos_menor = i;
        }
    }

    float promedio = suma_precios / total;



    cout << "\n--- RESUMEN DEL CATALOGO ---" << endl;
    cout << "Total de productos : " << total << endl;
    cout << "Precio promedio    : S/. " << fixed << setprecision(2) << promedio << endl;
    cout << "Producto mas caro  : " << catalogo[pos_mayor].descripcion
         << " (S/. " << mayor_precio << ")" << endl;
    cout << "Producto mas barato: " << catalogo[pos_menor].descripcion
         << " (S/. " << menor_precio << ")" << endl;
}


#endif
