/******************************************************************************
  extra.c - Defensa del TP Cinefilia (06/11/2026)

  COMO METERLO - RAPIDO (este archivo entero, probado con el TP)
    1. Copiar extra.c a la carpeta del TP y en Code::Blocks:
       Project > Add files... > extra.c.
    2. El prototipo de la funcion pedida (esta en PROTOTIPOS, mas abajo)
       al .h de su modulo (socio.h, titulo.h o alquiler.h), antes del #endif.
    3. main.c: #define MENU_X 'X' (letra libre: no 1-9, A, G, S),
       la letra y el texto en OPCIONES en la MISMA posicion, y el case.
    4. Rebuild y probar tambien las opciones 1, 4, 8 y 9.

  COMO METERLO - PROLIJO (solo lo que se usa)
    La funcion y lo que dice "necesita" al .c de la columna "va en", sus
    prototipos al .h del modulo, y ordenar() a util.c / util.h si ordena.
    Despues, los pasos 3 y 4.

  Si dan mascara de printf, usarla en vez de socio_mostrar/titulo_mostrar.

  INDICE                                        va en        necesita
  S1  morosos (+90 dias), por fecha             socio.c      listar_socios_filtrados, filtro_moroso, compara_ultima_cuota
  S2  sin cuota al dia, por apellido            socio.c      listar_socios_filtrados, filtro_sin_cuota_al_dia, compara_apyn
  S3  socios de un plan (por teclado)           socio.c      juntar_socios, mostrar_socios, filtro_plan
  S4  menores con tutor y edad                  socio.c      juntar_socios, filtro_categoria, compara_edad
  S5  N anios o mas de afiliacion               socio.c      listar_socios_filtrados, filtro_afiliado_antes_de, compara_afiliacion
  S6  cantidad de socios por plan               socio.c      -
  S7  buscar socio por DNI                      socio.c      -
  S8  exportar morosos a .txt                   socio.c      juntar_socios, filtro_moroso, compara_ultima_cuota
  S9  reactivar socio dado de baja              socio.c      -
  S10 registrar pago de cuota                   socio.c      -
  T1  titulos con stock menor que N             titulo.c     -
  T2  titulos de un genero, por nombre          titulo.c     compara_titulo_nombre
  T3  baja de titulo                            titulo.c     titulo_pedir_y_leer
  T4  reponer stock                             titulo.c     titulo_pedir_y_leer
  T5  stock por genero y total                  titulo.c     -
  T6  titulos con stock 0, por 2 campos          titulo.c     ordenar, compara_genero_titulo (cambiar el cmp si piden otro orden)
  M1  genero mas alquilado                      alquiler.c   -          (case: ...(matriz_consumo);)
  M2  plan que mas consume                      alquiler.c   -
  M3  porcentaje por genero                     alquiler.c   -
  M4  tablero traspuesto                        alquiler.c   -
  X1  alquilar solo con cuota al dia            alquiler.c   es un if dentro de alquilar_ALU (ver abajo)
  X2  devolucion de titulo (stock + 1)          alquiler.c   titulo_pedir_y_leer
  listar_socios_filtrados usa juntar_socios y mostrar_socios: copiar las tres.

  Compila junto al TP (todos los .c menos main.c) sin warnings con -Wall.
******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "socio.h"
#include "titulo.h"
#include "alquiler.h"
#include "cadena.h"
#include "util.h"
#include "config.h"

/*============================================================================*/
/*  PROTOTIPOS (el del pedido va tambien al .h del modulo, para main.c)        */
/*============================================================================*/

#define DIAS_MOROSO 90

/* Piezas comunes */
void ordenar(void *vec, int cant, size_t tam, int (*cmp)(const void *, const void *));
t_socio *juntar_socios(const t_indice *indice, const char *path,
                       int (*filtro)(const t_socio *, const void *), const void *dato, int *cant);
void mostrar_socios(const t_socio *vec, int cant, const char *titulo);
int  listar_socios_filtrados(const t_indice *indice, const char *path,
                             int (*filtro)(const t_socio *, const void *), const void *dato,
                             int (*cmp)(const void *, const void *), const char *titulo);
int  compara_ultima_cuota(const void *a, const void *b);
int  compara_apyn(const void *a, const void *b);
int  compara_edad(const void *a, const void *b);
int  compara_afiliacion(const void *a, const void *b);
int  compara_titulo_nombre(const void *a, const void *b);
int  compara_genero_titulo(const void *a, const void *b);
int  compara_titulo_id(const void *a, const void *b);
int  filtro_moroso(const t_socio *s, const void *dato);
int  filtro_sin_cuota_al_dia(const t_socio *s, const void *dato);
int  filtro_plan(const t_socio *s, const void *dato);
int  filtro_categoria(const t_socio *s, const void *dato);
int  filtro_afiliado_antes_de(const t_socio *s, const void *dato);
int  titulo_pedir_y_leer(const t_indice *indice, const char *path, t_reg_indice *elem,
                         t_titulo *t, FILE **pf);

/* Socios */
int  socios_morosos(const t_indice *indice, const char *path, const t_fecha *fecha_proceso);      /* S1 */
int  socios_sin_cuota(const t_indice *indice, const char *path, const t_fecha *fecha_proceso);    /* S2 */
int  socios_por_plan(const t_indice *indice, const char *path);                                   /* S3 */
int  socios_menores(const t_indice *indice, const char *path, const t_fecha *fecha_proceso);      /* S4 */
int  socios_antiguedad(const t_indice *indice, const char *path, const t_fecha *fecha_proceso);   /* S5 */
int  socios_cantidad_por_plan(const t_indice *indice, const char *path);                          /* S6 */
int  socio_buscar(const t_indice *indice, const char *path);                                      /* S7 */
int  socios_exportar_morosos(const t_indice *indice, const char *path, const t_fecha *fecha_proceso,
                             const char *path_salida);                                            /* S8 */
int  socio_reactivar(t_indice *indice, const char *path);                                         /* S9 */
int  socio_pagar_cuota(const t_indice *indice, const char *path, const t_fecha *fecha_proceso);   /* S10 */

/* Titulos */
int  titulos_poco_stock(const t_indice *indice, const char *path);                                /* T1 */
int  titulos_por_genero(const t_indice *indice, const char *path);                                /* T2 */
int  titulo_baja(t_indice *indice, const char *path);                                             /* T3 */
int  titulo_reponer(const t_indice *indice, const char *path);                                    /* T4 */
int  titulos_stock_por_genero(const t_indice *indice, const char *path);                          /* T5 */
int  titulos_sin_stock(const t_indice *indice, const char *path);                                 /* T6 */

/* Tablero y alquiler */
void tablero_genero_mas_alquilado(t_matriz_consumo m);                                            /* M1 */
void tablero_plan_que_mas_consume(t_matriz_consumo m);                                            /* M2 */
void tablero_porcentajes(t_matriz_consumo m);                                                     /* M3 */
void tablero_traspuesto(t_matriz_consumo m);                                                      /* M4 */
int  titulo_devolver(const t_indice *indice, const char *path);                                   /* X2 */


/*============================================================================*/
/*  PIEZAS COMUNES                                                            */
/*============================================================================*/

/* Pieza C - burbujeo generico con la firma de qsort (el de la clase del 08/05).
   Va en util.c. */
void ordenar(void *vec, int cant, size_t tam, int (*cmp)(const void *, const void *))
{
    char *base = (char *)vec;
    char *aux;
    int i, j;

    aux = (char *)malloc(tam);
    if(!aux)
        return;
    for(i = 0; i < cant - 1; i++)
        for(j = 0; j < cant - 1 - i; j++)
            if(cmp(base + j * tam, base + (j + 1) * tam) > 0)
            {
                memcpy(aux, base + j * tam, tam);
                memcpy(base + j * tam, base + (j + 1) * tam, tam);
                memcpy(base + (j + 1) * tam, aux, tam);
            }
    free(aux);
}

/* Piezas A + D - recorre el indice (ordenado por DNI, solo activos), lee cada
   socio y junta en un vector dinamico los que cumplen el filtro.
   filtro recibe el socio y un dato extra (fecha, plan, numero...).
   Devuelve el vector (lo libera quien llama) o NULL si no hay socios o falla;
   en *cant deja cuantos junto. */
t_socio *juntar_socios(const t_indice *indice, const char *path,
                       int (*filtro)(const t_socio *, const void *), const void *dato, int *cant)
{
    const t_reg_indice *elem = (const t_reg_indice *)indice->vindice;
    const t_reg_indice *fin = elem + indice->cantidad_elementos_actual;
    t_socio *vec, s;
    FILE *pf;

    *cant = 0;
    if(indice_vacio_ALU(indice) == OK)       /* sin socios: no se pide malloc(0) */
        return NULL;
    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return NULL;
    }
    vec = (t_socio *)malloc(indice->cantidad_elementos_actual * sizeof(t_socio));
    if(!vec)
    {
        fclose(pf);
        return NULL;
    }
    for(; elem < fin; elem++)
    {
        if(socio_leer_ALU(pf, elem->nro_reg, &s) == OK && filtro(&s, dato))
        {
            vec[*cant] = s;
            (*cant)++;
        }
    }
    fclose(pf);
    return vec;
}

/* Muestra el vector con el formato del TP y el total. */
void mostrar_socios(const t_socio *vec, int cant, const char *titulo)
{
    int i;

    printf("\n%s\n", titulo);
    socios_encabezado();
    for(i = 0; i < cant; i++)
        socio_mostrar(&vec[i]);
    printf("\nTotal: %d\n", cant);
}

/* Los cmp (Pieza C). Descendente: invertir los argumentos. */
int compara_ultima_cuota(const void *a, const void *b)
{
    return compara_fechas(&((const t_socio *)a)->fecha_ultima_cuota,
                          &((const t_socio *)b)->fecha_ultima_cuota);
}

int compara_apyn(const void *a, const void *b)
{
    return strcmp(((const t_socio *)a)->apellidos_nombres, ((const t_socio *)b)->apellidos_nombres);
}

/* Por edad, del mas chico al mas grande: nacimiento descendente. */
int compara_edad(const void *a, const void *b)
{
    return compara_fechas(&((const t_socio *)b)->fecha_nacimiento,
                          &((const t_socio *)a)->fecha_nacimiento);
}

int compara_afiliacion(const void *a, const void *b)
{
    return compara_fechas(&((const t_socio *)a)->fecha_afiliacion,
                          &((const t_socio *)b)->fecha_afiliacion);
}

int compara_titulo_nombre(const void *a, const void *b)
{
    return strcmp(((const t_titulo *)a)->titulo, ((const t_titulo *)b)->titulo);
}

/* Los filtros: devuelven 1 si el socio entra en el listado. */
int filtro_moroso(const t_socio *s, const void *dato)
{
    return diferencia_dias((const t_fecha *)dato, &s->fecha_ultima_cuota) > DIAS_MOROSO;
}

int filtro_sin_cuota_al_dia(const t_socio *s, const void *dato)
{
    return !cuota_al_dia_ALU(&s->fecha_ultima_cuota, (const t_fecha *)dato);
}

int filtro_plan(const t_socio *s, const void *dato)
{
    return strcmp(s->plan, (const char *)dato) == 0;
}

/* dato: la categoria buscada (CAT_MENOR o CAT_ADULTO). */
int filtro_categoria(const t_socio *s, const void *dato)
{
    return strcmp(s->categoria, (const char *)dato) == 0;
}

/* dato: fecha de proceso con los anios restados (ver socios_antiguedad). */
int filtro_afiliado_antes_de(const t_socio *s, const void *dato)
{
    return compara_fechas(&s->fecha_afiliacion, (const t_fecha *)dato) <= 0;
}

/* Lo comun de S1, S2, S4 y S5: juntar, ordenar, mostrar y liberar. */
int listar_socios_filtrados(const t_indice *indice, const char *path,
                            int (*filtro)(const t_socio *, const void *), const void *dato,
                            int (*cmp)(const void *, const void *), const char *titulo)
{
    t_socio *vec;
    int cant;

    if(indice_vacio_ALU(indice) == OK)
    {
        printf("No hay socios activos.\n");
        return OK;
    }
    vec = juntar_socios(indice, path, filtro, dato, &cant);
    if(!vec)
        return ERROR;
    ordenar(vec, cant, sizeof(t_socio), cmp);
    mostrar_socios(vec, cant, titulo);
    free(vec);
    return OK;
}

/*============================================================================*/
/*  SOCIOS (socio.c)                                                          */
/*============================================================================*/

/* S1 ★★★ Morosos: ultima cuota de MAS de 90 dias, del mas antiguo al mas nuevo.
   «supera los 90 dias» => >  ;  «90 o mas» => >=
   main: socios_morosos(&ind_socios, ARCH_SOCIOS_BIN, &fecha_proceso); */
int socios_morosos(const t_indice *indice, const char *path, const t_fecha *fecha_proceso)
{
    return listar_socios_filtrados(indice, path, filtro_moroso, fecha_proceso,
                                   compara_ultima_cuota, "SOCIOS MOROSOS");
}

/* S2 ★★★ Socios sin la cuota al dia (Anexo A.4), por apellido.
   main: socios_sin_cuota(&ind_socios, ARCH_SOCIOS_BIN, &fecha_proceso); */
int socios_sin_cuota(const t_indice *indice, const char *path, const t_fecha *fecha_proceso)
{
    return listar_socios_filtrados(indice, path, filtro_sin_cuota_al_dia, fecha_proceso,
                                   compara_apyn, "SOCIOS SIN LA CUOTA AL DIA");
}

/* S3 ★★★ Socios de un plan pedido por teclado (queda por DNI, el orden del indice).
   main: socios_por_plan(&ind_socios, ARCH_SOCIOS_BIN); */
int socios_por_plan(const t_indice *indice, const char *path)
{
    char plan[TAM_CAMPO_TECLADO];
    t_socio *vec;
    int cant;

    printf("Plan (BASIC/PREMIUM/VIP/FAMILY): ");
    leer_linea(plan, TAM_CAMPO_TECLADO);
    if(plan_indice(plan) == NO_EXISTE)
    {
        printf("Plan inexistente.\n");
        return ERROR;
    }
    if(indice_vacio_ALU(indice) == OK)
    {
        printf("No hay socios activos.\n");
        return OK;
    }
    vec = juntar_socios(indice, path, filtro_plan, plan, &cant);
    if(!vec)
        return ERROR;
    mostrar_socios(vec, cant, "SOCIOS DEL PLAN");
    free(vec);
    return OK;
}

/* S4 ★★ Menores con su tutor, del mas chico al mas grande, con la edad.
   main: socios_menores(&ind_socios, ARCH_SOCIOS_BIN, &fecha_proceso); */
int socios_menores(const t_indice *indice, const char *path, const t_fecha *fecha_proceso)
{
    t_socio *vec;
    int cant, i;

    if(indice_vacio_ALU(indice) == OK)
    {
        printf("No hay socios activos.\n");
        return OK;
    }
    vec = juntar_socios(indice, path, filtro_categoria, CAT_MENOR, &cant);
    if(!vec)
        return ERROR;
    ordenar(vec, cant, sizeof(t_socio), compara_edad);
    printf("\nMENORES Y SU TUTOR\n%-9s %-30s %4s %s\n", "DNI", "APELLIDOS Y NOMBRES", "EDAD", "EMAIL TUTOR");
    for(i = 0; i < cant; i++)
        printf("%-9ld %-30s %4d %s\n", vec[i].dni, vec[i].apellidos_nombres,
               edad(&vec[i].fecha_nacimiento, fecha_proceso), vec[i].email_tutor);
    printf("\nTotal: %d\n", cant);
    free(vec);
    return OK;
}

/* S5 ★★ Socios con N anios o mas de afiliacion, del mas antiguo al mas nuevo.
   Truco: restar N anios a la fecha de proceso y quedarse con los afiliados
   hasta esa fecha (suma_anios con N negativo).
   main: socios_antiguedad(&ind_socios, ARCH_SOCIOS_BIN, &fecha_proceso); */
int socios_antiguedad(const t_indice *indice, const char *path, const t_fecha *fecha_proceso)
{
    t_fecha limite = *fecha_proceso;
    long anios;

    printf("Anios minimos de afiliacion: ");
    if(!leer_numero(&anios) || anios < 0)
    {
        printf("Numero invalido.\n");
        return ERROR;
    }
    suma_anios(&limite, -(int)anios);
    return listar_socios_filtrados(indice, path, filtro_afiliado_antes_de, &limite,
                                   compara_afiliacion, "SOCIOS POR ANTIGUEDAD");
}

/* S6 ★★ Cantidad de socios por plan (Piezas A + F: un contador por posicion).
   main: socios_cantidad_por_plan(&ind_socios, ARCH_SOCIOS_BIN); */
int socios_cantidad_por_plan(const t_indice *indice, const char *path)
{
    const t_reg_indice *elem = (const t_reg_indice *)indice->vindice;
    const t_reg_indice *fin = elem + indice->cantidad_elementos_actual;
    int cant[CANT_PLANES] = {0};
    t_socio s;
    FILE *pf;
    int i, pos;

    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    for(; elem < fin; elem++)
    {
        if(socio_leer_ALU(pf, elem->nro_reg, &s) == OK)
        {
            pos = plan_indice(s.plan);
            if(pos != NO_EXISTE)
                cant[pos]++;
        }
    }
    fclose(pf);
    printf("\nSOCIOS POR PLAN\n");
    for(i = 0; i < CANT_PLANES; i++)
        printf("%-10s %d\n", PLANES[i], cant[i]);
    return OK;
}

/* S7 ★★ Buscar un socio por DNI y mostrarlo (Pieza E sin escribir).
   main: socio_buscar(&ind_socios, ARCH_SOCIOS_BIN); */
int socio_buscar(const t_indice *indice, const char *path)
{
    t_reg_indice elem;
    t_socio s;
    FILE *pf;

    printf("DNI a buscar: ");
    if(!leer_numero(&elem.id))
    {
        printf("DNI invalido.\n");
        return ERROR;
    }
    if(indice_buscar_ALU(indice, &elem, sizeof(t_reg_indice), compara_reg_indice_ALU) == NO_EXISTE)
    {
        printf("El socio no existe o esta dado de baja.\n");
        return ERROR;
    }
    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    if(socio_leer_ALU(pf, elem.nro_reg, &s) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    fclose(pf);
    socios_encabezado();
    socio_mostrar(&s);
    return OK;
}

/* S8 ★★ Exportar los morosos a un archivo de texto de ancho fijo.
   main: socios_exportar_morosos(&ind_socios, ARCH_SOCIOS_BIN, &fecha_proceso, DIR_ARCHIVOS "morosos.txt"); */
int socios_exportar_morosos(const t_indice *indice, const char *path, const t_fecha *fecha_proceso,
                            const char *path_salida)
{
    t_socio *vec;
    FILE *ps;
    int cant, i;

    if(indice_vacio_ALU(indice) == OK)
    {
        printf("No hay socios activos.\n");
        return OK;
    }
    vec = juntar_socios(indice, path, filtro_moroso, fecha_proceso, &cant);
    if(!vec)
        return ERROR;
    ordenar(vec, cant, sizeof(t_socio), compara_ultima_cuota);
    ps = fopen(path_salida, "wt");
    if(!ps)
    {
        printf("No se pudo crear %s.\n", path_salida);
        free(vec);
        return ERROR;
    }
    for(i = 0; i < cant; i++)
        fprintf(ps, "%-10ld%-30.30s%02d/%02d/%04d\n", vec[i].dni, vec[i].apellidos_nombres,
                vec[i].fecha_ultima_cuota.dia, vec[i].fecha_ultima_cuota.mes,
                vec[i].fecha_ultima_cuota.anio);
    fclose(ps);
    free(vec);
    printf("Exportados %d socios a %s\n", cant, path_salida);
    return OK;
}

/* S9 ★ Reactivar un socio dado de baja. No esta en el indice: hay que
   recorrer el archivo secuencialmente buscando el DNI con estado 'B'.
   main: socio_reactivar(&ind_socios, ARCH_SOCIOS_BIN); */
int socio_reactivar(t_indice *indice, const char *path)
{
    t_reg_indice elem;
    t_socio s;
    FILE *pf;
    unsigned nro = 0;
    int encontrado = 0;

    printf("DNI a reactivar: ");
    if(!leer_numero(&elem.id))
    {
        printf("DNI invalido.\n");
        return ERROR;
    }
    if(indice_buscar_ALU(indice, &elem, sizeof(t_reg_indice), compara_reg_indice_ALU) != NO_EXISTE)
    {
        printf("El socio ya esta activo.\n");
        return ERROR;
    }
    pf = fopen(path, "r+b");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    while(!encontrado && socio_leer_ALU(pf, nro, &s) == OK)
    {
        if(s.dni == elem.id && s.estado == ESTADO_BAJA)
        {
            encontrado = 1;
        }
        else
        {
            nro++;
        }
    }
    if(!encontrado)
    {
        printf("No hay un socio dado de baja con ese DNI.\n");
        fclose(pf);
        return ERROR;
    }
    elem.nro_reg = nro;
    if(indice_insertar_ALU(indice, &elem, sizeof(t_reg_indice), compara_reg_indice_ALU) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    s.estado = ESTADO_ACTIVO;
    if(socio_escribir_ALU(pf, nro, &s) != OK)
    {
        indice_eliminar_ALU(indice, &elem, sizeof(t_reg_indice), compara_reg_indice_ALU);
        fclose(pf);
        return ERROR;
    }
    fclose(pf);
    printf("Socio reactivado.\n");
    return OK;
}

/* S10 ★ Registrar el pago de la cuota: la ultima cuota pasa a ser la fecha de proceso.
   main: socio_pagar_cuota(&ind_socios, ARCH_SOCIOS_BIN, &fecha_proceso); */
int socio_pagar_cuota(const t_indice *indice, const char *path, const t_fecha *fecha_proceso)
{
    t_reg_indice elem;
    t_socio s;
    FILE *pf;

    printf("DNI del socio que paga: ");
    if(!leer_numero(&elem.id))
    {
        printf("DNI invalido.\n");
        return ERROR;
    }
    if(indice_buscar_ALU(indice, &elem, sizeof(t_reg_indice), compara_reg_indice_ALU) == NO_EXISTE)
    {
        printf("El socio no existe o esta dado de baja.\n");
        return ERROR;
    }
    pf = fopen(path, "r+b");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    if(socio_leer_ALU(pf, elem.nro_reg, &s) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    s.fecha_ultima_cuota = *fecha_proceso;
    if(socio_escribir_ALU(pf, elem.nro_reg, &s) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    fclose(pf);
    printf("Cuota registrada.\n");
    return OK;
}

/*============================================================================*/
/*  TITULOS (titulo.c)                                                        */
/*============================================================================*/

/* T1 ★★★ Titulos con stock menor que N (N = 1: sin stock).
   main: titulos_poco_stock(&ind_titulos, ARCH_TITULOS_BIN); */
int titulos_poco_stock(const t_indice *indice, const char *path)
{
    const t_reg_indice *elem = (const t_reg_indice *)indice->vindice;
    const t_reg_indice *fin = elem + indice->cantidad_elementos_actual;
    t_titulo t;
    FILE *pf;
    long minimo;
    int cant = 0;

    printf("Listar los titulos con stock menor que: ");
    if(!leer_numero(&minimo))
    {
        printf("Numero invalido.\n");
        return ERROR;
    }
    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    for(; elem < fin; elem++)
    {
        if(titulo_leer(pf, elem->nro_reg, &t) == OK && t.stock < minimo)
        {
            titulo_mostrar(&t);
            cant++;
        }
    }
    fclose(pf);
    printf("\nTotal: %d\n", cant);
    return OK;
}

/* T2 ★★ Titulos de un genero pedido por teclado, ordenados por titulo.
   main: titulos_por_genero(&ind_titulos, ARCH_TITULOS_BIN); */
int titulos_por_genero(const t_indice *indice, const char *path)
{
    const t_reg_indice *elem = (const t_reg_indice *)indice->vindice;
    const t_reg_indice *fin = elem + indice->cantidad_elementos_actual;
    char genero[TAM_CAMPO_TECLADO];
    t_titulo *vec, t;
    FILE *pf;
    int cant = 0, i;

    printf("Genero: ");
    leer_linea(genero, TAM_CAMPO_TECLADO);
    if(genero_indice(genero) == NO_EXISTE)
    {
        printf("Genero inexistente.\n");
        return ERROR;
    }
    if(indice_vacio_ALU(indice) == OK)
    {
        printf("No hay titulos activos.\n");
        return OK;
    }
    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    vec = (t_titulo *)malloc(indice->cantidad_elementos_actual * sizeof(t_titulo));
    if(!vec)
    {
        fclose(pf);
        return ERROR;
    }
    for(; elem < fin; elem++)
    {
        if(titulo_leer(pf, elem->nro_reg, &t) == OK && strcmp(t.genero, genero) == 0)
        {
            vec[cant] = t;
            cant++;
        }
    }
    fclose(pf);
    ordenar(vec, cant, sizeof(t_titulo), compara_titulo_nombre);
    for(i = 0; i < cant; i++)
        titulo_mostrar(&vec[i]);
    printf("\nTotal: %d\n", cant);
    free(vec);
    return OK;
}

/* Pieza E para titulos: pide el ID, lo busca y lo lee. Lo usan T3, T4 y X2.
   Deja el archivo abierto en *pf (r+b) para escribir despues. */
int titulo_pedir_y_leer(const t_indice *indice, const char *path, t_reg_indice *elem,
                        t_titulo *t, FILE **pf)
{
    printf("ID del titulo: ");
    if(!leer_numero(&elem->id))
    {
        printf("ID invalido.\n");
        return ERROR;
    }
    if(indice_buscar_ALU(indice, elem, sizeof(t_reg_indice), compara_reg_indice_ALU) == NO_EXISTE)
    {
        printf("El titulo no existe o esta dado de baja.\n");
        return ERROR;
    }
    *pf = fopen(path, "r+b");
    if(!*pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    if(titulo_leer(*pf, elem->nro_reg, t) != OK)
    {
        fclose(*pf);
        return ERROR;
    }
    return OK;
}

/* T3 ★★ Baja logica de un titulo (como socio_baja_ALU).
   main: titulo_baja(&ind_titulos, ARCH_TITULOS_BIN); */
int titulo_baja(t_indice *indice, const char *path)
{
    t_reg_indice elem;
    t_titulo t;
    FILE *pf;

    if(titulo_pedir_y_leer(indice, path, &elem, &t, &pf) != OK)
        return ERROR;
    t.estado = ESTADO_BAJA;
    if(titulo_escribir(pf, elem.nro_reg, &t) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    fclose(pf);
    indice_eliminar_ALU(indice, &elem, sizeof(t_reg_indice), compara_reg_indice_ALU);
    printf("Titulo dado de baja.\n");
    return OK;
}

/* T4 ★★ Reponer stock: suma una cantidad mayor que 0.
   main: titulo_reponer(&ind_titulos, ARCH_TITULOS_BIN); */
int titulo_reponer(const t_indice *indice, const char *path)
{
    t_reg_indice elem;
    t_titulo t;
    FILE *pf;
    long cantidad;

    if(titulo_pedir_y_leer(indice, path, &elem, &t, &pf) != OK)
        return ERROR;
    printf("Cantidad a reponer: ");
    if(!leer_numero(&cantidad) || cantidad <= 0)
    {
        printf("Cantidad invalida.\n");
        fclose(pf);
        return ERROR;
    }
    t.stock += (int)cantidad;
    if(titulo_escribir(pf, elem.nro_reg, &t) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    fclose(pf);
    printf("Stock actual: %d\n", t.stock);
    return OK;
}

/* T5 ★ Stock total y por genero.
   main: titulos_stock_por_genero(&ind_titulos, ARCH_TITULOS_BIN); */
int titulos_stock_por_genero(const t_indice *indice, const char *path)
{
    const t_reg_indice *elem = (const t_reg_indice *)indice->vindice;
    const t_reg_indice *fin = elem + indice->cantidad_elementos_actual;
    int stock[CANT_GENEROS] = {0};
    int total = 0, i, pos;
    t_titulo t;
    FILE *pf;

    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    for(; elem < fin; elem++)
    {
        if(titulo_leer(pf, elem->nro_reg, &t) == OK)
        {
            pos = genero_indice(t.genero);
            if(pos != NO_EXISTE)
            {
                stock[pos] += t.stock;
                total += t.stock;
            }
        }
    }
    fclose(pf);
    printf("\nSTOCK POR GENERO\n");
    for(i = 0; i < CANT_GENEROS; i++)
        printf("%-16s %d\n", GENEROS[i], stock[i]);
    printf("%-16s %d\n", "TOTAL", total);
    return OK;
}

/* Ordenar por DOS campos: se compara el primero y, si empatan (da 0),
   se desempata con el segundo. Por genero y, dentro del genero, por titulo. */
int compara_genero_titulo(const void *a, const void *b)
{
    const t_titulo *t1 = (const t_titulo *)a;
    const t_titulo *t2 = (const t_titulo *)b;
    int comp = strcmp(t1->genero, t2->genero);

    if(comp == 0)
    {
        comp = strcmp(t1->titulo, t2->titulo);
    }
    return comp;
}

/* Otra combinacion posible: por titulo y, si empatan, por ID. */
int compara_titulo_id(const void *a, const void *b)
{
    const t_titulo *t1 = (const t_titulo *)a;
    const t_titulo *t2 = (const t_titulo *)b;
    int comp = strcmp(t1->titulo, t2->titulo);

    if(comp == 0)
    {
        comp = t1->id - t2->id;
    }
    return comp;
}

/* T6 ★★★ (lo tomaron el cuatrimestre pasado) Titulos con stock 0, ordenados
   por dos campos. Si piden otro orden, solo se cambia el cmp que va a ordenar.
   Descendente en un campo: invertir t1 y t2 en ESE strcmp.
   main: titulos_sin_stock(&ind_titulos, ARCH_TITULOS_BIN); */
int titulos_sin_stock(const t_indice *indice, const char *path)
{
    const t_reg_indice *elem = (const t_reg_indice *)indice->vindice;
    const t_reg_indice *fin = elem + indice->cantidad_elementos_actual;
    t_titulo *vec, t;
    FILE *pf;
    int cant = 0, i;

    if(indice_vacio_ALU(indice) == OK)
    {
        printf("No hay titulos activos.\n");
        return OK;
    }
    pf = fopen(path, "rb");
    if(!pf)
    {
        printf("No se pudo abrir %s.\n", path);
        return ERROR;
    }
    vec = (t_titulo *)malloc(indice->cantidad_elementos_actual * sizeof(t_titulo));
    if(!vec)
    {
        fclose(pf);
        return ERROR;
    }
    for(; elem < fin; elem++)
    {
        if(titulo_leer(pf, elem->nro_reg, &t) == OK && t.stock == 0)
        {
            vec[cant] = t;
            cant++;
        }
    }
    fclose(pf);
    ordenar(vec, cant, sizeof(t_titulo), compara_genero_titulo);
    printf("\nTITULOS SIN STOCK\n");
    for(i = 0; i < cant; i++)
    {
        titulo_mostrar(&vec[i]);
    }
    printf("\nTotal: %d\n", cant);
    free(vec);
    return OK;
}

/*============================================================================*/
/*  TABLERO - matriz de consumo m[plan][genero] (alquiler.c)                   */
/*  La matriz esta en memoria en main: se pasa matriz_consumo.                 */
/*============================================================================*/

/* M1 ★★★ El genero mas alquilado: suma por columna y se queda con el maximo.
   main: tablero_genero_mas_alquilado(matriz_consumo); */
void tablero_genero_mas_alquilado(t_matriz_consumo m)
{
    int i, j, suma, max = -1, pos_max = 0;

    for(j = 0; j < CANT_GENEROS; j++)
    {
        suma = 0;
        for(i = 0; i < CANT_PLANES; i++)
            suma += m[i][j];
        if(suma > max)
        {
            max = suma;
            pos_max = j;
        }
    }
    if(max == 0)
    {
        printf("No hubo alquileres.\n");
    }
    else
    {
        printf("Genero mas alquilado: %s (%d alquileres)\n", GENEROS[pos_max], max);
    }
}

/* M2 ★★ El plan que mas consume: lo mismo, por filas.
   main: tablero_plan_que_mas_consume(matriz_consumo); */
void tablero_plan_que_mas_consume(t_matriz_consumo m)
{
    int i, j, suma, max = -1, pos_max = 0;

    for(i = 0; i < CANT_PLANES; i++)
    {
        suma = 0;
        for(j = 0; j < CANT_GENEROS; j++)
            suma += m[i][j];
        if(suma > max)
        {
            max = suma;
            pos_max = i;
        }
    }
    if(max == 0)
    {
        printf("No hubo alquileres.\n");
    }
    else
    {
        printf("Plan que mas consume: %s (%d alquileres)\n", PLANES[pos_max], max);
    }
}

/* M3 ★★ Porcentaje de cada genero sobre el total (cuidado: division por cero).
   main: tablero_porcentajes(matriz_consumo); */
void tablero_porcentajes(t_matriz_consumo m)
{
    int i, j, total = 0, col;

    for(i = 0; i < CANT_PLANES; i++)
        for(j = 0; j < CANT_GENEROS; j++)
            total += m[i][j];
    if(total == 0)
    {
        printf("No hubo alquileres.\n");
        return;
    }
    printf("\nPORCENTAJE POR GENERO\n");
    for(j = 0; j < CANT_GENEROS; j++)
    {
        col = 0;
        for(i = 0; i < CANT_PLANES; i++)
            col += m[i][j];
        printf("%-16s %6.2f%%\n", GENEROS[j], 100.0 * col / total);
    }
}

/* M4 ★ Tablero traspuesto: generos como filas, planes como columnas.
   main: tablero_traspuesto(matriz_consumo); */
void tablero_traspuesto(t_matriz_consumo m)
{
    int i, j;

    printf("\n%-16s", "");
    for(i = 0; i < CANT_PLANES; i++)
        printf("%9s", PLANES[i]);
    printf("\n");
    for(j = 0; j < CANT_GENEROS; j++)
    {
        printf("%-16s", GENEROS[j]);
        for(i = 0; i < CANT_PLANES; i++)
            printf("%9d", m[i][j]);
        printf("\n");
    }
}

/*============================================================================*/
/*  ALQUILER (alquiler.c)                                                     */
/*============================================================================*/

/* X1 ★★ «El alquiler exige la cuota al dia»: no es una funcion nueva, es un
   if en alquilar_ALU, despues de leer el socio y ANTES de tocar el stock:

       if(!cuota_al_dia_ALU(&s.fecha_ultima_cuota, fecha_proceso))
       {
           printf("El socio no tiene la cuota al dia.\n");
           ... cerrar lo abierto ...
           return ERROR;
       }
*/

/* X2 ★★ Devolucion de un titulo: suma 1 al stock (sin tocar la matriz).
   main: titulo_devolver(&ind_titulos, ARCH_TITULOS_BIN); */
int titulo_devolver(const t_indice *indice, const char *path)
{
    t_reg_indice elem;
    t_titulo t;
    FILE *pf;

    if(titulo_pedir_y_leer(indice, path, &elem, &t, &pf) != OK)
        return ERROR;
    t.stock++;
    if(titulo_escribir(pf, elem.nro_reg, &t) != OK)
    {
        fclose(pf);
        return ERROR;
    }
    fclose(pf);
    printf("Devolucion registrada. Stock: %d\n", t.stock);
    return OK;
}
