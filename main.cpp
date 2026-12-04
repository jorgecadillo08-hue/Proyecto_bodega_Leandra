#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "catalogo.h"
#include "movimientos.h"
#include "kardex.h"

using namespace std;

// PERMITE CARGAR PRODUCTOS Y STOCKS INICIALES DE EJEMPLO
void cargar_datos_iniciales(vector<producto> &catalogo, vector<int> &stocks_actuales, vector<int> &stocks_maximos) {
    producto p1 = {"77501234", "Abarrotes", "Arroz Extra 1kg", "kg", 4.50f};
    producto p2 = {"77505678", "Bebidas", "Agua Mineral 600ml", "und", 2.00f};
    producto p3 = {"77509999", "Abarrotes", "Aceite Vegetal 1L", "lt", 8.50f};

    catalogo.push_back(p1);
    stocks_actuales.push_back(25);
    stocks_maximos.push_back(100);

    catalogo.push_back(p2);
    stocks_actuales.push_back(8);
    stocks_maximos.push_back(80);

    catalogo.push_back(p3);
    stocks_actuales.push_back(18);
    stocks_maximos.push_back(60);
}

// PERMITE SINCRONIZAR LOS VECTORES DE STOCK CUANDO SE AGREGA O ELIMINA UN PRODUCTO
void sincronizar_stocks_catalogo(const vector<producto> &catalogo, vector<int> &stocks_actuales, vector<int> &stocks_maximos, int stock_max_por_defecto) {
    while (stocks_actuales.size() < catalogo.size()) {
        stocks_actuales.push_back(0);
        stocks_maximos.push_back(stock_max_por_defecto);
    }

    while (stocks_actuales.size() > catalogo.size()) {
        stocks_actuales.pop_back();
        stocks_maximos.pop_back();
    }
}

// PERMITE MOSTRAR EL RESUMEN DE STOCK DE LOS PRODUCTOS DEL CATALOGO
void mostrar_resumen_stocks(const vector<producto> &catalogo, const vector<int> &stocks_actuales, const vector<int> &stocks_maximos) {
    if (catalogo.empty()) {
        cout << "\n[AVISO] El catalogo esta vacio." << endl;
        return;
    }

    int total = catalogo.size();
    cout << "\n--- STOCK POR PRODUCTO EN ALMACEN ---" << endl;
    for (int i = 0; i < total; i++) {
        cout << (i + 1) << ". [" << catalogo[i].codigo_de_barras << "] "
             << catalogo[i].descripcion
             << " | Stock: " << stocks_actuales[i] << "/" << stocks_maximos[i]
             << " (" << catalogo[i].unidad_medida << ")" << endl;
    }
}

// SUBMENU DEL MODULO 1: CATALOGO DE PRODUCTOS
void menu_catalogo(vector<producto> &catalogo, vector<int> &stocks_actuales, vector<int> &stocks_maximos, int stock_max_defecto) {
    int opcion = 0;

    do {
        cout << "\n--- MODULO 1: CATALOGO DE PRODUCTOS ---" << endl;
        cout << "1. Registrar producto" << endl;
        cout << "2. Modificar producto" << endl;
        cout << "3. Eliminar producto" << endl;
        cout << "4. Listar catalogo completo" << endl;
        cout << "5. Buscar producto por codigo de barras" << endl;
        cout << "6. Filtrar productos por categoria" << endl;
        cout << "7. Ver stock actual por producto" << endl;
        cout << "8. Volver al menu principal" << endl;
        cout << "SELECCIONE UNA OPCION: ";
        opcion = leer_numero();

        switch (opcion) {
            case 1: {
                estado_operacion_catalogo(catalogo, 1);
                sincronizar_stocks_catalogo(catalogo, stocks_actuales, stocks_maximos, stock_max_defecto);
                break;
            }
            case 2: {
                estado_operacion_catalogo(catalogo, 2);
                break;
            }
            case 3: {
                estado_operacion_catalogo(catalogo, 3);
                sincronizar_stocks_catalogo(catalogo, stocks_actuales, stocks_maximos, stock_max_defecto);
                break;
            }
            case 4: {
                listar_catalogo(catalogo);
                break;
            }
            case 5: {
                buscar_producto_por_codigo(catalogo);
                break;
            }
            case 6: {
                filtrar_por_categoria(catalogo);
                break;
            }
            case 7: {
                mostrar_resumen_stocks(catalogo, stocks_actuales, stocks_maximos);
                break;
            }
            case 8: {
                break;
            }
            default: {
                cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
                break;
            }
        }
    } while (opcion != 8);
}

// SUBMENU DEL MODULO 2: MOVIMIENTOS DE ALMACEN
void menu_movimientos(const vector<producto> &catalogo, vector<int> &stocks_actuales, vector<int> &stocks_maximos, vector<transaccionKardex> &kardex) {
    if (catalogo.empty()) {
        cout << "\n[AVISO] No hay productos en el catalogo. Registre uno primero." << endl;
        return;
    }

    string codigo;
    cout << "\nINGRESE CODIGO DE BARRAS DEL PRODUCTO: ";
    cin >> codigo;

    int idx = buscar_indice_por_codigo(catalogo, codigo);

    if (idx == -1) {
        cout << "ERROR, PRODUCTO NO ENCONTRADO EN EL CATALOGO" << endl;
        return;
    }

    cout << "\nPRODUCTO SELECCIONADO : " << catalogo[idx].descripcion << endl;
    cout << "CATEGORIA             : " << catalogo[idx].categoria << endl;
    cout << "PRECIO UNITARIO       : S/. " << fixed << setprecision(2) << catalogo[idx].precio_venta << endl;
    cout << "STOCK ACTUAL          : " << stocks_actuales[idx] << endl;
    cout << "STOCK MAXIMO ACTUAL   : " << stocks_maximos[idx] << endl;
    cout << "INGRESE STOCK MAXIMO PARA ESTA OPERACION: ";
    stocks_maximos[idx] = leer_numero();

    int tipo_movimiento;
    int cantidad;

    cout << "SELECCIONE EL TIPO DE MOVIMIENTO:" << endl;
    cout << "1. AGREGAR STOCK AL ALMACEN (INGRESO)" << endl;
    cout << "2. SALIDA DE STOCK DEL ALMACEN (RETIRO)" << endl;
    cout << "3. RETIRO DE STOCK POR MERMA" << endl;
    cout << "4. INGRESO DE STOCK POR DEVOLUCION" << endl;
    cout << "SELECCIONE SU TIPO DE MOVIMIENTO POR FAVOR: ";
    tipo_movimiento = leer_numero();

    cout << "CANTIDAD A INGRESAR O RETIRAR: ";
    cantidad = leer_numero();

    bool exito = estado_operacion(stocks_actuales[idx], stocks_maximos[idx], tipo_movimiento, cantidad);

    if (exito) {
        cout << "OPERACION EXITOSA" << endl;
        cout << "STOCK FINAL: " << stocks_actuales[idx] << endl;

        float ocupacion = porcentaje(stocks_actuales[idx], stocks_maximos[idx]);
        cout << "PORCENTAJE DE OCUPACION DEL STOCK MAXIMO: " << fixed << setprecision(2) << ocupacion << " %" << endl;

        float monto_total = cantidad * catalogo[idx].precio_venta;
        cout << "MONTO DE LA OPERACION: S/. " << fixed << setprecision(2) << monto_total << endl;

        string tipo_texto;
        if (tipo_movimiento == 1) {
            tipo_texto = "INGRESO";
        } else if (tipo_movimiento == 2) {
            tipo_texto = "RETIRO";
        } else if (tipo_movimiento == 3) {
            tipo_texto = "MERMA";
        } else {
            tipo_texto = "DEVOLUCION";
        }

        registrar_kardex(kardex, catalogo[idx].codigo_de_barras, tipo_texto, cantidad, stocks_actuales[idx], catalogo[idx].precio_venta);
    } else {
        cout << "OPERACION FALLIDA" << endl;
    }
}

// SUBMENU DEL MODULO 3: MONITOREO, ALERTAS Y KARDEX
void menu_kardex_auditoria(const vector<producto> &catalogo, const vector<int> &stocks_actuales, vector<transaccionKardex> &kardex, int stock_minimo) {
    int opcion = 0;

    do {
        cout << "\n--- MODULO 3: MONITOREO, ALERTAS Y KARDEX ---" << endl;
        cout << "1. Verificar alerta de stock de un producto" << endl;
        cout << "2. Mostrar historial completo de kardex" << endl;
        cout << "3. Buscar kardex por codigo de producto" << endl;
        cout << "4. Filtrar kardex por tipo de movimiento" << endl;
        cout << "5. Generar reporte de auditoria (resumen / balance / extremos)" << endl;
        cout << "6. Limpiar historial de kardex" << endl;
        cout << "7. Volver al menu principal" << endl;
        cout << "SELECCIONE UNA OPCION: ";
        opcion = leer_numero_kardex();

        switch (opcion) {
            case 1: {
                if (catalogo.empty()) {
                    cout << "[AVISO] El catalogo esta vacio." << endl;
                    break;
                }
                string cod;
                cout << "INGRESE CODIGO DEL PRODUCTO A EVALUAR: ";
                cin >> cod;
                int idx = buscar_indice_por_codigo(catalogo, cod);
                if (idx == -1) {
                    cout << "ERROR, PRODUCTO NO ENCONTRADO EN EL CATALOGO" << endl;
                } else {
                    cout << "Producto: " << catalogo[idx].descripcion << endl;
                    estado_operacion_kardex(kardex, 1, stocks_actuales[idx], stock_minimo);
                }
                break;
            }
            case 2: {
                estado_operacion_kardex(kardex, 2, 0, stock_minimo);
                break;
            }
            case 3: {
                estado_operacion_kardex(kardex, 3, 0, stock_minimo);
                break;
            }
            case 4: {
                estado_operacion_kardex(kardex, 4, 0, stock_minimo);
                break;
            }
            case 5: {
                estado_operacion_kardex(kardex, 5, 0, stock_minimo);
                break;
            }
            case 6: {
                limpiar_historial_kardex(kardex);
                break;
            }
            case 7: {
                break;
            }
            default: {
                cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
                break;
            }
        }
    } while (opcion != 7);
}

int main() {
    vector<producto> catalogo;
    vector<int> stocks_actuales;
    vector<int> stocks_maximos;
    vector<transaccionKardex> historial_kardex;

    int stock_max_defecto = 100;
    int stock_minimo = 10;

    cargar_datos_iniciales(catalogo, stocks_actuales, stocks_maximos);

    int opcion = 0;

    do {
        cout << "\n========================================" << endl;
        cout << "   SISTEMA DE GESTION DE BODEGA         " << endl;
        cout << "========================================" << endl;
        cout << "1. Modulo 1: Catalogo de Productos" << endl;
        cout << "2. Modulo 2: Movimientos de Almacen" << endl;
        cout << "3. Modulo 3: Monitoreo, Alertas y Kardex" << endl;
        cout << "4. Salir del sistema" << endl;
        cout << "SELECCIONE UNA OPCION: ";
        opcion = leer_numero();

        switch (opcion) {
            case 1: {
                menu_catalogo(catalogo, stocks_actuales, stocks_maximos, stock_max_defecto);
                break;
            }
            case 2: {
                menu_movimientos(catalogo, stocks_actuales, stocks_maximos, historial_kardex);
                break;
            }
            case 3: {
                menu_kardex_auditoria(catalogo, stocks_actuales, historial_kardex, stock_minimo);
                break;
            }
            case 4: {
                cout << "Saliendo del sistema. ¡Hasta luego!" << endl;
                break;
            }
            default: {
                cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
                break;
            }
        }
    } while (opcion != 4);

    return 0;
}
