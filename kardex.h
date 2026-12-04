#ifndef KARDEX_H
#define KARDEX_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>

using namespace std;

struct transaccionKardex {
    string fecha_hora;
    string codigo_producto;
    string tipo_movimiento;
    int cantidad;
    int stock_resultante;
    float costo_unitario;
};

// PERMITE QUE SOLO PUEDA LEER NUMEROS ENTEROS, MAS NO CARACTERES
int leer_numero_kardex() {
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

// PERMITE CONFIRMAR ANTES DE REALIZAR ACCIONES EN EL KARDEX
bool pedir_confirmacion_kardex(char respuesta) {
    if (respuesta == 'S' || respuesta == 's') {
        return true;
    }

    return false;
}

// PERMITE VALIDAR QUE EL STOCK MINIMO SEA VALIDO
bool validar_stock_minimo(int stock_minimo) {
    if (stock_minimo < 0) {
        cout << "ERROR, EL STOCK MINIMO NO PUEDE SER NEGATIVO" << endl;
        return false;
    }

    return true;
}

// PERMITE VALIDAR QUE EL STOCK OBJETIVO SEA MAYOR A CERO
bool validar_stock_objetivo(int stock_objetivo) {
    if (stock_objetivo <= 0) {
        cout << "ERROR, EL STOCK OBJETIVO DEBE SER MAYOR A CERO" << endl;
        return false;
    }

    return true;
}

// PERMITE VALIDAR QUE UN CODIGO DE BUSQUEDA NO ESTE VACIO
bool validar_codigo_kardex(string codigo) {
    if (codigo.length() == 0) {
        cout << "ERROR, EL CODIGO DE PRODUCTO NO PUEDE ESTAR VACIO" << endl;
        return false;
    }

    return true;
}

// PERMITE OBTENER LA FECHA Y HORA ACTUAL DEL SISTEMA
string obtener_fecha_hora_kardex() {
    time_t tiempo_actual = time(0);
    tm *estructura_fecha = localtime(&tiempo_actual);

    if (estructura_fecha == 0) {
        return "2026-12-03 20:00";
    }

    int anio = estructura_fecha->tm_year + 1900;
    int mes = estructura_fecha->tm_mon + 1;
    int dia = estructura_fecha->tm_mday;
    int hora = estructura_fecha->tm_hour;
    int minuto = estructura_fecha->tm_min;

    string texto_anio = to_string(anio);
    string texto_mes = (mes < 10) ? ("0" + to_string(mes)) : to_string(mes);
    string texto_dia = (dia < 10) ? ("0" + to_string(dia)) : to_string(dia);
    string texto_hora = (hora < 10) ? ("0" + to_string(hora)) : to_string(hora);
    string texto_minuto = (minuto < 10) ? ("0" + to_string(minuto)) : to_string(minuto);

    return texto_anio + "-" + texto_mes + "-" + texto_dia + " " + texto_hora + ":" + texto_minuto;
}

// PERMITE CALCULAR EL MONTO TOTAL EN SOLES DE UNA OPERACION
float calcular_subtotal_kardex(int cantidad, float costo_unitario) {
    float subtotal;

    subtotal = cantidad * costo_unitario;

    return subtotal;
}

// PERMITE CALCULAR CUANTAS UNIDADES FALTAN PARA ALCANZAR UN STOCK OBJETIVO
int calcular_unidades_faltantes(int stock_actual, int stock_objetivo) {
    int faltante;

    if (stock_actual >= stock_objetivo) {
        return 0;
    }

    faltante = stock_objetivo - stock_actual;

    return faltante;
}

// PERMITE CALCULAR EL PORCENTAJE DE MOVIMIENTOS DE UN TIPO ESPECIFICO
float porcentaje_movimiento_kardex(int cantidad_tipo, int total_movimientos) {
    if (total_movimientos <= 0) {
        return 0.0;
    }

    float resultado_porcentaje;

    resultado_porcentaje = ((static_cast<float>(cantidad_tipo)) / total_movimientos) * 100;

    return resultado_porcentaje;
}

// PERMITE ELEGIR EL TIPO DE MOVIMIENTO PARA CONSULTAS EN KARDEX
string pedir_tipo_movimiento_kardex() {
    int opcion;

    cout << "TIPO DE MOVIMIENTO A CONSULTAR:" << endl;
    cout << "1. INGRESO" << endl;
    cout << "2. RETIRO" << endl;
    cout << "3. MERMA" << endl;
    cout << "4. DEVOLUCION" << endl;
    cout << "SELECCIONE EL TIPO: ";
    opcion = leer_numero_kardex();

    while (opcion < 1 || opcion > 4) {
        cout << "ERROR, SELECCIONE 1, 2, 3 o 4: ";
        opcion = leer_numero_kardex();
    }

    if (opcion == 1) {
        return "INGRESO";
    } else if (opcion == 2) {
        return "RETIRO";
    } else if (opcion == 3) {
        return "MERMA";
    }

    return "DEVOLUCION";
}

// PERMITE ELEGIR EL TIPO DE REPORTE DE AUDITORIA
int pedir_tipo_reporte_kardex() {
    int opcion;

    cout << "SELECCIONE EL TIPO DE REPORTE:" << endl;
    cout << "1. RESUMEN GENERAL POR TIPO" << endl;
    cout << "2. BALANCE DE UNIDADES MOVIDAS" << endl;
    cout << "3. PRIMER Y ULTIMO MOVIMIENTO" << endl;
    cout << "SELECCIONE LA OPCION: ";
    opcion = leer_numero_kardex();

    while (opcion < 1 || opcion > 3) {
        cout << "ERROR, SELECCIONE 1, 2 o 3: ";
        opcion = leer_numero_kardex();
    }

    return opcion;
}

// PERMITE REGISTRAR UNA TRANSACCION EN EL HISTORIAL DE KARDEX
void registrar_kardex(vector<transaccionKardex> &kardex, string codigo_prod, string tipo, int cantidad, int stock_actual, float costo) {
    transaccionKardex t;
    t.fecha_hora = obtener_fecha_hora_kardex();
    t.codigo_producto = codigo_prod;
    t.tipo_movimiento = tipo;
    t.cantidad = cantidad;
    t.stock_resultante = stock_actual;
    t.costo_unitario = costo;
    kardex.push_back(t);
}

// PERMITE MOSTRAR UNA TRANSACCION INDIVIDUAL DEL KARDEX
void mostrar_transaccion_kardex(const transaccionKardex &t, int numero_operacion) {
    float subtotal = calcular_subtotal_kardex(t.cantidad, t.costo_unitario);

    cout << "Operacion #" << numero_operacion << endl;
    cout << " - Fecha/Hora   : " << t.fecha_hora << endl;
    cout << " - Cod. Prod.   : " << t.codigo_producto << endl;
    cout << " - Movimiento   : " << t.tipo_movimiento << endl;
    cout << " - Cantidad     : " << t.cantidad << endl;
    cout << " - Stock Final  : " << t.stock_resultante << endl;
    cout << " - Costo U.     : S/. " << fixed << setprecision(2) << t.costo_unitario << endl;
    cout << " - Subtotal     : S/. " << fixed << setprecision(2) << subtotal << endl;
}

// PERMITE MOSTRAR TODO EL HISTORIAL DE KARDEX EN SOLES
void mostrar_kardex(const vector<transaccionKardex> &kardex) {
    cout << "      HISTORIAL DE KARDEX (AUDITORIA)   " << endl;

    if (kardex.empty()) {
        cout << "[AVISO] No hay movimientos registrados." << endl;
        return;
    }

    int total = kardex.size();
    float monto_general = 0;

    for (int i = 0; i < total; i++) {
        mostrar_transaccion_kardex(kardex[i], i + 1);
        monto_general = monto_general + calcular_subtotal_kardex(kardex[i].cantidad, kardex[i].costo_unitario);
    }

    cout << "TOTAL EN SOLES REGISTRADO : S/. " << fixed << setprecision(2) << monto_general << endl;
}

// PERMITE VERIFICAR ALERTAS DE STOCK MINIMO Y REABASTECIMIENTO
void verificar_alerta_stock(int stock_actual, int stock_minimo) {
    cout << "       MONITOREO Y ALERTAS DE STOCK     " << endl;
    cout << "Stock Actual : " << stock_actual << endl;
    cout << "Stock Minimo : " << stock_minimo << endl;

    if (stock_actual <= 0) {
        cout << "[ALERTA CRITICA] ¡Stock agotado en el almacen!" << endl;
        cout << "-> Accion: Compra inmediata obligatoria." << endl;
    } else if (stock_actual <= stock_minimo) {
        int sugerido = calcular_unidades_faltantes(stock_actual, stock_minimo + 15);
        cout << "[ALERTA CRITICA] ¡Stock por debajo del minimo!" << endl;
        cout << "-> Accion: Reabastecimiento urgente requerido." << endl;
        cout << "-> Reposicion sugerida: " << sugerido << " unidades." << endl;
    } else if (stock_actual <= stock_minimo + 5) {
        cout << "[AVISO] Stock cercano al limite minimo." << endl;
        cout << "-> Accion: Revisar proximo pedido al proveedor." << endl;
    } else {
        cout << "[ESTADO OPTIMO] Inventario en rango adecuado." << endl;
    }
}

// PERMITE CONSULTAR REPOSICION NECESARIA SEGUN UN STOCK OBJETIVO
void consultar_reposicion_objetivo(int stock_actual) {
    int stock_objetivo;

    cout << "INGRESE EL STOCK OBJETIVO DESEADO: ";
    stock_objetivo = leer_numero_kardex();

    while (validar_stock_objetivo(stock_objetivo) == false) {
        cout << "INGRESE EL STOCK OBJETIVO DESEADO: ";
        stock_objetivo = leer_numero_kardex();
    }

    int faltante = calcular_unidades_faltantes(stock_actual, stock_objetivo);

    cout << "Stock Actual      : " << stock_actual << endl;
    cout << "Stock Objetivo    : " << stock_objetivo << endl;
    cout << "Unidades a reponer: " << faltante << endl;
}

// PERMITE BUSCAR REGISTROS DEL KARDEX POR CODIGO DE PRODUCTO
void buscar_kardex_por_producto(const vector<transaccionKardex> &kardex, const string &codigo_buscado) {
    cout << "\n--- FILTRO KARDEX PARA: " << codigo_buscado << " ---" << endl;

    if (kardex.empty()) {
        cout << "[AVISO] Sin registros para el codigo." << endl;
        return;
    }

    int total = kardex.size();
    bool encontrado = false;
    int contador = 0;
    float total_codigo = 0;

    for (int i = 0; i < total; i++) {
        if (kardex[i].codigo_producto == codigo_buscado) {
            float subtotal = calcular_subtotal_kardex(kardex[i].cantidad, kardex[i].costo_unitario);
            contador++;
            total_codigo = total_codigo + subtotal;

            cout << "Fecha: " << kardex[i].fecha_hora
                 << " | Tipo: " << kardex[i].tipo_movimiento
                 << " | Cant: " << kardex[i].cantidad
                 << " | Stock Fin: " << kardex[i].stock_resultante
                 << " | Costo: S/. " << fixed << setprecision(2) << kardex[i].costo_unitario
                 << " | Total: S/. " << fixed << setprecision(2) << subtotal << endl;
            encontrado = true;
        }
    }

    if (encontrado == false) {
        cout << "[AVISO] Sin registros para el codigo." << endl;
    } else {
        cout << "Registros encontrados: " << contador
             << " | Monto total: S/. " << fixed << setprecision(2) << total_codigo << endl;
    }
}

// PERMITE BUSCAR MOVIMIENTOS POR CODIGO PIDIENDO EL DATO DE FORMA SEGURA
void buscar_kardex_codigo_seguro(const vector<transaccionKardex> &kardex) {
    string codigo;

    cout << "INGRESE CODIGO DE PRODUCTO: ";
    cin >> codigo;

    while (validar_codigo_kardex(codigo) == false) {
        cout << "INGRESE CODIGO DE PRODUCTO: ";
        cin >> codigo;
    }

    buscar_kardex_por_producto(kardex, codigo);
}

// PERMITE FILTRAR TRANSACCIONES DEL KARDEX POR TIPO DE MOVIMIENTO
void filtrar_kardex_por_tipo(const vector<transaccionKardex> &kardex) {
    if (kardex.empty()) {
        cout << "\n[AVISO] No hay movimientos registrados para filtrar." << endl;
        return;
    }

    string tipo_buscado = pedir_tipo_movimiento_kardex();
    int total = kardex.size();
    int encontrados = 0;
    int unidades_totales = 0;
    float monto_total = 0;

    cout << "\n--- FILTRO KARDEX POR TIPO: " << tipo_buscado << " ---" << endl;

    for (int i = 0; i < total; i++) {
        if (kardex[i].tipo_movimiento == tipo_buscado) {
            float subtotal = calcular_subtotal_kardex(kardex[i].cantidad, kardex[i].costo_unitario);
            encontrados++;
            unidades_totales = unidades_totales + kardex[i].cantidad;
            monto_total = monto_total + subtotal;

            cout << encontrados << ". Fecha: " << kardex[i].fecha_hora
                 << " | Cod: " << kardex[i].codigo_producto
                 << " | Cant: " << kardex[i].cantidad
                 << " | Stock Fin: " << kardex[i].stock_resultante
                 << " | Monto: S/. " << fixed << setprecision(2) << subtotal << endl;
        }
    }

    if (encontrados == 0) {
        cout << "[AVISO] No hay movimientos de tipo " << tipo_buscado << "." << endl;
    } else {
        cout << "Total operaciones : " << encontrados << endl;
        cout << "Unidades movidas  : " << unidades_totales << endl;
        cout << "Monto acumulado   : S/. " << fixed << setprecision(2) << monto_total << endl;
    }
}

// PERMITE CONTAR EL TOTAL DE MOVIMIENTOS REGISTRADOS
int contar_total_movimientos(const vector<transaccionKardex> &kardex) {
    return static_cast<int>(kardex.size());
}

// PERMITE CONTAR MOVIMIENTOS DE UN TIPO ESPECIFICO
int contar_movimientos_por_tipo(const vector<transaccionKardex> &kardex, string tipo) {
    int total = kardex.size();
    int contador = 0;

    for (int i = 0; i < total; i++) {
        if (kardex[i].tipo_movimiento == tipo) {
            contador++;
        }
    }

    return contador;
}

// PERMITE SUMAR UNIDADES MOVIDAS DE UN TIPO ESPECIFICO
int sumar_unidades_por_tipo(const vector<transaccionKardex> &kardex, string tipo) {
    int total = kardex.size();
    int suma_unidades = 0;

    for (int i = 0; i < total; i++) {
        if (kardex[i].tipo_movimiento == tipo) {
            suma_unidades = suma_unidades + kardex[i].cantidad;
        }
    }

    return suma_unidades;
}

// PERMITE CALCULAR EL MONTO EN SOLES DE UN TIPO DE MOVIMIENTO
float calcular_monto_por_tipo(const vector<transaccionKardex> &kardex, string tipo) {
    int total = kardex.size();
    float suma = 0;

    for (int i = 0; i < total; i++) {
        if (kardex[i].tipo_movimiento == tipo) {
            suma = suma + calcular_subtotal_kardex(kardex[i].cantidad, kardex[i].costo_unitario);
        }
    }

    return suma;
}

// PERMITE MOSTRAR UN RESUMEN GENERAL DE AUDITORIA DEL KARDEX
void mostrar_resumen_kardex(const vector<transaccionKardex> &kardex) {
    int total_movs = contar_total_movimientos(kardex);

    cout << "\n--- RESUMEN DE AUDITORIA KARDEX ---" << endl;

    if (total_movs == 0) {
        cout << "[AVISO] No hay operaciones registradas." << endl;
        return;
    }

    int op_ingresos = contar_movimientos_por_tipo(kardex, "INGRESO");
    int op_retiros = contar_movimientos_por_tipo(kardex, "RETIRO");
    int op_mermas = contar_movimientos_por_tipo(kardex, "MERMA");
    int op_devoluciones = contar_movimientos_por_tipo(kardex, "DEVOLUCION");

    float soles_ingresos = calcular_monto_por_tipo(kardex, "INGRESO");
    float soles_retiros = calcular_monto_por_tipo(kardex, "RETIRO");
    float soles_mermas = calcular_monto_por_tipo(kardex, "MERMA");
    float soles_devoluciones = calcular_monto_por_tipo(kardex, "DEVOLUCION");

    float porc_ingresos = porcentaje_movimiento_kardex(op_ingresos, total_movs);
    float porc_retiros = porcentaje_movimiento_kardex(op_retiros, total_movs);
    float porc_mermas = porcentaje_movimiento_kardex(op_mermas, total_movs);
    float porc_devoluciones = porcentaje_movimiento_kardex(op_devoluciones, total_movs);

    cout << "Total operaciones : " << total_movs << endl;
    cout << "Ingresos         : " << op_ingresos << " op. (" << fixed << setprecision(1) << porc_ingresos << "%) | S/. " << fixed << setprecision(2) << soles_ingresos << endl;
    cout << "Retiros          : " << op_retiros << " op. (" << fixed << setprecision(1) << porc_retiros << "%) | S/. " << fixed << setprecision(2) << soles_retiros << endl;
    cout << "Mermas           : " << op_mermas << " op. (" << fixed << setprecision(1) << porc_mermas << "%) | S/. " << fixed << setprecision(2) << soles_mermas << endl;
    cout << "Devoluciones     : " << op_devoluciones << " op. (" << fixed << setprecision(1) << porc_devoluciones << "%) | S/. " << fixed << setprecision(2) << soles_devoluciones << endl;
}

// PERMITE MOSTRAR EL BALANCE DE UNIDADES INGRESADAS Y SALIDAS
void mostrar_balance_unidades_kardex(const vector<transaccionKardex> &kardex) {
    cout << "\n--- BALANCE DE UNIDADES KARDEX ---" << endl;

    if (kardex.empty()) {
        cout << "[AVISO] No hay movimientos registrados." << endl;
        return;
    }

    int und_ingresos = sumar_unidades_por_tipo(kardex, "INGRESO");
    int und_devoluciones = sumar_unidades_por_tipo(kardex, "DEVOLUCION");
    int und_retiros = sumar_unidades_por_tipo(kardex, "RETIRO");
    int und_mermas = sumar_unidades_por_tipo(kardex, "MERMA");

    int total_entradas = und_ingresos + und_devoluciones;
    int total_salidas = und_retiros + und_mermas;
    int diferencia_neta = total_entradas - total_salidas;

    cout << "Unidades por ingresos     : " << und_ingresos << endl;
    cout << "Unidades por devoluciones : " << und_devoluciones << endl;
    cout << "Total entradas registradas  : " << total_entradas << endl;
    cout << "Unidades por retiros       : " << und_retiros << endl;
    cout << "Unidades por mermas         : " << und_mermas << endl;
    cout << "Total salidas registradas   : " << total_salidas << endl;
    cout << "Diferencia neta (E - S)   : " << diferencia_neta << endl;
}

// PERMITE MOSTRAR EL PRIMER Y ULTIMO MOVIMIENTO DEL KARDEX
void mostrar_extremos_kardex(const vector<transaccionKardex> &kardex) {
    cout << "\n--- PRIMER Y ULTIMO MOVIMIENTO ---" << endl;

    if (kardex.empty()) {
        cout << "[AVISO] No hay movimientos registrados." << endl;
        return;
    }

    int total = kardex.size();

    cout << "PRIMER MOVIMIENTO:" << endl;
    mostrar_transaccion_kardex(kardex[0], 1);

    cout << "ULTIMO MOVIMIENTO:" << endl;
    mostrar_transaccion_kardex(kardex[total - 1], total);
}

// PERMITE EJECUTAR EL REPORTE SELECCIONADO DE AUDITORIA
bool ejecutar_reporte_kardex(const vector<transaccionKardex> &kardex) {
    int opcion = pedir_tipo_reporte_kardex();

    switch (opcion) {
        case 1: {
            mostrar_resumen_kardex(kardex);
            return true;
        }
        case 2: {
            mostrar_balance_unidades_kardex(kardex);
            return true;
        }
        case 3: {
            mostrar_extremos_kardex(kardex);
            return true;
        }
        default: {
            cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
            return false;
        }
    }
}

// PERMITE EJECUTAR LA LIMPIEZA DEL HISTORIAL CON CONFIRMACION
bool ejecutar_limpieza_kardex(vector<transaccionKardex> &kardex) {
    if (kardex.empty()) {
        cout << "[AVISO] El historial de kardex ya esta vacio." << endl;
        return false;
    }

    bool respuesta;
    char caracter;

    cout << "CONFIRMAR SI LIMPIAR EL HISTORIAL DE KARDEX O NO (S/N): ";
    cin >> caracter;

    respuesta = pedir_confirmacion_kardex(caracter);

    if (respuesta == false) {
        cout << "OPERACION DE LIMPIEZA CANCELADA." << endl;
        return false;
    }

    kardex.clear();
    cout << "[SISTEMA] Historial de kardex reiniciado con exito." << endl;
    return true;
}

// PERMITE LIMPIAR EL HISTORIAL DE KARDEX
void limpiar_historial_kardex(vector<transaccionKardex> &kardex) {
    ejecutar_limpieza_kardex(kardex);
}

// PERMITE VALIDAR SI EXISTEN REGISTROS PARA AUDITORIA
bool validar_estado_auditoria(const vector<transaccionKardex> &kardex) {
    if (kardex.size() > 0) {
        return true;
    }

    return false;
}

// LA PRINCIPAL DE ESTE MODULO
bool estado_operacion_kardex(const vector<transaccionKardex> &kardex, int tipo_consulta, int stock_actual, int stock_minimo) {
    switch (tipo_consulta) {
        case 1: {
            verificar_alerta_stock(stock_actual, stock_minimo);
            return true;
        }
        case 2: {
            mostrar_kardex(kardex);
            return true;
        }
        case 3: {
            buscar_kardex_codigo_seguro(kardex);
            return true;
        }
        case 4: {
            filtrar_kardex_por_tipo(kardex);
            return true;
        }
        case 5: {
            bool reporte = ejecutar_reporte_kardex(kardex);
            return reporte;
        }
        default: {
            cout << "SELECCIONE LOS NUMEROS MOSTRADOS POR FAVOR" << endl;
            return false;
        }
    }
}

#endif
