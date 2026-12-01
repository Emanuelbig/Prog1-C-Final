// Archivo: tarea.c
// Programación I - UTN INSPT
// Tarea: sistema de stock en archivo binario (productos.dat)
//
// El programa está completo y compila. Completar ÚNICAMENTE el cuerpo de las
// 5 funciones marcadas con TODO:
//   modificarPrecio, reactivarProducto, exportarStockBajo,
//   buscarPorDescripcion y generarCodigoUnico
// No modificar el resto del archivo.
//
// Apellido y nombre: Emanuel Morano Solé
//

// es un archivo tipo header en el que guardo librerias y funciones prefabricadas para luego utilizarlas en el progrma.
#include "../tp final programacion 1/utiles.h"

// son constantes, no son variables, esto lo lee el prepocesador, y son datos que quedan fijados, para usar en el programa, no se pueden cambiar.
#define MAX_DESC 30
#define NO_ENCONTRADO -1
#define ERROR_ARCHIVO -1
#define NOMBRE_ARCHIVO "productos.dat"
#define NOMBRE_TEMP "productos.tmp"
#define NOMBRE_EXPORT "stock.txt"
#define STOCK_MINIMO 10 // por debajo de este valor el producto se exporta
#define STOCK_MAX 99999
#define COD_MIN 1
#define COD_MAX 9999
#define ANCHO_LINEA 60
#define ACTIVO 1
#define DADO_DE_BAJA 0

// esto es un enum con constantes que estan definidas por una y se va sumando un numero segun el orden, son para usar en el switch case que esta dentro del do while del main
enum
{
    OPCION_SALIR = 0,
    OPCION_ALTA,
    OPCION_LISTAR,
    OPCION_CONSULTAR,
    OPCION_POSICION,
    OPCION_STOCK,
    OPCION_BAJA,
    OPCION_COMPACTAR,
    OPCION_PRECIO,
    OPCION_REACTIVAR,
    OPCION_EXPORTAR,
    OPCION_BUSCAR_DESC,
    OPCION_ALTA_AUTO,
    OPCION_CONTAR,
    OPCION_VALOR_INVENTARIO,
    OPCION_MAS_CARO,
    OPCION_DESCRIPCION_NUEVA,
    OPCION_AUMENTAR_PRECIO,
    OPCION_EXPORTAR_RANGO,
    OPCION_ALTA_SEGURA,
    OPCION_BUSCAR_SIN_MAYUS,
    OPCION_ORDENAR,
    OPCION_CONTAR_BAJA,
    OPCION_SINSTOCK,
    // E13 a E27 (abanico para el oral)
    OPCION_STOCK_MENOR,
    OPCION_STOCK_TOTAL,
    OPCION_PROMEDIO,
    OPCION_MAS_BARATO,
    OPCION_ALTA_CONSECUTIVA,
    OPCION_EXISTE_DESC,
    OPCION_BUSCAR_PARCIAL,
    OPCION_PRECIO_MENOR,
    OPCION_DESCUENTO,
    OPCION_MODIFICAR_STOCK,
    OPCION_REPONER,
    OPCION_BAJA_SIN_STOCK,
    OPCION_EXPORTAR_VIGENTES,
    OPCION_EXPORTAR_BAJAS,
    OPCION_BACKUP
};

// es el registro de los productos, la plantilla/ficha de producto
typedef struct
{
    int codigo;
    char descripcion[MAX_DESC];
    float precio;
    int stock;
    int activo; // 1 vigente, 0 dado de baja
} Producto;

// Prototipos de archivos
FILE *abrirArchivo(const char *nombreArchivo);
int leerRegistro(FILE *arch, long posicion, Producto *prod);
int escribirRegistro(FILE *arch, long posicion, Producto prod);
long contarRegistros(FILE *arch);
long buscarCodigo(FILE *arch, int codigo, int activoBuscado);
long buscarPorCodigo(FILE *arch, int codigo);
int guardarAlFinal(FILE *arch, Producto prod);
int actualizarStock(FILE *arch, long posicion, int cantidad);
int darDeBaja(FILE *arch, long posicion);
long compactarArchivo(const char *nombreArchivo, const char *nombreTemp);
int modificarPrecio(FILE *arch, long posicion, float nuevoPrecio);          // TODO 1
int reactivarProducto(FILE *arch, long posicion);                           // TODO 2
long exportarStockBajo(FILE *arch, const char *nombreTxt, int stockMinimo); // TODO 3
long buscarPorDescripcion(FILE *arch, const char *descripcionBuscada);      // TODO 4
int generarCodigoUnico(FILE *arch, int minimo, int maximo);                 // TODO 5

// ejercicios prototipo
// E1
long contarVigentes(FILE *arch);
void opcionContar(FILE *arch);

// E3
float valorInventario(FILE *arch);
void opcionValorInventario(FILE *arch);

// E4
long posicionMasCaro(FILE *arch);
void mostrarOpcionMasCaro(FILE *arch);

// E5
int modificarDescripcion(FILE *arch, long posicion, const char *nuevaDescripcion);
void opcionDescripcionNueva(FILE *arch);

// E6
long aumentarPrecio(FILE *arch, float porcentaje);
void opcionAumentarPrecio(FILE *arch);

// E7
long exportarRangoPrecio(FILE *arch, const char *nombreTxt, float minimo, float maximo);
void opcionExportarRango(FILE *arch);

// E8
int generarCodigoSeguro(FILE *arch, int minimo, int maximo);
void opcionAltaSegura(FILE *arch);

// E9
int sonIgualesSinMayusculas(const char *texto1, const char *texto2);
long buscarDescripcionSinMayusculas(FILE *arch, const char *descripcionBuscada);
void opcionBuscarSinMayusculas(FILE *arch);

// E10
long ordenarPorCodigo(FILE *arch);
void opcionOrdenar(FILE *arch);

// E11
long contarDadosDeBaja(FILE *arch);
void opcionContarDeBaja(FILE *arch);

// E12
long buscarSinStock(FILE *arch);
void opcionBuscarSinStock(FILE *arch);

// E13 a E27 (abanico para el oral, escritas por Claude el 1/12)
// Molde A: recorrer todo
long contarStockMenorA(FILE *arch, int limite);         // E13
void opcionContarStockMenorA(FILE *arch);
long stockTotal(FILE *arch);                            // E14
void opcionStockTotal(FILE *arch);
float precioPromedio(FILE *arch);                       // E15
void opcionPrecioPromedio(FILE *arch);
long posicionMasBarato(FILE *arch);                     // E16
void opcionMasBarato(FILE *arch);
int codigoSiguiente(FILE *arch);                        // E17
void opcionAltaConsecutiva(FILE *arch);
// Molde B: buscar el primero
int existeDescripcion(FILE *arch, const char *descripcion); // E18
void opcionExisteDescripcion(FILE *arch);
long buscarDescripcionParcial(FILE *arch, const char *pedazo); // E19
void opcionBuscarParcial(FILE *arch);
long buscarPrecioMenorA(FILE *arch, float precioMaximo); // E20
void opcionBuscarPrecioMenorA(FILE *arch);
// Molde C: modificar uno
int aplicarDescuento(FILE *arch, long posicion, float porcentaje); // E21
void opcionDescuento(FILE *arch);
int modificarStock(FILE *arch, long posicion, int nuevoStock); // E22
void opcionModificarStock(FILE *arch);
// Molde C': modificar todos los que cumplen
long reponerStock(FILE *arch, int limite, int cantidad); // E23
void opcionReponerStock(FILE *arch);
long darDeBajaSinStock(FILE *arch);                     // E24
void opcionBajaSinStock(FILE *arch);
// Molde D: exportar a texto
long exportarVigentes(FILE *arch, const char *nombreTxt); // E25
void opcionExportarVigentes(FILE *arch);
long exportarDadosDeBaja(FILE *arch, const char *nombreTxt); // E26
void opcionExportarBajas(FILE *arch);
// Binario a binario
long hacerBackup(FILE *arch, const char *nombreBackup); // E27
void opcionBackup(FILE *arch);
// Prototipos de pantalla
int menu(void);
Producto ingresarProducto(int codigo);
void encabezadoListado(void);
void mostrarProducto(Producto prod, long posicion);
void listarProductos(FILE *arch);
void opcionAlta(FILE *arch);
void opcionConsultar(FILE *arch);
void opcionPosicion(FILE *arch);
void opcionStock(FILE *arch);
void opcionBaja(FILE *arch);
void opcionPrecio(FILE *arch);
void opcionReactivar(FILE *arch);
void opcionExportar(FILE *arch);
void opcionBuscarDescripcion(FILE *arch);
void opcionAltaAutomatica(FILE *arch);

int main(void)
{
    FILE *arch;
    int opcion;
    long conservados;

    limpiaPantalla();
    utf8();
    Color();
    srand(time(NULL)); // semilla aleatoria, necesaria para generarCodigoUnico (TODO 5)

    arch = abrirArchivo(NOMBRE_ARCHIVO);
    if (arch == NULL)
    {
        printf("\nNo se pudo abrir ni crear %s\n", NOMBRE_ARCHIVO);
        return 1;
    }

    do
    {
        limpiaPantalla();
        opcion = menu();
        limpiaPantalla();

        switch (opcion)
        {
        case OPCION_ALTA:
            opcionAlta(arch);
            break;
        case OPCION_LISTAR:
            listarProductos(arch);
            break;
        case OPCION_CONSULTAR:
            opcionConsultar(arch);
            break;
        case OPCION_POSICION:
            opcionPosicion(arch);
            break;
        case OPCION_STOCK:
            opcionStock(arch);
            break;
        case OPCION_BAJA:
            opcionBaja(arch);
            break;
        case OPCION_COMPACTAR:
            // compactarArchivo reemplaza el archivo: tiene que estar cerrado
            fclose(arch);
            conservados = compactarArchivo(NOMBRE_ARCHIVO, NOMBRE_TEMP);
            if (conservados == ERROR_ARCHIVO)
                printf("No se pudo compactar el archivo.\n");
            else
                printf("Archivo compactado: quedaron %ld productos.\n", conservados);

            arch = abrirArchivo(NOMBRE_ARCHIVO);
            if (arch == NULL)
            {
                printf("No se pudo reabrir %s. Fin del programa.\n", NOMBRE_ARCHIVO);
                opcion = OPCION_SALIR;
            }
            break;
        case OPCION_PRECIO:
            opcionPrecio(arch);
            break;
        case OPCION_REACTIVAR:
            opcionReactivar(arch);
            break;
        case OPCION_EXPORTAR:
            opcionExportar(arch);
            break;
        case OPCION_BUSCAR_DESC:
            opcionBuscarDescripcion(arch);
            break;
        case OPCION_ALTA_AUTO:
            opcionAltaAutomatica(arch);
            break;
        case OPCION_CONTAR:
            opcionContar(arch);
            break;
        case OPCION_VALOR_INVENTARIO:
            opcionValorInventario(arch);
            break;
        case OPCION_MAS_CARO:
            mostrarOpcionMasCaro(arch);
            break;
        case OPCION_DESCRIPCION_NUEVA:
            opcionDescripcionNueva(arch);
            break;
        case OPCION_AUMENTAR_PRECIO:
            opcionAumentarPrecio(arch);
            break;
        case OPCION_EXPORTAR_RANGO:
            opcionExportarRango(arch);
            break;
        case OPCION_ALTA_SEGURA:
            opcionAltaSegura(arch);
            break;
        case OPCION_BUSCAR_SIN_MAYUS:
            opcionBuscarSinMayusculas(arch);
            break;
        case OPCION_ORDENAR:
            opcionOrdenar(arch);
            break;
        case OPCION_CONTAR_BAJA:
            opcionContarDeBaja(arch);
            break;
        case OPCION_SINSTOCK:
            opcionBuscarSinStock(arch);
            break;
        case OPCION_STOCK_MENOR:
            opcionContarStockMenorA(arch);
            break;
        case OPCION_STOCK_TOTAL:
            opcionStockTotal(arch);
            break;
        case OPCION_PROMEDIO:
            opcionPrecioPromedio(arch);
            break;
        case OPCION_MAS_BARATO:
            opcionMasBarato(arch);
            break;
        case OPCION_ALTA_CONSECUTIVA:
            opcionAltaConsecutiva(arch);
            break;
        case OPCION_EXISTE_DESC:
            opcionExisteDescripcion(arch);
            break;
        case OPCION_BUSCAR_PARCIAL:
            opcionBuscarParcial(arch);
            break;
        case OPCION_PRECIO_MENOR:
            opcionBuscarPrecioMenorA(arch);
            break;
        case OPCION_DESCUENTO:
            opcionDescuento(arch);
            break;
        case OPCION_MODIFICAR_STOCK:
            opcionModificarStock(arch);
            break;
        case OPCION_REPONER:
            opcionReponerStock(arch);
            break;
        case OPCION_BAJA_SIN_STOCK:
            opcionBajaSinStock(arch);
            break;
        case OPCION_EXPORTAR_VIGENTES:
            opcionExportarVigentes(arch);
            break;
        case OPCION_EXPORTAR_BAJAS:
            opcionExportarBajas(arch);
            break;
        case OPCION_BACKUP:
            opcionBackup(arch);
            break;
        case OPCION_SALIR:
            printf("\nFin del programa.\n");
            break;
        }

        if (opcion != OPCION_SALIR)
            pausa();

    } while (opcion != OPCION_SALIR);

    if (arch != NULL)
        fclose(arch);

    return 0;
}

// *********************************************************************************
//                               FUNCIONES DE ARCHIVO
//            (no imprimen nada: devuelven el resultado y el main decide)
// *********************************************************************************

// Abre para leer y modificar; si no existe, lo crea
FILE *abrirArchivo(const char *nombreArchivo)
{
    FILE *arch;

    arch = fopen(nombreArchivo, "rb+");
    if (arch == NULL)
        arch = fopen(nombreArchivo, "wb+");
    return arch;
}

// Acceso directo: salta 'posicion' registros desde el inicio
int leerRegistro(FILE *arch, long posicion, Producto *prod)
{
    fseek(arch, posicion * (long)sizeof(Producto), SEEK_SET);
    return fread(prod, sizeof(Producto), 1, arch) == 1;
}

// Gemela de leerRegistro: misma posición, pero escribe
int escribirRegistro(FILE *arch, long posicion, Producto prod)
{
    fseek(arch, posicion * (long)sizeof(Producto), SEEK_SET);
    return fwrite(&prod, sizeof(Producto), 1, arch) == 1;
}

long contarRegistros(FILE *arch)
{
    fseek(arch, 0L, SEEK_END);
    return ftell(arch) / (long)sizeof(Producto);
}

// Búsqueda secuencial por código y estado: devuelve la posición o NO_ENCONTRADO.
// Se generalizó con activoBuscado para no duplicar la búsqueda (regla 12):
// la reactivación necesita encontrar justamente a los dados de baja.
long buscarCodigo(FILE *arch, int codigo, int activoBuscado)
{
    Producto prod;
    long posicion = 0;
    long encontrado = NO_ENCONTRADO;
    size_t leidos;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1 && encontrado == NO_ENCONTRADO)
    {
        if (prod.codigo == codigo && prod.activo == activoBuscado)
            encontrado = posicion;
        else
        {
            posicion++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
    }
    return encontrado;
}

// La búsqueda de siempre: solo productos vigentes
long buscarPorCodigo(FILE *arch, int codigo)
{
    return buscarCodigo(arch, codigo, ACTIVO);
}

// Devuelve 1 si pudo escribir el registro completo
int guardarAlFinal(FILE *arch, Producto prod)
{
    fseek(arch, 0L, SEEK_END);
    return fwrite(&prod, sizeof(Producto), 1, arch) == 1;
}

// Modificación in place: leer, cambiar y reescribir
int actualizarStock(FILE *arch, long posicion, int cantidad)
{
    Producto prod;
    int actualizado = 0;

    // cantidad positiva ingresa, negativa egresa: el stock resultante no puede ser negativo
    if (leerRegistro(arch, posicion, &prod) &&
        prod.stock + cantidad >= 0)
    {
        prod.stock += cantidad;
        actualizado = escribirRegistro(arch, posicion, prod);
    }
    return actualizado;
}

// Baja lógica: el registro queda en el archivo con activo = 0
int darDeBaja(FILE *arch, long posicion)
{
    Producto prod;
    int ok = 0;

    if (leerRegistro(arch, posicion, &prod))
    {
        prod.activo = DADO_DE_BAJA;
        ok = escribirRegistro(arch, posicion, prod);
    }
    return ok;
}

// Baja física: copia los activos a un temporal, borra el original y renombra.
// Devuelve cuántos productos quedaron, o ERROR_ARCHIVO.
// El archivo tiene que estar CERRADO antes de llamarla.
long compactarArchivo(const char *nombreArchivo, const char *nombreTemp)
{
    FILE *origen, *destino;
    Producto prod;
    long conservados = ERROR_ARCHIVO;
    size_t leidos;

    origen = fopen(nombreArchivo, "rb");
    if (origen != NULL)
    {
        // sabiendo que el original abrió, creo el temporal
        destino = fopen(nombreTemp, "wb");
        if (destino != NULL)
        {
            conservados = 0;
            leidos = fread(&prod, sizeof(Producto), 1, origen);
            while (leidos == 1)
            {
                if (prod.activo)
                {
                    fwrite(&prod, sizeof(Producto), 1, destino);
                    conservados++;
                }
                leidos = fread(&prod, sizeof(Producto), 1, origen);
            }
            fclose(origen);
            fclose(destino);
            // se borra recién cuando el temporal está completo
            remove(nombreArchivo);
            rename(nombreTemp, nombreArchivo);
        }
        else
        {
            fclose(origen);
        }
    }

    return conservados;
}

// TODO 1 - MODIFICAR PRECIO
// Cambia el precio del producto que está en 'posicion' por 'nuevoPrecio'.
// Devuelve 1 si pudo reescribir el registro, 0 si no.

// leer - cambiar - escribir
/*leo el registro completo , le cambio solo el precio y lo vuelvo a escribir en la misma posicion*/
int modificarPrecio(FILE *arch, long posicion, float nuevoPrecio)
{
    Producto prod;      // variable tipo producto
    int modificado = 0; // 1 es ok, si falla queda en 0 y no afecta nada

    if (leerRegistro(arch, posicion, &prod)) // leer registro era un fseek + fread
    {
        prod.precio = nuevoPrecio;                           // el cambio es solo en memoria
        modificado = escribirRegistro(arch, posicion, prod); // este hace fseek en la misma posicion y hace fwrite luego
    }

    return modificado;
}

// TODO 2 - REACTIVAR PRODUCTO
// Deshace la baja lógica del producto que está en 'posicion'.
// Devuelve 1 si pudo reescribir el registro, 0 si no.
int reactivarProducto(FILE *arch, long posicion)
{
    Producto prod; // variable tipo producto
    int reactivado = 0;

    if (leerRegistro(arch, posicion, &prod)) // leer registro es un fseek + fread
    {
        prod.activo = ACTIVO;                                // el cambio es solo en memoria
        reactivado = escribirRegistro(arch, posicion, prod); // este hace fseek en la misma posicion
    }

    return reactivado;
}

// TODO 3 - EXPORTAR STOCK BAJO
// Escribe en el archivo de texto 'nombreTxt' los productos vigentes con stock
// menor a 'stockMinimo', una línea por producto: codigo;descripcion;stock
// Devuelve cuántos productos exportó, o ERROR_ARCHIVO si no pudo crear el archivo.
long exportarStockBajo(FILE *arch, const char *nombreTxt, int stockMinimo)
{

    FILE *txt;
    Producto prod;
    size_t leidos;
    long exportados = ERROR_ARCHIVO;

    txt = fopen(nombreTxt, "w");

    if (txt != NULL)
    {
        exportados = 0;
        rewind(arch);                                     // cursor al principio
        leidos = fread(&prod, sizeof(Producto), 1, arch); // leo el primero
        while (leidos == 1)                               // mientras haya leído uno
        {
            if (prod.activo && prod.stock < stockMinimo)
            {
                fprintf(txt, "%d;%s;%d\n", prod.codigo,
                        prod.descripcion, prod.stock);
                exportados++;
            }
            leidos = fread(&prod, sizeof(Producto), 1, arch); // leo el siguiente
        }
        fclose(txt);
    }

    return exportados;
}

// TODO 4 - BUSCAR POR DESCRIPCIÓN
// Busca secuencialmente, desde el principio del archivo, el primer producto
// VIGENTE cuya descripción coincida exactamente con 'descripcionBuscada'.
// Usar sonIguales() de utiles.h para comparar las cadenas.
// Devuelve la posición del registro encontrado, o NO_ENCONTRADO si no existe.
long buscarPorDescripcion(FILE *arch, const char *descripcionBuscada)
{
    Producto prod;
    long posicion = 0;
    long encontrado = NO_ENCONTRADO;
    size_t leidos;

    rewind(arch); // vamos al principio del archivo

    leidos = fread(&prod, sizeof(Producto), 1, arch);

    while (leidos == 1 && encontrado == NO_ENCONTRADO)
    {
        if (sonIguales(prod.descripcion, (char *)descripcionBuscada) && prod.activo)
        {
            encontrado = posicion;
        }
        else
        {
            posicion++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
    }

    return encontrado;
}

// TODO 5 - GENERAR CÓDIGO ÚNICO
// Genera un código de producto al azar en el rango [minimo, maximo] que no
// pertenezca a ningún producto ya existente en el archivo (ni vigente ni dado
// de baja). Usar generarNumAleatorio() de utiles.h y reutilizar buscarCodigo()
// para comprobar que el código generado todavía no existe.
// Devuelve el código único generado.
int generarCodigoUnico(FILE *arch, int minimo, int maximo)
{
    int codigo = 0;
    do
    {

        codigo = generarNumAleatorio(minimo, maximo);

    } while (buscarCodigo(arch, codigo, ACTIVO) != NO_ENCONTRADO || buscarCodigo(arch, codigo, DADO_DE_BAJA) != NO_ENCONTRADO);

    return codigo;
}

// *********************************************************************************
//                         FUNCIONES DE PANTALLA Y OPCIONES
// *********************************************************************************

int menu(void)
{
    printf("\n\tSTOCK DEL DEPÓSITO - %s\n", NOMBRE_ARCHIVO);
    linea(ANCHO_LINEA, '=');
    printf("  %2d. Alta de producto\n", OPCION_ALTA);
    printf("  %2d. Listar productos\n", OPCION_LISTAR);
    printf("  %2d. Consultar por código\n", OPCION_CONSULTAR);
    printf("  %2d. Ver registro por posición\n", OPCION_POSICION);
    printf("  %2d. Ingreso / egreso de stock\n", OPCION_STOCK);
    printf("  %2d. Baja lógica\n", OPCION_BAJA);
    printf("  %2d. Compactar archivo (baja física)\n", OPCION_COMPACTAR);
    printf("  %2d. Modificar precio\n", OPCION_PRECIO);
    printf("  %2d. Reactivar producto\n", OPCION_REACTIVAR);
    printf("  %2d. Exportar stock bajo a %s\n", OPCION_EXPORTAR, NOMBRE_EXPORT);
    printf("  %2d. Buscar por descripción\n", OPCION_BUSCAR_DESC);
    printf("  %2d. Alta automática (código al azar)\n", OPCION_ALTA_AUTO);
    printf("  %2d. Contar Vigentes\n", OPCION_CONTAR);
    printf("  %2d. Contar Valor total del Inventario\n", OPCION_VALOR_INVENTARIO);
    printf("  %2d. Producto mas caro del Inventario\n", OPCION_MAS_CARO);
    printf("  %2d. Cambiar descripcion en producto\n", OPCION_DESCRIPCION_NUEVA);
    printf("  %2d. Aumentar precios por porcentajes\n", OPCION_AUMENTAR_PRECIO);
    printf("  %2d. Exportar por rango de precio a precios.txt\n", OPCION_EXPORTAR_RANGO);
    printf("  %2d. Alta automática segura (rango a elegir)\n", OPCION_ALTA_SEGURA);
    printf("  %2d. Buscar por descripción (sin mayúsculas)\n", OPCION_BUSCAR_SIN_MAYUS);
    printf("  %2d. Ordenar el archivo por código\n", OPCION_ORDENAR);
    printf("  %2d. Contar productos dado de baja\n", OPCION_CONTAR_BAJA);
    printf("  %2d. Buscar producto sin stock\n", OPCION_SINSTOCK);
    linea(ANCHO_LINEA, '-');
    printf("  %2d. Contar productos con stock menor a...\n", OPCION_STOCK_MENOR);
    printf("  %2d. Stock total (unidades)\n", OPCION_STOCK_TOTAL);
    printf("  %2d. Precio promedio\n", OPCION_PROMEDIO);
    printf("  %2d. Producto más barato\n", OPCION_MAS_BARATO);
    printf("  %2d. Alta con código consecutivo\n", OPCION_ALTA_CONSECUTIVA);
    printf("  %2d. ¿Existe una descripción?\n", OPCION_EXISTE_DESC);
    printf("  %2d. Buscar por parte de la descripción\n", OPCION_BUSCAR_PARCIAL);
    printf("  %2d. Buscar el primero con precio menor a...\n", OPCION_PRECIO_MENOR);
    printf("  %2d. Aplicar descuento a un producto\n", OPCION_DESCUENTO);
    printf("  %2d. Modificar stock (valor nuevo)\n", OPCION_MODIFICAR_STOCK);
    printf("  %2d. Reponer stock a los de stock bajo\n", OPCION_REPONER);
    printf("  %2d. Dar de baja a los que no tienen stock\n", OPCION_BAJA_SIN_STOCK);
    printf("  %2d. Exportar vigentes a vigentes.txt\n", OPCION_EXPORTAR_VIGENTES);
    printf("  %2d. Exportar dados de baja a bajas.txt\n", OPCION_EXPORTAR_BAJAS);
    printf("  %2d. Backup de vigentes a backup.dat\n", OPCION_BACKUP);
    printf("  %2d. Salir\n", OPCION_SALIR);
    linea(ANCHO_LINEA, '=');

    return pedirEnteroRango("Opción: ", OPCION_SALIR, OPCION_BACKUP);
}

// Arma el struct con datos del teclado (no toca el archivo)
Producto ingresarProducto(int codigo)
{
    Producto prod;

    prod.codigo = codigo;
    leerCadena(prod.descripcion, MAX_DESC, "Descripción: ");
    leerFlotante("Precio: ", &prod.precio);
    prod.stock = pedirEnteroRango("Stock inicial: ", 0, STOCK_MAX);
    prod.activo = ACTIVO;
    return prod;
}

void encabezadoListado(void)
{
    printf("\n[Pos]  Cód.  %-30s %10s %7s\n", "Descripción", "Precio", "Stock");
    linea(ANCHO_LINEA, '-');
}

void mostrarProducto(Producto prod, long posicion)
{
    printf("[%3ld] %5d  %-30s %10.2f %7d\n", posicion, prod.codigo,
           prod.descripcion, prod.precio, prod.stock);
}

void listarProductos(FILE *arch)
{
    Producto prod;
    long posicion = 0;
    size_t leidos;

    encabezadoListado();
    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.activo)
            mostrarProducto(prod, posicion);
        posicion++;
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }
}

// ALTA: si el código pertenece a un producto dado de baja, no se duplica:
// se indica que corresponde reactivarlo
void opcionAlta(FILE *arch)
{
    Producto prod;
    int codigo;

    printf("\n\tALTA DE PRODUCTO\n");
    linea(ANCHO_LINEA, '-');
    codigo = pedirEnteroRango("Código: ", COD_MIN, COD_MAX);

    if (buscarPorCodigo(arch, codigo) != NO_ENCONTRADO)
    {
        printf("Ya existe un producto vigente con ese código.\n");
    }
    else if (buscarCodigo(arch, codigo, DADO_DE_BAJA) != NO_ENCONTRADO)
    {
        printf("Ese código pertenece a un producto dado de baja.\n");
        printf("Use la opción %d para reactivarlo.\n", OPCION_REACTIVAR);
    }
    else
    {
        prod = ingresarProducto(codigo);
        if (guardarAlFinal(arch, prod))
            printf("Producto guardado.\n");
        else
            printf("No se pudo guardar el producto.\n");
    }
}

void opcionConsultar(FILE *arch)
{
    Producto prod;
    long posicion;

    printf("\n\tCONSULTA POR CÓDIGO\n");
    linea(ANCHO_LINEA, '-');
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, posicion);
    }
}

// Muestra el registro tal como está en el disco, aunque esté dado de baja
void opcionPosicion(FILE *arch)
{
    Producto prod;
    long cantidad, posicion;

    printf("\n\tVER REGISTRO POR POSICIÓN\n");
    linea(ANCHO_LINEA, '-');
    cantidad = contarRegistros(arch);

    if (cantidad == 0)
        printf("El archivo está vacío.\n");
    else
    {
        printf("El archivo tiene %ld registros (posiciones 0 a %ld).\n", cantidad, cantidad - 1);
        posicion = pedirEnteroRango("Posición: ", 0, (int)(cantidad - 1));
        if (leerRegistro(arch, posicion, &prod))
        {
            encabezadoListado();
            mostrarProducto(prod, posicion);
            if (!prod.activo)
                printf("(registro dado de baja: sigue en el archivo)\n");
        }
    }
}

void opcionStock(FILE *arch)
{
    Producto prod;
    long posicion;
    int cantidad;

    printf("\n\tINGRESO / EGRESO DE STOCK\n");
    linea(ANCHO_LINEA, '-');
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        cantidad = leerEntero("Cantidad (+ ingresa / - egresa): ");
        if (actualizarStock(arch, posicion, cantidad))
            printf("Stock actualizado   (%d -> %d)\n", prod.stock, prod.stock + cantidad);
        else
            printf("Stock insuficiente\n");
    }
}

void opcionBaja(FILE *arch)
{
    long posicion;

    printf("\n\tBAJA LÓGICA\n");
    linea(ANCHO_LINEA, '-');
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (darDeBaja(arch, posicion))
        printf("Producto dado de baja.\n");
    else
        printf("No se pudo dar de baja.\n");
}

void opcionPrecio(FILE *arch)
{
    Producto prod;
    long posicion;
    float nuevoPrecio;

    printf("\n\tMODIFICAR PRECIO\n");
    linea(ANCHO_LINEA, '-');

    // pedimos el cod y lo buscamos
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    // preguntamos si existe
    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        // mostramos el actual y pedimos denuevo
        printf("%s - precio actual: $%.2f\n", prod.descripcion, prod.precio);
        leerFlotante("Nuevo precio: ", &nuevoPrecio);
        while (nuevoPrecio <= 0)
        {
            printf("El precio tiene que ser mayor que cero.\n");
            leerFlotante("Nuevo precio: ", &nuevoPrecio);
        }

        if (modificarPrecio(arch, posicion, nuevoPrecio))
            printf("Precio actualizado   ($%.2f -> $%.2f)\n", prod.precio, nuevoPrecio);
        else
            printf("No se pudo modificar el precio.\n");
    }
}

void opcionReactivar(FILE *arch)
{
    long posicion;
    int codigo;

    printf("\n\tREACTIVAR PRODUCTO\n");
    linea(ANCHO_LINEA, '-');
    codigo = leerEntero("Código: ");
    posicion = buscarCodigo(arch, codigo, DADO_DE_BAJA);

    if (posicion == NO_ENCONTRADO)
        printf("No hay un producto dado de baja con ese código.\n");
    else if (reactivarProducto(arch, posicion))
        printf("Producto reactivado.\n");
    else
        printf("No se pudo reactivar.\n");
}

void opcionExportar(FILE *arch)
{
    long exportados;

    printf("\n\tEXPORTAR STOCK BAJO\n");
    linea(ANCHO_LINEA, '-');
    exportados = exportarStockBajo(arch, NOMBRE_EXPORT, STOCK_MINIMO);

    if (exportados == ERROR_ARCHIVO)
        printf("No se pudo crear %s\n", NOMBRE_EXPORT);
    else
        printf("Se exportaron %ld productos con stock menor a %d a %s\n",
               exportados, STOCK_MINIMO, NOMBRE_EXPORT);
}

void opcionBuscarDescripcion(FILE *arch)
{
    char texto[MAX_DESC];
    Producto prod;
    long posicion;

    printf("\n\tBUSCAR POR DESCRIPCIÓN\n");
    linea(ANCHO_LINEA, '-');
    leerCadena(texto, MAX_DESC, "Descripción exacta a buscar: ");
    posicion = buscarPorDescripcion(arch, texto);

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con esa descripción.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, posicion);
    }
}

void opcionAltaAutomatica(FILE *arch)
{
    Producto prod;
    int codigo;

    printf("\n\tALTA AUTOMÁTICA (código al azar)\n");
    linea(ANCHO_LINEA, '-');
    codigo = generarCodigoUnico(arch, COD_MIN, COD_MAX);
    printf("Código asignado: %d\n", codigo);

    prod = ingresarProducto(codigo);
    if (guardarAlFinal(arch, prod))
        printf("Producto guardado.\n");
    else
        printf("No se pudo guardar el producto.\n");
}

// Funciones nuevas de practica

// E1
long contarVigentes(FILE *arch)
{
    Producto prod;
    long cantidad = 0;
    size_t leidos;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.activo)
        {
            cantidad++;
        }
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }
    return cantidad;
}

void opcionContar(FILE *arch)
{
    long cantidad;

    printf("\n\tCONTAR PRODUCTOS\n");
    linea(ANCHO_LINEA, '-');
    cantidad = contarVigentes(arch);

    if (cantidad == 0)
    {
        printf("No hay nada que contar en este archivo\n");
    }
    else
    {
        printf("Hay %ld productos vigentes\n", cantidad);
    }
}

// E3
float valorInventario(FILE *arch)
{
    Producto prod;
    float precioCompleto = 0;
    float precioporStock = 0;
    size_t leidos;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.activo)
        {
            precioporStock = prod.precio * prod.stock;
            precioCompleto += precioporStock;
        }
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }
    return precioCompleto;
}

void opcionValorInventario(FILE *arch)
{
    float precioCompleto;
    printf("\n\tVALOR TOTAL DEL STOCK\n");
    linea(ANCHO_LINEA, '-');
    precioCompleto = valorInventario(arch);

    if (precioCompleto == 0)
    {
        printf("\nNo tenes ningun stock en el inventario\n");
    }
    else
    {
        printf("\nEl valor de tu stock es de $%.2f\n", precioCompleto);
    }
}

// E4
long opcionMasCaro(FILE *arch)
{
    Producto prod;
    long posicion = 0;
    long posMasCaro = NO_ENCONTRADO;
    size_t leidos;
    float precioMasCaro = 0;

    rewind(arch); // vamos al principio del archivo

    leidos = fread(&prod, sizeof(Producto), 1, arch);

    while (leidos == 1)
    {
        if (prod.activo && (posMasCaro == NO_ENCONTRADO || prod.precio > precioMasCaro))
        {
            precioMasCaro = prod.precio;
            posMasCaro = posicion;
        }

        posicion++;
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }

    return posMasCaro;
}

void mostrarOpcionMasCaro(FILE *arch)
{
    Producto prod;
    long posMasCaro;

    printf("\n\t Producto mas caro del inventario");
    linea(ANCHO_LINEA, '-');
    posMasCaro = opcionMasCaro(arch);

    if (posMasCaro == NO_ENCONTRADO)
    {
        printf("\nNo tenes ningun producto en el inventario\n");
    }
    else if (leerRegistro(arch, posMasCaro, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, posMasCaro);
    }
}

// E5

int modificarDescripcion(FILE *arch, long posicion, const char *nuevaDescripcion)
{
    Producto prod;      // variable tipo producto
    int modificado = 0; // 1 es ok, si falla queda en 0 y no afecta nada

    if (leerRegistro(arch, posicion, &prod)) // leer registro era un fseek + fread
    {
        strcpy(prod.descripcion, nuevaDescripcion);
        modificado = escribirRegistro(arch, posicion, prod); // este hace fseek en la misma posicion y hace fwrite luego
    }

    return modificado;
}

void opcionDescripcionNueva(FILE *arch)
{
    Producto prod;
    long posicion;
    char nuevaDescripcion[MAX_DESC];

    printf("\n\tMODIFICAR DESCRIPCION\n");
    linea(ANCHO_LINEA, '-');
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        printf("Descripcion Actual: %s\n", prod.descripcion);

        leerCadena(nuevaDescripcion, MAX_DESC, "Nueva descripcion: ");

        if (modificarDescripcion(arch, posicion, nuevaDescripcion))
            printf("Descripcion Actualizada   (%s -> %s)\n", prod.descripcion, nuevaDescripcion);
        else
            printf("No se pudo modificar la descripcion.\n");
    }
}

// E6

long aumentarPrecio(FILE *arch, float porcentaje)
{
    Producto prod; // variable tipo producto
    long cantidad = contarRegistros(arch);

    long modificados = 0;
    long pos;

    for (pos = 0; pos < cantidad; pos++)
    {
        if (leerRegistro(arch, pos, &prod) && prod.activo)
        {
            prod.precio = prod.precio * (1 + porcentaje / 100);
            if (escribirRegistro(arch, pos, prod))
            {
                modificados++;
            }
        }
    }
    return modificados;
}

void opcionAumentarPrecio(FILE *arch)
{
    float porcentaje;
    long modificados;

    printf("\nAUMENTAR PRECIOS\n");
    linea(ANCHO_LINEA, '-');

    leerFlotante("Porcentaje de aumento:", &porcentaje);

    while (porcentaje <= 0)
    {
        printf("El porcentaje tiene que ser mayor a 0");
        leerFlotante("Porcentaje de aumento:", &porcentaje);
    }

    modificados = aumentarPrecio(arch, porcentaje);
    printf("Se actualizaron %ld precios", modificados);
}

// E7
//  Molde: TODO 3 (exportarStockBajo). Cambian la condición del if, el formato
//  de la línea y se agrega una línea de títulos antes de recorrer.
long exportarRangoPrecio(FILE *arch, const char *nombreTxt, float minimo, float maximo)
{
    FILE *txt;
    Producto prod;
    size_t leidos;
    long exportados = ERROR_ARCHIVO; // si no se puede crear el txt, queda así

    txt = fopen(nombreTxt, "w"); // "w": lo crea (o lo vacía si ya existía), en modo texto
    if (txt != NULL)
    {
        exportados = 0;
        fprintf(txt, "codigo;descripcion;precio\n"); // títulos: UNA sola vez, antes del while

        rewind(arch);                                     // recorro desde el principio
        leidos = fread(&prod, sizeof(Producto), 1, arch); // lectura adelantada
        while (leidos == 1)
        {
            // vigente Y dentro del rango (los dos extremos incluidos)
            if (prod.activo && prod.precio >= minimo && prod.precio <= maximo)
            {
                fprintf(txt, "%d;%s;%.2f\n", prod.codigo, prod.descripcion, prod.precio);
                exportados++;
            }
            leidos = fread(&prod, sizeof(Producto), 1, arch); // siempre: paso al siguiente
        }
        fclose(txt); // cierro el txt (el binario sigue abierto: es el del main)
    }
    return exportados;
}

void opcionExportarRango(FILE *arch)
{
    float minimo, maximo;
    long exportados;

    printf("\n\tEXPORTAR POR RANGO DE PRECIO\n");
    linea(ANCHO_LINEA, '-');
    leerFlotante("Precio mínimo: ", &minimo);
    leerFlotante("Precio máximo: ", &maximo);
    while (maximo < minimo) // el rango tiene que tener sentido
    {
        printf("El máximo no puede ser menor que el mínimo.\n");
        leerFlotante("Precio máximo: ", &maximo);
    }

    exportados = exportarRangoPrecio(arch, "precios.txt", minimo, maximo);
    if (exportados == ERROR_ARCHIVO)
        printf("No se pudo crear precios.txt\n");
    else
        printf("Se exportaron %ld productos a precios.txt\n", exportados);
}

// E8
//  Mejora del TODO 5: si todos los códigos del rango ya existen, el TODO 5 se
//  queda en un bucle infinito. Acá se corta después de MAX_INTENTOS intentos.
#define MAX_INTENTOS 1000

int generarCodigoSeguro(FILE *arch, int minimo, int maximo)
{
    int codigo;
    int intentos = 0;
    int existe; // 1 si el código ya está en el archivo (vigente o de baja)

    do
    {
        codigo = generarNumAleatorio(minimo, maximo);
        intentos++;
        existe = buscarCodigo(arch, codigo, ACTIVO) != NO_ENCONTRADO ||
                 buscarCodigo(arch, codigo, DADO_DE_BAJA) != NO_ENCONTRADO;
    } while (existe && intentos < MAX_INTENTOS); // repito si existe Y me quedan intentos

    if (existe)                 // salí porque se acabaron los intentos
        codigo = NO_ENCONTRADO; // aviso que no encontré uno libre
    return codigo;
}

void opcionAltaSegura(FILE *arch)
{
    Producto prod;
    int minimo, maximo, codigo;

    printf("\n\tALTA AUTOMÁTICA SEGURA\n");
    linea(ANCHO_LINEA, '-');
    minimo = pedirEnteroRango("Código mínimo: ", COD_MIN, COD_MAX);
    maximo = pedirEnteroRango("Código máximo: ", minimo, COD_MAX); // nunca menor que el mínimo

    codigo = generarCodigoSeguro(arch, minimo, maximo);
    if (codigo == NO_ENCONTRADO)
        printf("No quedan códigos libres entre %d y %d.\n", minimo, maximo);
    else
    {
        printf("Código asignado: %d\n", codigo);
        prod = ingresarProducto(codigo); // igual que opcionAltaAutomatica
        if (guardarAlFinal(arch, prod))
            printf("Producto guardado.\n");
        else
            printf("No se pudo guardar el producto.\n");
    }
}

// E9
//  Compara dos textos letra por letra, pasando cada letra a minúscula con tolower
//  (de ctype.h, que llega por utiles.h). Devuelve 1 si son iguales, 0 si no.
int sonIgualesSinMayusculas(const char *texto1, const char *texto2)
{
    int i = 0;

    // avanzo mientras no se termine texto1 y las letras coincidan
    // (el (unsigned char) es para que las letras con tilde no den problema)
    while (texto1[i] != '\0' &&
           tolower((unsigned char)texto1[i]) == tolower((unsigned char)texto2[i]))
        i++;

    // si son iguales, los dos terminaron juntos: los dos están en '\0'
    return tolower((unsigned char)texto1[i]) == tolower((unsigned char)texto2[i]);
}

// Molde: TODO 4 (buscarPorDescripcion). Solo cambia la función que compara.
long buscarDescripcionSinMayusculas(FILE *arch, const char *descripcionBuscada)
{
    Producto prod;
    long posicion = 0;
    long encontrado = NO_ENCONTRADO;
    size_t leidos;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1 && encontrado == NO_ENCONTRADO) // molde BUSCAR: corto al encontrarlo
    {
        if (prod.activo && sonIgualesSinMayusculas(prod.descripcion, descripcionBuscada))
            encontrado = posicion;
        else
        {
            posicion++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
    }
    return encontrado;
}

void opcionBuscarSinMayusculas(FILE *arch)
{
    char texto[MAX_DESC];
    Producto prod;
    long posicion;

    printf("\n\tBUSCAR POR DESCRIPCIÓN (SIN MAYÚSCULAS)\n");
    linea(ANCHO_LINEA, '-');
    leerCadena(texto, MAX_DESC, "Descripción a buscar: ");
    posicion = buscarDescripcionSinMayusculas(arch, texto);

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con esa descripción.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, posicion);
    }
}

// E10
//  Ordena TODO el archivo por código con el método de burbujeo, usando el archivo
//  como si fuera un vector: leerRegistro(j) es como v[j] y escribirRegistro lo pisa.
//  Ojo: después de ordenar, los productos cambian de posición.
long ordenarPorCodigo(FILE *arch)
{
    Producto actual, siguiente;
    long cantidad = contarRegistros(arch);
    long i, j;
    long intercambios = 0;

    for (i = 0; i < cantidad - 1; i++) // cada pasada deja el mayor al final
    {
        for (j = 0; j < cantidad - 1 - i; j++) // comparo cada par de vecinos
        {
            if (leerRegistro(arch, j, &actual) &&
                leerRegistro(arch, j + 1, &siguiente) &&
                actual.codigo > siguiente.codigo) // están al revés
            {
                escribirRegistro(arch, j, siguiente); // los cruzo
                escribirRegistro(arch, j + 1, actual);
                intercambios++;
            }
        }
    }
    return intercambios;
}

void opcionOrdenar(FILE *arch)
{
    long intercambios;

    printf("\n\tORDENAR POR CÓDIGO\n");
    linea(ANCHO_LINEA, '-');
    intercambios = ordenarPorCodigo(arch);
    printf("Archivo ordenado (%ld intercambios).\n", intercambios);
    listarProductos(arch); // muestro cómo quedó
}

// E11

long contarDadosDeBaja(FILE *arch)
{
    Producto prod;
    size_t leidos;
    long dadosDeBaja = 0;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1) // mientras haya leído uno
    {
        if (prod.activo == DADO_DE_BAJA)
        {
            dadosDeBaja++;
        }
        leidos = fread(&prod, sizeof(Producto), 1, arch); // leo el siguiente
    }
    return dadosDeBaja;
}

void opcionContarDeBaja(FILE *arch)
{
    long dadosDeBaja;
    printf("\n\tCONTAR DADOS DE BAJA\n");
    linea(ANCHO_LINEA, '-');
    dadosDeBaja = contarDadosDeBaja(arch);

    if (dadosDeBaja == NO_ENCONTRADO)
    {
        printf("No hay productos dado de baja.\n");
    }
    else
    {
        printf("Los productos dado de baja son %ld.\n", dadosDeBaja);
    }
}

// E12

long buscarSinStock(FILE *arch)
{
    Producto prod;
    long posicion = 0;
    long sinStock = NO_ENCONTRADO;
    size_t leidos;

    rewind(arch); // vamos al principio del archivo

    leidos = fread(&prod, sizeof(Producto), 1, arch);

    while (leidos == 1 && sinStock == NO_ENCONTRADO)
    {
        if (prod.stock == 0 && prod.activo)
        {
            sinStock = posicion;
        }
        else
        {
            posicion++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
    }

    return sinStock;
}

void opcionBuscarSinStock(FILE *arch)
{
    Producto prod;
    long sinStock;

    printf("\n\tBUSCAR PRODUCTO SIN STOCK\n");
    linea(ANCHO_LINEA, '-');
    sinStock = buscarSinStock(arch);

    if (sinStock == NO_ENCONTRADO)
        printf("No existe un producto sin stock en el inventario.\n");
    else if (leerRegistro(arch, sinStock, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, sinStock);
    }
}

// *********************************************************************************
//            E13 a E27: ABANICO DE FUNCIONES POSIBLES PARA EL ORAL
// Escritas por Claude el 1/12. Cada una dice de qué molde sale y qué cambia
// respecto de la función base. "Consigna" = resultado con los datos de la consigna
// (101 Coca Cola 500 $1200 st40, 102 Agua tonica $720 st15, 103 Sprite $650 st8,
//  104 Pomelo $580 st5).
// Regla de siempre: la función de lógica NO imprime, devuelve. La opción imprime.
// *********************************************************************************

// =============================== MOLDE A: RECORRER TODO ===============================
// rewind + lectura adelantada + while (leidos == 1), SIN bandera, fread AFUERA del if.

// E13
// Molde A (contarVigentes / contarDadosDeBaja) con un parámetro.
// Cambia: la condición del if (vigente Y stock menor al límite).
// Consigna: límite 10 -> 2 (Sprite y Pomelo)
long contarStockMenorA(FILE *arch, int limite)
{
    Producto prod;
    size_t leidos;
    long cantidad = 0; // contador: arranca en 0 (acá no hay fopen que pueda fallar)

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch); // lectura adelantada
    while (leidos == 1)
    {
        if (prod.activo && prod.stock < limite)
            cantidad++;
        leidos = fread(&prod, sizeof(Producto), 1, arch); // siempre, afuera del if
    }
    return cantidad;
}

void opcionContarStockMenorA(FILE *arch)
{
    int limite;
    long cantidad;

    printf("\n\tCONTAR STOCK MENOR A UN LÍMITE\n");
    linea(ANCHO_LINEA, '-');
    limite = pedirEnteroRango("Límite de stock: ", 0, STOCK_MAX);
    cantidad = contarStockMenorA(arch, limite);

    if (cantidad == 0) // un contador "no encontró ninguno" es 0, no NO_ENCONTRADO
        printf("No hay productos vigentes con stock menor a %d.\n", limite);
    else
        printf("Hay %ld productos vigentes con stock menor a %d.\n", cantidad, limite);
}

// E14
// Molde A con acumulador (como valorInventario, E3).
// Cambia: se suma prod.stock en vez de precio * stock.
// Consigna: 40 + 15 + 8 + 5 = 68
long stockTotal(FILE *arch)
{
    Producto prod;
    size_t leidos;
    long total = 0; // acumulador: arranca en 0

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.activo)
            total += prod.stock; // total = total + prod.stock
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }
    return total;
}

void opcionStockTotal(FILE *arch)
{
    printf("\n\tSTOCK TOTAL\n");
    linea(ANCHO_LINEA, '-');
    printf("Stock total de los productos vigentes: %ld unidades.\n", stockTotal(arch));
}

// E15
// Molde A con acumulador Y contador a la vez (E3 + E1).
// Trampa: si no hay vigentes, cantidad = 0 y no se puede dividir por 0
// -> en ese caso devuelvo NO_ENCONTRADO (-1), que nunca puede ser un promedio de precios.
// Consigna: (1200 + 720 + 650 + 580) / 4 = 787.50
float precioPromedio(FILE *arch)
{
    Producto prod;
    size_t leidos;
    float suma = 0;
    long cantidad = 0;
    float promedio = NO_ENCONTRADO; // si no hay vigentes, queda en -1

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.activo)
        {
            suma += prod.precio;
            cantidad++;
        }
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }

    if (cantidad > 0)
        promedio = suma / cantidad; // suma es float -> la división da con decimales

    return promedio;
}

void opcionPrecioPromedio(FILE *arch)
{
    float promedio;

    printf("\n\tPRECIO PROMEDIO\n");
    linea(ANCHO_LINEA, '-');
    promedio = precioPromedio(arch);

    if (promedio == NO_ENCONTRADO)
        printf("No hay productos vigentes.\n");
    else
        printf("Precio promedio de los vigentes: $%.2f\n", promedio);
}

// E16
// Molde A de máximo/mínimo (posicionMasCaro, E4). Cambia: > por <.
// El primer vigente se toma siempre (posMasBarato todavía es NO_ENCONTRADO);
// así no hace falta inventar un "precio muy grande" para arrancar.
// Consigna: 3 (Pomelo, $580)
long posicionMasBarato(FILE *arch)
{
    Producto prod;
    size_t leidos;
    long posicion = 0;
    long posMasBarato = NO_ENCONTRADO;
    float precioMasBarato = 0;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.activo && (posMasBarato == NO_ENCONTRADO || prod.precio < precioMasBarato))
        {
            precioMasBarato = prod.precio;
            posMasBarato = posicion;
        }
        posicion++;
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }
    return posMasBarato;
}

void opcionMasBarato(FILE *arch)
{
    Producto prod;
    long posicion;

    printf("\n\tPRODUCTO MÁS BARATO\n");
    linea(ANCHO_LINEA, '-');
    posicion = posicionMasBarato(arch);

    if (posicion == NO_ENCONTRADO)
        printf("No hay productos vigentes.\n");
    else if (leerRegistro(arch, posicion, &prod)) // la función da la posición: hay que leerlo
    {
        encabezadoListado();
        mostrarProducto(prod, posicion);
    }
}

// E17
// Molde A de máximo, pero sobre el código y SIN mirar prod.activo:
// un código dado de baja también está ocupado (misma idea que el TODO 5).
// Devuelve el mayor código + 1; COD_MIN si el archivo está vacío;
// NO_ENCONTRADO si el siguiente se pasaría de COD_MAX.
// Consigna: 104 + 1 = 105
int codigoSiguiente(FILE *arch)
{
    Producto prod;
    size_t leidos;
    int mayor = COD_MIN - 1; // si el archivo está vacío, mayor + 1 = COD_MIN
    int siguiente = NO_ENCONTRADO;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1)
    {
        if (prod.codigo > mayor) // sin prod.activo: cuentan también los de baja
            mayor = prod.codigo;
        leidos = fread(&prod, sizeof(Producto), 1, arch);
    }

    if (mayor + 1 <= COD_MAX)
        siguiente = mayor + 1;

    return siguiente;
}

// Molde: opcionAltaAutomatica, cambiando generarCodigoUnico por codigoSiguiente
void opcionAltaConsecutiva(FILE *arch)
{
    Producto prod;
    int codigo;

    printf("\n\tALTA CON CÓDIGO CONSECUTIVO\n");
    linea(ANCHO_LINEA, '-');
    codigo = codigoSiguiente(arch);

    if (codigo == NO_ENCONTRADO)
        printf("No quedan códigos libres después del mayor (máximo %d).\n", COD_MAX);
    else
    {
        printf("Código asignado: %d\n", codigo);
        prod = ingresarProducto(codigo);
        if (guardarAlFinal(arch, prod))
            printf("Producto guardado.\n");
        else
            printf("No se pudo guardar el producto.\n");
    }
}

// ============================= MOLDE B: BUSCAR EL PRIMERO =============================
// rewind + lectura adelantada + while (leidos == 1 && encontrado == NO_ENCONTRADO),
// fread en el ELSE. Lo que corta el bucle cuando lo encuentra es la bandera.

// E18
// Molde B, pero devuelve 1/0 (sí/no) en vez de la posición.
// Truco: reusar buscarPorDescripcion (TODO 4) en vez de repetir el while: modularizar.
// Versión larga equivalente: el TODO 4 con "existe = 1" en lugar de "encontrado = posicion".
// Consigna: "Sprite" -> 1, "Fanta" -> 0
int existeDescripcion(FILE *arch, const char *descripcion)
{
    return buscarPorDescripcion(arch, descripcion) != NO_ENCONTRADO; // != NO_ENCONTRADO = "lo encontró"
}

void opcionExisteDescripcion(FILE *arch)
{
    char texto[MAX_DESC];

    printf("\n\t¿EXISTE UNA DESCRIPCIÓN?\n");
    linea(ANCHO_LINEA, '-');
    leerCadena(texto, MAX_DESC, "Descripción exacta: ");

    if (existeDescripcion(arch, texto))
        printf("Sí, existe un producto vigente llamado \"%s\".\n", texto);
    else
        printf("No, no hay ningún producto vigente llamado \"%s\".\n", texto);
}

// E19
// Molde B (TODO 4) con búsqueda PARCIAL.
// strstr(texto, pedazo) devuelve un puntero a donde aparece 'pedazo' dentro de 'texto',
// o NULL si no aparece. Cambia: sonIguales(...) por strstr(...) != NULL.
// strstr ya recibe const char *, así que acá NO hace falta el cast (char *) del TODO 4.
// Consigna: "Cola" -> 0 (Coca Cola 500), "ri" -> 2 (Sprite)
long buscarDescripcionParcial(FILE *arch, const char *pedazo)
{
    Producto prod;
    size_t leidos;
    long posicion = 0;
    long encontrado = NO_ENCONTRADO;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1 && encontrado == NO_ENCONTRADO)
    {
        if (prod.activo && strstr(prod.descripcion, pedazo) != NULL)
            encontrado = posicion;
        else
        {
            posicion++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
    }
    return encontrado;
}

void opcionBuscarParcial(FILE *arch)
{
    char texto[MAX_DESC];
    Producto prod;
    long posicion;

    printf("\n\tBUSCAR POR PARTE DE LA DESCRIPCIÓN\n");
    linea(ANCHO_LINEA, '-');
    leerCadena(texto, MAX_DESC, "Texto a buscar: ");
    posicion = buscarDescripcionParcial(arch, texto);

    if (posicion == NO_ENCONTRADO)
        printf("Ningún producto vigente contiene \"%s\".\n", texto);
    else if (leerRegistro(arch, posicion, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, posicion);
    }
}

// E20
// Molde B (buscarSinStock, E12) con un parámetro.
// Cambia: la condición (precio menor al pedido).
// Consigna: 700 -> 2 (Sprite $650; Coca y Agua cuestan más)
long buscarPrecioMenorA(FILE *arch, float precioMaximo)
{
    Producto prod;
    size_t leidos;
    long posicion = 0;
    long encontrado = NO_ENCONTRADO;

    rewind(arch);
    leidos = fread(&prod, sizeof(Producto), 1, arch);
    while (leidos == 1 && encontrado == NO_ENCONTRADO)
    {
        if (prod.activo && prod.precio < precioMaximo)
            encontrado = posicion;
        else
        {
            posicion++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
    }
    return encontrado;
}

void opcionBuscarPrecioMenorA(FILE *arch)
{
    float precio;
    Producto prod;
    long posicion;

    printf("\n\tBUSCAR EL PRIMERO CON PRECIO MENOR A...\n");
    linea(ANCHO_LINEA, '-');
    leerFlotante("Precio: ", &precio);
    posicion = buscarPrecioMenorA(arch, precio);

    if (posicion == NO_ENCONTRADO)
        printf("No hay productos vigentes con precio menor a $%.2f.\n", precio);
    else if (leerRegistro(arch, posicion, &prod))
    {
        encabezadoListado();
        mostrarProducto(prod, posicion);
    }
}

// ============================== MOLDE C: MODIFICAR UNO ==============================
// leerRegistro -> cambiar el campo en memoria -> escribirRegistro (misma posición).
// La OPCIÓN busca con buscarPorCodigo y le pasa la POSICIÓN a la función.

// E21
// Molde C (TODO 1). Cambia: el precio nuevo se calcula a partir del viejo.
// Consigna: Coca $1200 con 10% -> $1080
int aplicarDescuento(FILE *arch, long posicion, float porcentaje)
{
    Producto prod;
    int modificado = 0;

    if (leerRegistro(arch, posicion, &prod))
    {
        prod.precio = prod.precio * (1 - porcentaje / 100); // porcentaje es float: no hay división entera
        modificado = escribirRegistro(arch, posicion, prod);
    }
    return modificado;
}

// Molde: opcionPrecio
void opcionDescuento(FILE *arch)
{
    Producto prod;
    long posicion;
    float porcentaje;

    printf("\n\tAPLICAR DESCUENTO\n");
    linea(ANCHO_LINEA, '-');
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (leerRegistro(arch, posicion, &prod)) // para mostrar el precio actual
    {
        printf("%s - precio actual: $%.2f\n", prod.descripcion, prod.precio);
        leerFlotante("Porcentaje de descuento: ", &porcentaje);
        while (porcentaje <= 0 || porcentaje >= 100)
        {
            printf("El descuento tiene que estar entre 0 y 100 (sin incluirlos).\n");
            leerFlotante("Porcentaje de descuento: ", &porcentaje);
        }

        if (aplicarDescuento(arch, posicion, porcentaje))
            printf("Precio actualizado   ($%.2f -> $%.2f)\n",
                   prod.precio, prod.precio * (1 - porcentaje / 100)); // prod sigue con el viejo
        else
            printf("No se pudo aplicar el descuento.\n");
    }
}

// E22
// Molde C (TODO 1). Cambia: el campo (stock en vez de precio).
// Diferencia con actualizarStock (opción 5): aquella SUMA una cantidad; esta PISA el valor.
// Consigna: 103 Sprite -> stock 0 (sirve para probar buscarSinStock y darDeBajaSinStock)
int modificarStock(FILE *arch, long posicion, int nuevoStock)
{
    Producto prod;
    int modificado = 0;

    if (leerRegistro(arch, posicion, &prod))
    {
        prod.stock = nuevoStock;
        modificado = escribirRegistro(arch, posicion, prod);
    }
    return modificado;
}

void opcionModificarStock(FILE *arch)
{
    Producto prod;
    long posicion;
    int nuevoStock;

    printf("\n\tMODIFICAR STOCK (VALOR NUEVO)\n");
    linea(ANCHO_LINEA, '-');
    posicion = buscarPorCodigo(arch, leerEntero("Código: "));

    if (posicion == NO_ENCONTRADO)
        printf("No existe un producto vigente con ese código.\n");
    else if (leerRegistro(arch, posicion, &prod))
    {
        printf("%s - stock actual: %d\n", prod.descripcion, prod.stock);
        nuevoStock = pedirEnteroRango("Nuevo stock: ", 0, STOCK_MAX);

        if (modificarStock(arch, posicion, nuevoStock))
            printf("Stock actualizado   (%d -> %d)\n", prod.stock, nuevoStock);
        else
            printf("No se pudo modificar el stock.\n");
    }
}

// ======================= MOLDE C': MODIFICAR TODOS LOS QUE CUMPLEN =======================
// for de 0 a contarRegistros con leerRegistro + if + escribirRegistro. Devuelve cuántos cambió.

// E23
// Molde C' (aumentarPrecio, E6).
// Cambia: la condición (vigente Y stock bajo) y el campo (stock += cantidad).
// Consigna: límite 10, cantidad 20 -> Sprite 28, Pomelo 25; devuelve 2
long reponerStock(FILE *arch, int limite, int cantidad)
{
    Producto prod;
    long total = contarRegistros(arch); // cuántos registros hay (incluye los de baja)
    long repuestos = 0;
    long pos;

    for (pos = 0; pos < total; pos++) // < y no <=: las posiciones van de 0 a total - 1
    {
        if (leerRegistro(arch, pos, &prod) && prod.activo && prod.stock < limite)
        {
            prod.stock = prod.stock + cantidad;
            if (escribirRegistro(arch, pos, prod)) // solo escribo los que cambié
                repuestos++;
        }
    }
    return repuestos;
}

void opcionReponerStock(FILE *arch)
{
    int limite, cantidad;
    long repuestos;

    printf("\n\tREPONER STOCK BAJO\n");
    linea(ANCHO_LINEA, '-');
    limite = pedirEnteroRango("Reponer los que tengan stock menor a: ", 1, STOCK_MAX);
    cantidad = pedirEnteroRango("Unidades a sumar a cada uno: ", 1, STOCK_MAX);
    repuestos = reponerStock(arch, limite, cantidad);

    if (repuestos == 0)
        printf("No había productos vigentes con stock menor a %d.\n", limite);
    else
        printf("Se repuso stock a %ld productos.\n", repuestos);
}

// E24
// Molde C' (E6). Cambia: la condición (vigente con stock 0) y el campo (activo = DADO_DE_BAJA).
// Es como llamar a darDeBaja por cada uno, pero recorriendo todo el archivo.
// Consigna: 0 (todos tienen stock). Para probar: dejar uno en 0 con la opción 33.
long darDeBajaSinStock(FILE *arch)
{
    Producto prod;
    long total = contarRegistros(arch);
    long dadosDeBaja = 0;
    long pos;

    for (pos = 0; pos < total; pos++)
    {
        if (leerRegistro(arch, pos, &prod) && prod.activo && prod.stock == 0)
        {
            prod.activo = DADO_DE_BAJA;
            if (escribirRegistro(arch, pos, prod))
                dadosDeBaja++;
        }
    }
    return dadosDeBaja;
}

void opcionBajaSinStock(FILE *arch)
{
    long dadosDeBaja;

    printf("\n\tDAR DE BAJA A LOS QUE NO TIENEN STOCK\n");
    linea(ANCHO_LINEA, '-');
    dadosDeBaja = darDeBajaSinStock(arch);

    if (dadosDeBaja == 0)
        printf("No había productos vigentes sin stock.\n");
    else
        printf("Se dieron de baja %ld productos sin stock.\n", dadosDeBaja);
}

// ============================== MOLDE D: EXPORTAR A TEXTO ==============================
// fopen "w" -> si != NULL: exportados = 0, rewind, recorrer con fprintf, fclose.
// Devuelve cuántos exportó, o ERROR_ARCHIVO si no pudo crear el txt.

// E25
// Molde D (TODO 3 / E7). Cambia: sin condición de stock (todos los vigentes),
// línea de títulos UNA vez antes del while, y se agrega el precio.
// Consigna: títulos + 4 líneas, ej. "103;Sprite;650.00;8"
long exportarVigentes(FILE *arch, const char *nombreTxt)
{
    FILE *txt;
    Producto prod;
    size_t leidos;
    long exportados = ERROR_ARCHIVO; // queda así si el fopen falla

    txt = fopen(nombreTxt, "w"); // "w": lo crea o lo vacía (con "a" se duplicaría)
    if (txt != NULL)
    {
        exportados = 0; // recién acá: el archivo se pudo crear
        fprintf(txt, "codigo;descripcion;precio;stock\n");

        rewind(arch);
        leidos = fread(&prod, sizeof(Producto), 1, arch);
        while (leidos == 1)
        {
            if (prod.activo)
            {
                fprintf(txt, "%d;%s;%.2f;%d\n", prod.codigo, prod.descripcion,
                        prod.precio, prod.stock);
                exportados++;
            }
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
        fclose(txt);
    }
    return exportados;
}

void opcionExportarVigentes(FILE *arch)
{
    long exportados;

    printf("\n\tEXPORTAR VIGENTES\n");
    linea(ANCHO_LINEA, '-');
    exportados = exportarVigentes(arch, "vigentes.txt");

    if (exportados == ERROR_ARCHIVO)
        printf("No se pudo crear vigentes.txt\n");
    else
        printf("Se exportaron %ld productos a vigentes.txt\n", exportados);
}

// E26
// Molde D (TODO 3). Cambia: la condición (los dados de baja: !prod.activo).
// Consigna: sin bajas -> 0; con 103 de baja -> 1 ("103;Sprite;8")
long exportarDadosDeBaja(FILE *arch, const char *nombreTxt)
{
    FILE *txt;
    Producto prod;
    size_t leidos;
    long exportados = ERROR_ARCHIVO;

    txt = fopen(nombreTxt, "w");
    if (txt != NULL)
    {
        exportados = 0;
        rewind(arch);
        leidos = fread(&prod, sizeof(Producto), 1, arch);
        while (leidos == 1)
        {
            if (!prod.activo) // == DADO_DE_BAJA
            {
                fprintf(txt, "%d;%s;%d\n", prod.codigo, prod.descripcion, prod.stock);
                exportados++;
            }
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
        fclose(txt);
    }
    return exportados;
}

void opcionExportarBajas(FILE *arch)
{
    long exportados;

    printf("\n\tEXPORTAR DADOS DE BAJA\n");
    linea(ANCHO_LINEA, '-');
    exportados = exportarDadosDeBaja(arch, "bajas.txt");

    if (exportados == ERROR_ARCHIVO)
        printf("No se pudo crear bajas.txt\n");
    else
        printf("Se exportaron %ld productos dados de baja a bajas.txt\n", exportados);
}

// ============================== BINARIO A BINARIO ==============================

// E27
// Sale de compactarArchivo: copia los vigentes a OTRO .dat, pero sin remove/rename,
// así que productos.dat queda igual.
// Diferencias con el molde D: "wb" (binario) en vez de "w", y fwrite en vez de fprintf.
// Consigna: 4 copiados (con 103 de baja -> 3)
long hacerBackup(FILE *arch, const char *nombreBackup)
{
    FILE *backup;
    Producto prod;
    size_t leidos;
    long copiados = ERROR_ARCHIVO;

    backup = fopen(nombreBackup, "wb"); // "wb": binario, lo crea o lo vacía
    if (backup != NULL)
    {
        copiados = 0;
        rewind(arch);
        leidos = fread(&prod, sizeof(Producto), 1, arch);
        while (leidos == 1)
        {
            // fwrite con &prod: igual que escribirRegistro, pide la dirección
            if (prod.activo && fwrite(&prod, sizeof(Producto), 1, backup) == 1)
                copiados++;
            leidos = fread(&prod, sizeof(Producto), 1, arch);
        }
        fclose(backup);
    }
    return copiados;
}

void opcionBackup(FILE *arch)
{
    long copiados;

    printf("\n\tBACKUP DE VIGENTES\n");
    linea(ANCHO_LINEA, '-');
    copiados = hacerBackup(arch, "backup.dat");

    if (copiados == ERROR_ARCHIVO)
        printf("No se pudo crear backup.dat\n");
    else
        printf("Se copiaron %ld productos vigentes a backup.dat\n", copiados);
}