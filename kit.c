/*******************************************************************************
  KIT DEL RECUPERATORIO DEL 1.er PARCIAL - Topicos de Programacion - 27/11/2026

  COMO SE USA
  - Busca el bloque con Ctrl+F y su etiqueta, por ejemplo [P1] o [S3].
  - Cada bloque arranca con tres partes:
        QUE HACE   lo que resuelve, en una linea
        COMO       la idea, explicada sin apuro
        ADAPTAR    exactamente que cambiar cuando lo pegas en el parcial
  - Copia el bloque entero (comentario incluido: no molesta y te guia).
  - Este archivo compila solo y se prueba solo: [Z] al final.

  RECETA DEL PARCIAL (en este orden)
   1. Abri el .cbp que te dan. Lee el enunciado DOS veces y el .h de punta a punta:
      ahi estan los tipos (struct), las constantes y los prototipos que NO se tocan.
   2. Corre el programa como viene (usa las _res): mira la salida esperada y
      abri los archivos que genera. Es tu respuesta correcta.
   3. Escribi tus funciones en el .c que dice "DEBE DESARROLLAR". Pega de aca.
   4. En main.c comenta las _res y descomenta las tuyas (y si el puntero a
      funcion apunta a una _res, cambialo por la tuya).
   5. Rebuild (Ctrl+F11): 0 warnings. Corre y compara con lo del paso 2.
   6. Proba con datos cortados o vacios: que no se cuelgue.
   7. Tus datos en la cabecera de main.c. Checklist del apunte.

  INDICE
   [M]  Macros: letras, blancos, mayuscula/minuscula, digitos
   [T]  Tipos de ejemplo (los del 1P y los de la practica de clubes)
   [A]  Archivos
        A1 abrir dos o tres archivos, cerrando los anteriores si uno falla
        A2 leer un registro de un binario
        A3 leer la proxima linea valida de un texto (con puntero a funcion)
        A4 trozar una linea de longitud variable (separador '|' o ';')
        A5 trozar una linea de longitud fija
        A6 escribir una linea de longitud variable
        A7 escribir una linea de longitud fija
        A8 reescribir en el lugar el registro que acabas de leer
   [P]  Apareo (merge): los dos archivos ordenados por la misma clave
        P1 actualizar un maestro con movimientos (el de DIMAX)
        P2 fusionar dos archivos: union, interseccion, resta y XOR (clubes)
        P3 variante: movimientos cuyo codigo no existe en el maestro
        P4 corte de control: un total por grupo en un archivo ordenado
   [V]  Vectores y memoria
        V1 bajar un archivo binario a un vector dinamico
        V2 quedarse con los N primeros, insertando en orden (el TOP 10)
        V3 ordenar cualquier vector con una funcion de comparacion
   [N]  Validar numeros: es entero, es importe
   [S]  Cadenas, sin string.h ni ctype.h
        S1 largo                S7  invertir en el lugar
        S2 copiar               S8  invertir cada palabra
        S3 comparar             S9  normalizar ("  pEREZ  juan" -> "Perez Juan")
        S4 concatenar           S10 contar palabras
        S5 buscar un caracter (primero y ultimo)
        S6 una cadena dentro de otra (strstr)
        S11 palindromo          S12 sacar un caracter de toda la cadena
        S13 toda la cadena a mayuscula o a minuscula
        S14 contar cuantas veces aparece una subcadena
        S15 copiar y comparar los primeros n (strncpy, strncmp)
        S16 normalizar a otra cadena (origen -> destino, como en el final)
        S17 son anagramas ("Roma" y "amor")
        S18 reemplazar una subcadena por otra, en una cadena destino
        S19 encriptar y desencriptar una linea con una clave (final 2C2025)
        S20 cifras: de caracter a numero, sumar cifras, validar una cuenta
   [X]  Matrices: diagonales, triangulos y traspuesta
   [Z]  Prueba del kit (no se copia)
*******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*==============================================================================
  [M] MACROS
  QUE HACE  reemplaza a isupper, toupper, isspace, etc. cuando dicen "sin
            funciones de biblioteca". Ghigo: "si me dicen no uses funciones de
            biblioteca, te revente": por eso conviene tenerlas escritas.
  COMO      una letra mayuscula esta entre 'A' y 'Z'. La distancia entre 'a' y
            'A' es la misma para todas las letras, asi que sumar o restar esa
            distancia pasa de una a la otra.
            Los parentesis alrededor de cada (c) son a proposito: si te pasan
            *p++ o x+1, la macro no se rompe.
  ADAPTAR   si el .h del parcial ya define alguna con el mismo nombre, no la
            copies (da warning de "redefined").
==============================================================================*/
#define ES_MAYUS(c)   ((c) >= 'A' && (c) <= 'Z')
#define ES_MINUS(c)   ((c) >= 'a' && (c) <= 'z')
#define ES_LETRA(c)   (ES_MAYUS(c) || ES_MINUS(c))
#define ES_DIGITO(c)  ((c) >= '0' && (c) <= '9')
#define ES_BLANCO(c)  ((c) == ' ' || (c) == '\t')
#define A_MAYUS(c)    (ES_MINUS(c) ? (c) - ('a' - 'A') : (c))
#define A_MINUS(c)    (ES_MAYUS(c) ? (c) + ('a' - 'A') : (c))

#define TODO_OK       0
#define ERR_ARCHIVO   1
#define LINEA_VALIDA  1
#define LINEA_INVAL   0
#define TAM_LINEA     100

/*==============================================================================
  [T] TIPOS DE EJEMPLO
  QUE HACE  son los struct del 1.er parcial (DIMAX) y de la practica de clubes,
            para que el kit compile y se pruebe.
  ADAPTAR   NO los copies al parcial: alla vienen en tipos.h. Lo que tenes que
            hacer es cambiar en el bloque que pegues los nombres de tipo y de
            campo por los del parcial (t_cliente -> t_alumno, saldo -> nota...).
==============================================================================*/
typedef struct
{
    char  cod_cliente[8];
    char  razon_social[31];
    float saldo;
    float limite;
} t_cliente;

typedef struct
{
    char  cod_cliente[8];
    char  tipo;
    float importe;
} t_movimiento;

typedef struct
{
    int  nro_socio;
    char apyn[51];
    int  antiguedad;
} t_socio;

#define TIPO_FACTURA 'F'
#define TIPO_PAGO    'P'
#define SEPARADOR    '|'

/* prototipos de todo el kit (en el parcial, los tuyos van arriba del .c) */
int   leer_cliente(FILE *arch, t_cliente *cli);
int   leer_movimiento(FILE *arch, t_movimiento *mov, int (*trozar)(char *, t_movimiento *));
int   trozar_movimiento(char *linea, t_movimiento *mov);
int   trozar_socio(char *linea, t_socio *soc);
int   trozar_movimiento_fijo(char *linea, t_movimiento *mov);
void  escribir_socio(FILE *arch, const t_socio *soc);
void  escribir_excedido(FILE *arch, const t_cliente *cli);
void  reescribir_cliente(FILE *arch, const t_cliente *cli);
int   actualizar_clientes(const char *path_cli, const char *path_mov, int (*trozar)(char *, t_movimiento *));
void  aplicar_movimiento(t_cliente *cli, const t_movimiento *mov);
int   leer_socio_a(FILE *arch, t_socio *soc);
int   leer_socio_b(FILE *arch, t_socio *soc);
void  aparear(FILE *arch_a, FILE *arch_b, FILE *arch_final, int solo_a, int solo_b, int en_los_dos);
void  fusionar(const char *pa, const char *pb, const char *pf, void (*modo)(FILE *, FILE *, FILE *));
void  socios_union(FILE *a, FILE *b, FILE *f);
void  socios_interseccion(FILE *a, FILE *b, FILE *f);
void  socios_resta(FILE *a, FILE *b, FILE *f);
void  socios_xor(FILE *a, FILE *b, FILE *f);
int   actualizar_con_huerfanos(const char *path_cli, const char *path_mov, const char *path_err);
void *bajar_a_vector(const char *path, size_t tam_reg, int *cant);
void  insertar_top(t_socio *top, int *cant, int max, const t_socio *nuevo, int (*cmp)(const void *, const void *));
void  ordenar(void *vec, int cant, size_t tam, int (*cmp)(const void *, const void *));
int   cmp_antiguedad_desc(const void *a, const void *b);
int   es_entero(const char *s);
int   es_importe(const char *s);
int   mi_strlen(const char *s);
char *mi_strcpy(char *dest, const char *orig);
int   mi_strcmp(const char *s1, const char *s2);
char *mi_strcat(char *dest, const char *orig);
char *mi_strchr(const char *s, int c);
char *mi_strrchr(const char *s, int c);
char *mi_strstr(const char *cad, const char *sub);
char *invertir(char *cad);
char *invertir_palabras(char *cad);
char *normalizar(char *cad);
int   contar_palabras(const char *cad);
int   es_palindromo(const char *cad);
char *sacar_caracter(char *cad, char c);
int   corte_de_control(const char *path_mov, const char *path_salida);
char *a_mayusculas(char *cad);
char *a_minusculas(char *cad);
int   contar_apariciones(const char *cad, const char *sub);
char *mi_strncpy(char *dest, const char *orig, int n);
int   mi_strncmp(const char *s1, const char *s2, int n);
char *normalizar_a(const char *orig, char *dest);
int   son_anagramas(const char *p1, const char *p2);
char *reemplazar_subcad(const char *cad, const char *sub, const char *reemplazo, char *dest, int tam_dest);
void  encriptar_linea(char *linea, const char *clave);
void  desencriptar_linea(char *linea, const char *clave);
int   sumar_cifras_hasta_una(int n);
int   validar_nro_cuenta(const char *nro_cta);
void  invertir_tramo(char *ini, char *fin);
char *fin_de_linea(char *linea);
void  invertir_de_a_tramos(char *ini, char *fin, int largo);
int   contar_letra(const char *cad, char letra);

/*==============================================================================
  [A1] ABRIR DOS O TRES ARCHIVOS, CERRANDO LOS ANTERIORES SI UNO FALLA
  QUE HACE  abre cada archivo, y si uno no abre, cierra los que ya estaban
            abiertos y se va. Es lo que la catedra cobra en "manejo de errores".
  COMO      se abre de a uno. Si el segundo falla, el primero ya esta abierto:
            hay que cerrarlo antes de irse. Si falla el tercero, cerrar los dos.
            Los modos: "rb" leer binario, "r+b" leer y escribir binario (para
            actualizar en el lugar), "wb" crear binario, "rt" leer texto,
            "wt" crear texto.
            Este ejemplo es fusionar(), la funcion de [P2]: abre, llama al
            modo recibido por puntero y cierra.
  ADAPTAR   el patron se pega ADENTRO de tu funcion, con tus nombres y modos.
            - Si la funcion es void (como esta): NO le cambies el prototipo (lo
              dijo el docente el 20/11). Avisa con printf y sali con return;
            - Si la funcion devuelve int: en cada error, return ERR_ARCHIVO;
              (asi lo hace actualizar_clientes en [P1]).
==============================================================================*/
void fusionar(const char *pa, const char *pb, const char *pf, void (*modo)(FILE *, FILE *, FILE *))
{
    FILE *arch_a, *arch_b, *arch_final;

    arch_a = fopen(pa, "rb");
    if(!arch_a)
    {
        printf("No se pudo abrir %s\n", pa);
        return;
    }
    arch_b = fopen(pb, "rt");
    if(!arch_b)
    {
        printf("No se pudo abrir %s\n", pb);
        fclose(arch_a);
        return;
    }
    arch_final = fopen(pf, "wt");
    if(!arch_final)
    {
        printf("No se pudo abrir %s\n", pf);
        fclose(arch_b);
        fclose(arch_a);
        return;
    }

    modo(arch_a, arch_b, arch_final);            /* el PUNTERO recibido */

    fclose(arch_final);
    fclose(arch_b);
    fclose(arch_a);
}

/*==============================================================================
  [A2] LEER UN REGISTRO DE UN BINARIO
  QUE HACE  trae el proximo registro del archivo a tu variable. Devuelve 1 si
            leyo y 0 si se termino el archivo.
  COMO      fread devuelve CUANTOS registros leyo. Si pediste 1 y devuelve 1,
            hay dato; si devuelve 0, llegaste al final. Por eso se compara con 1.
            El registro queda en TU variable (cli): el archivo no se toca.
  ADAPTAR   el tipo (t_cliente) y el nombre. Es una linea: muchas veces se
            escribe directo en el while sin funcion aparte.
==============================================================================*/
int leer_cliente(FILE *arch, t_cliente *cli)
{
    return fread(cli, sizeof(t_cliente), 1, arch) == 1;
}

/*==============================================================================
  [A3] LEER LA PROXIMA LINEA VALIDA DE UN TEXTO (CON PUNTERO A FUNCION)
  QUE HACE  lee lineas hasta encontrar una que el trozado acepte y la deja en
            mov. Devuelve 1 si encontro una y 0 cuando se termino el archivo.
  COMO      fgets devuelve NULL al final del archivo: ese es el control que te
            falto el 23/10 y por eso se colgaba. Si una linea es invalida, se
            saltea y se lee la siguiente.
            trozar es el PUNTERO A FUNCION que te pasan por parametro: se llama
            igual que una funcion comun, trozar(linea, mov). Lo importante es
            usar el parametro, no escribir trozar_movimiento por su nombre.
  ADAPTAR   el tipo (t_movimiento) y el tipo del puntero a funcion: copialo del
            prototipo del .h tal cual.
==============================================================================*/
int leer_movimiento(FILE *arch, t_movimiento *mov, int (*trozar)(char *, t_movimiento *))
{
    char linea[TAM_LINEA];

    while(fgets(linea, TAM_LINEA, arch))
        if(trozar(linea, mov) == LINEA_VALIDA)
            return 1;
    return 0;
}

/*==============================================================================
  [A4] TROZAR UNA LINEA DE LONGITUD VARIABLE
  QUE HACE  "C00101|F|37000.00"  ->  cod "C00101", tipo 'F', importe 37000.00.
            Devuelve 1 (LINEA_VALIDA) si esta bien y 0 si no. OJO: mira que
            devuelve la _res del parcial y devolve lo mismo (el 23/10 estaba al
            reves y lo marcaron).
  COMO      se trabaja DESDE EL FINAL, como hace la catedra:
            1. Se saca el '\n' que deja fgets.
            2. strrchr busca el ULTIMO '|'. Lo que esta despues es el ultimo
               campo: se lo convierte (sscanf) o se lo copia.
            3. Se pone '\0' donde estaba ese '|'. Ahora la cadena "termina" ahi,
               y el campo anterior paso a ser el ultimo.
            4. Se repite hasta que queda solo el primer campo, que se lee desde
               el principio de la linea.
            Por que desde el final: el primer campo nunca tiene un '|' antes, y
            asi no hace falta contar posiciones.
  ADAPTAR   - el separador: '|' o ';'
            - la cantidad de campos: un paso 2-3 por cada campo, del ultimo al
              segundo; el primero queda en linea.
            - un campo numerico: sscanf(aux + 1, "%d", &x) o "%f"
            - un campo de texto: chequear el largo y strcpy
            - un campo de un caracter: aux[1]
            Version 2 (trozar_socio): "1000|Antunez, Antonio|9", con un texto en
            el medio que tiene una coma (por eso no sirve partir por coma).
==============================================================================*/
int trozar_movimiento(char *linea, t_movimiento *mov)
{
    char *aux;

    aux = strchr(linea, '\n');                 /* 1. fuera el \n */
    if(aux)
        *aux = '\0';

    aux = strrchr(linea, SEPARADOR);           /* 2. ultimo campo: importe */
    if(!aux || !es_importe(aux + 1))
        return LINEA_INVAL;
    sscanf(aux + 1, "%f", &mov->importe);
    *aux = '\0';                               /* 3. corto ahi */

    aux = strrchr(linea, SEPARADOR);           /* el que ahora es ultimo: tipo */
    if(!aux || strlen(aux + 1) != 1 || (aux[1] != TIPO_FACTURA && aux[1] != TIPO_PAGO))
        return LINEA_INVAL;
    mov->tipo = aux[1];
    *aux = '\0';

    if(*linea == '\0' || strlen(linea) >= sizeof(mov->cod_cliente))   /* 4. el primero */
        return LINEA_INVAL;
    strcpy(mov->cod_cliente, linea);
    return LINEA_VALIDA;
}

int trozar_socio(char *linea, t_socio *soc)
{
    char *aux;

    aux = strchr(linea, '\n');
    if(aux)
        *aux = '\0';

    aux = strrchr(linea, SEPARADOR);                         /* antiguedad */
    if(!aux || !es_entero(aux + 1))
        return LINEA_INVAL;
    sscanf(aux + 1, "%d", &soc->antiguedad);
    *aux = '\0';

    aux = strrchr(linea, SEPARADOR);                         /* apellido y nombre */
    if(!aux || strlen(aux + 1) >= sizeof(soc->apyn))
        return LINEA_INVAL;
    strcpy(soc->apyn, aux + 1);
    *aux = '\0';

    if(!es_entero(linea))                                    /* numero de socio */
        return LINEA_INVAL;
    sscanf(linea, "%d", &soc->nro_socio);
    return LINEA_VALIDA;
}

/*==============================================================================
  [A5] TROZAR UNA LINEA DE LONGITUD FIJA
  QUE HACE  "C00101  F   37000.00": cada campo ocupa siempre los mismos
            caracteres (aca: codigo 8, tipo 1, importe 11).
  COMO      se va a la posicion de cada campo con linea + desplazamiento y se
            corta con '\0' DE ATRAS PARA ADELANTE (si cortas primero el de
            adelante, perdes lo que sigue). Los espacios de relleno del codigo
            se sacan retrocediendo mientras haya blancos.
  ADAPTAR   los anchos: cambia las tres constantes por las del enunciado.
==============================================================================*/
#define ANCHO_COD   8
#define ANCHO_TIPO  1
int trozar_movimiento_fijo(char *linea, t_movimiento *mov)
{
    char *aux;

    aux = strchr(linea, '\n');
    if(aux)
        *aux = '\0';
    if(strlen(linea) < ANCHO_COD + ANCHO_TIPO + 1)
        return LINEA_INVAL;

    if(sscanf(linea + ANCHO_COD + ANCHO_TIPO, "%f", &mov->importe) != 1)   /* el ultimo */
        return LINEA_INVAL;
    mov->tipo = linea[ANCHO_COD];                                         /* el del medio */
    linea[ANCHO_COD] = '\0';                                              /* corto el codigo */
    aux = linea + ANCHO_COD - 1;
    while(aux >= linea && ES_BLANCO(*aux))                                /* saco el relleno */
        *aux-- = '\0';
    if(strlen(linea) >= sizeof(mov->cod_cliente))
        return LINEA_INVAL;
    strcpy(mov->cod_cliente, linea);
    return LINEA_VALIDA;
}

/*==============================================================================
  [A6] ESCRIBIR UNA LINEA DE LONGITUD VARIABLE
  QUE HACE  "1000|Antunez, Antonio|9\n"
  COMO      un fprintf con el separador entre campos y el \n al final.
  ADAPTAR   los campos y el separador. Compara con el archivo de la _res.
==============================================================================*/
void escribir_socio(FILE *arch, const t_socio *soc)
{
    fprintf(arch, "%d%c%s%c%d\n", soc->nro_socio, SEPARADOR, soc->apyn, SEPARADOR, soc->antiguedad);
}

/*==============================================================================
  [A7] ESCRIBIR UNA LINEA DE LONGITUD FIJA
  QUE HACE  cada campo ocupa exactamente su ancho, sin separador.
  COMO      la mascara de printf hace todo:
              %-8s     texto en 8 lugares, alineado a la IZQUIERDA (el -)
              %-30.30s texto en 30 lugares y, si es mas largo, CORTADO a 30 (el .30)
              %12.2f   numero en 12 lugares, alineado a la derecha, 2 decimales
              %05d     entero en 5 lugares con ceros a la izquierda
            El 23/10 te cobraron %s con espacios: con la mascara no hay que
            contar nada.
  ADAPTAR   los anchos del enunciado, en el mismo orden.
==============================================================================*/
void escribir_excedido(FILE *arch, const t_cliente *cli)
{
    fprintf(arch, "%-8s%-30.30s%12.2f%12.2f\n", cli->cod_cliente, cli->razon_social,
            cli->saldo, cli->saldo - cli->limite);
}

/*==============================================================================
  [A8] REESCRIBIR EN EL LUGAR EL REGISTRO QUE ACABAS DE LEER
  QUE HACE  actualiza el archivo sobre si mismo (abierto con "r+b").
  COMO      despues del fread el cursor quedo DESPUES del registro. Se vuelve
            un registro para atras, se escribe, y se hace un fseek "de nada"
            (0 desde donde estoy): en C, entre escribir y volver a leer el mismo
            archivo tiene que haber un fseek. Sin ese fseek, la proxima lectura
            puede fallar sin avisar.
  ADAPTAR   el tipo. El archivo tiene que estar abierto con "r+b".
==============================================================================*/
void reescribir_cliente(FILE *arch, const t_cliente *cli)
{
    fseek(arch, -(long)sizeof(t_cliente), SEEK_CUR);
    fwrite(cli, sizeof(t_cliente), 1, arch);
    fseek(arch, 0L, SEEK_CUR);
}

/*==============================================================================
  [P1] ACTUALIZAR UN MAESTRO CON MOVIMIENTOS (APAREO, EL DE DIMAX)
  QUE HACE  el maestro (binario) y los movimientos (texto) estan ordenados por
            el mismo codigo. Cada cliente con movimientos se actualiza en el
            lugar. Cada registro se lee una sola vez.
  COMO      pensalo como dos filas de gente ordenadas por numero:
            - Se lee el primer movimiento ANTES del while (lectura anticipada).
            - Por cada cliente: mientras el movimiento sea de ese cliente, se lo
              aplica y se lee el siguiente movimiento (puede haber varios).
            - Si el cliente cambio, se lo reescribe en el lugar ([A8]).
            - hay_mov vale 0 cuando se terminaron los movimientos: ahi los dos
              while cortan solos. Eso hace que no se cuelgue y que no siga
              leyendo clientes de gusto (la catedra lo cobra en "eficiencia").
  ADAPTAR   tipos, campos, la regla de actualizacion (aplicar_movimiento) y el
            prototipo exacto del .h. Si los movimientos pueden traer codigos que
            no existen en el maestro, usa [P3].
==============================================================================*/
int actualizar_clientes(const char *path_cli, const char *path_mov, int (*trozar)(char *, t_movimiento *))
{
    FILE *pf_cli, *pf_mov;
    t_cliente cli;
    t_movimiento mov;
    int hay_mov, modificado;

    pf_cli = fopen(path_cli, "r+b");
    if(!pf_cli)
        return ERR_ARCHIVO;
    pf_mov = fopen(path_mov, "rt");
    if(!pf_mov)
    {
        fclose(pf_cli);
        return ERR_ARCHIVO;
    }

    hay_mov = leer_movimiento(pf_mov, &mov, trozar);           /* lectura anticipada */
    while(hay_mov && leer_cliente(pf_cli, &cli))
    {
        modificado = 0;
        while(hay_mov && strcmp(cli.cod_cliente, mov.cod_cliente) == 0)
        {
            aplicar_movimiento(&cli, &mov);
            modificado = 1;
            hay_mov = leer_movimiento(pf_mov, &mov, trozar);   /* el siguiente */
        }
        if(modificado)
            reescribir_cliente(pf_cli, &cli);
    }

    fclose(pf_mov);
    fclose(pf_cli);
    return TODO_OK;
}

void aplicar_movimiento(t_cliente *cli, const t_movimiento *mov)
{
    if(mov->tipo == TIPO_FACTURA)
        cli->saldo += mov->importe;
    else
        cli->saldo -= mov->importe;
}

/*==============================================================================
  [P2] FUSIONAR DOS ARCHIVOS: UNION, INTERSECCION, RESTA Y XOR (CLUBES)
  QUE HACE  A (binario) y B (texto) ordenados por numero de socio. Genera un
            archivo con los socios que correspondan segun el modo:
              union         todos, sin repetir           (socios_en_ambos)
              interseccion  los que estan en los dos     (socios_en_comun)
              resta A - B   los de A que no estan en B   (socios_solo_en_primero)
              XOR           los que estan en uno solo    (socios_nada_en_comun)
  COMO      los cuatro son EL MISMO apareo. Se compara el socio actual de A con
            el de B:
              A menor  -> ese socio esta solo en A. Avanza A.
              B menor  -> esta solo en B. Avanza B.
              iguales  -> esta en los dos. Avanzan los dos.
            Lo unico que cambia entre los modos es en cuales de esos tres casos
            se escribe. Por eso aparear() recibe tres banderas, y cada modo es
            una sola linea. Cuando un archivo se termina, el resto del otro se
            copia solo si ese caso se escribe; si no, se deja de leer.
            Si esta en los dos: la catedra escribe el registro de A con la MAYOR
            antiguedad (no el registro entero del otro). Se vio probando con
            datos distintos.
            fusionar() esta en [A1]: solo abre, llama al puntero modo y cierra.
  ADAPTAR   los nombres de las funciones y del puntero, como en el .h; el tipo
            y la clave que se compara (aca nro_socio, un int: con < y >; si la
            clave es un texto, con strcmp(a, b) < 0, etc.).
==============================================================================*/
#define ESCRIBE    1
#define NO_ESCRIBE 0

void socios_union(FILE *a, FILE *b, FILE *f)        { aparear(a, b, f, ESCRIBE,    ESCRIBE,    ESCRIBE);    }
void socios_interseccion(FILE *a, FILE *b, FILE *f) { aparear(a, b, f, NO_ESCRIBE, NO_ESCRIBE, ESCRIBE);    }
void socios_resta(FILE *a, FILE *b, FILE *f)        { aparear(a, b, f, ESCRIBE,    NO_ESCRIBE, NO_ESCRIBE); }
void socios_xor(FILE *a, FILE *b, FILE *f)          { aparear(a, b, f, ESCRIBE,    ESCRIBE,    NO_ESCRIBE); }

void aparear(FILE *arch_a, FILE *arch_b, FILE *arch_final, int solo_a, int solo_b, int en_los_dos)
{
    t_socio sa, sb;
    int hay_a, hay_b;

    hay_a = leer_socio_a(arch_a, &sa);
    hay_b = leer_socio_b(arch_b, &sb);
    while(hay_a && hay_b)
    {
        if(sa.nro_socio < sb.nro_socio)             /* solo en A */
        {
            if(solo_a)
                escribir_socio(arch_final, &sa);
            hay_a = leer_socio_a(arch_a, &sa);
        }
        else if(sa.nro_socio > sb.nro_socio)        /* solo en B */
        {
            if(solo_b)
                escribir_socio(arch_final, &sb);
            hay_b = leer_socio_b(arch_b, &sb);
        }
        else                                        /* en los dos */
        {
            if(en_los_dos)
            {
                if(sb.antiguedad > sa.antiguedad)
                    sa.antiguedad = sb.antiguedad;
                escribir_socio(arch_final, &sa);
            }
            hay_a = leer_socio_a(arch_a, &sa);
            hay_b = leer_socio_b(arch_b, &sb);
        }
    }
    while(solo_a && hay_a)                          /* lo que quedo de A */
    {
        escribir_socio(arch_final, &sa);
        hay_a = leer_socio_a(arch_a, &sa);
    }
    while(solo_b && hay_b)                          /* lo que quedo de B */
    {
        escribir_socio(arch_final, &sb);
        hay_b = leer_socio_b(arch_b, &sb);
    }
}

int leer_socio_a(FILE *arch, t_socio *soc)
{
    return fread(soc, sizeof(t_socio), 1, arch) == 1;
}

int leer_socio_b(FILE *arch, t_socio *soc)
{
    char linea[TAM_LINEA];

    while(fgets(linea, TAM_LINEA, arch))
        if(trozar_socio(linea, soc) == LINEA_VALIDA)
            return 1;
    return 0;
}

/*==============================================================================
  [P3] VARIANTE: MOVIMIENTOS CON CODIGOS QUE NO EXISTEN EN EL MAESTRO
  QUE HACE  como [P1], pero si un movimiento no tiene cliente, lo manda a un
            archivo de errores en vez de perderlo o trabarse.
  COMO      un movimiento es "huerfano" cuando su codigo es MENOR que el del
            cliente actual: su cliente ya paso o no existe. Se compara con
            strcmp:
              mov < cli  -> huerfano: al archivo de errores, leer otro mov
              mov == cli -> aplicar, leer otro mov
              mov > cli  -> este cliente no tiene mas: reescribir si cambio,
                            leer otro cliente
            Al final, los movimientos que sobran tambien son huerfanos.
  ADAPTAR   el formato del archivo de errores y lo que pida el enunciado
            (contarlos, mostrarlos, etc.).
==============================================================================*/
int actualizar_con_huerfanos(const char *path_cli, const char *path_mov, const char *path_err)
{
    FILE *pf_cli, *pf_mov, *pf_err;
    t_cliente cli;
    t_movimiento mov;
    int hay_mov, hay_cli, cmp, modificado = 0;

    pf_cli = fopen(path_cli, "r+b");
    if(!pf_cli)
        return ERR_ARCHIVO;
    pf_mov = fopen(path_mov, "rt");
    if(!pf_mov)
    {
        fclose(pf_cli);
        return ERR_ARCHIVO;
    }
    pf_err = fopen(path_err, "wt");
    if(!pf_err)
    {
        fclose(pf_mov);
        fclose(pf_cli);
        return ERR_ARCHIVO;
    }

    hay_mov = leer_movimiento(pf_mov, &mov, trozar_movimiento);
    hay_cli = leer_cliente(pf_cli, &cli);
    while(hay_mov && hay_cli)
    {
        cmp = strcmp(mov.cod_cliente, cli.cod_cliente);
        if(cmp < 0)                                   /* huerfano */
        {
            fprintf(pf_err, "%s|%c|%.2f\n", mov.cod_cliente, mov.tipo, mov.importe);
            hay_mov = leer_movimiento(pf_mov, &mov, trozar_movimiento);
        }
        else if(cmp == 0)                             /* de este cliente */
        {
            aplicar_movimiento(&cli, &mov);
            modificado = 1;
            hay_mov = leer_movimiento(pf_mov, &mov, trozar_movimiento);
        }
        else                                          /* el cliente no tiene mas */
        {
            if(modificado)
                reescribir_cliente(pf_cli, &cli);
            modificado = 0;
            hay_cli = leer_cliente(pf_cli, &cli);
        }
    }
    if(modificado)                                    /* el ultimo cliente tocado */
        reescribir_cliente(pf_cli, &cli);
    while(hay_mov)                                    /* sobraron movimientos */
    {
        fprintf(pf_err, "%s|%c|%.2f\n", mov.cod_cliente, mov.tipo, mov.importe);
        hay_mov = leer_movimiento(pf_mov, &mov, trozar_movimiento);
    }

    fclose(pf_err);
    fclose(pf_mov);
    fclose(pf_cli);
    return TODO_OK;
}

/*==============================================================================
  [P4] CORTE DE CONTROL: UN TOTAL POR GRUPO EN UN ARCHIVO ORDENADO
  QUE HACE  los movimientos estan ordenados por codigo; por cada codigo escribe
            una linea con cuantos movimientos tuvo, el total facturado y el
            total pagado: "C00101|2|37000.00|5000.00".
  COMO      como estan ordenados, todos los del mismo codigo vienen juntos.
            - Se lee el primero antes del while.
            - Afuera: se anota el codigo del grupo que empieza y se ponen los
              acumuladores en 0.
            - Adentro: mientras el codigo leido sea el del grupo, se acumula y
              se lee el siguiente.
            - Cuando el codigo cambia (o se termina el archivo), el grupo se
              cerro: se escribe su linea y el while de afuera arranca el otro.
            Es el mismo esqueleto del apareo, con un solo archivo.
  ADAPTAR   la clave del grupo (aca cod_cliente, un texto: por eso strcpy y
            strcmp; si es un int, = y ==), los acumuladores y la linea de salida.
==============================================================================*/
int corte_de_control(const char *path_mov, const char *path_salida)
{
    FILE *pf_mov, *pf_sal;
    t_movimiento mov;
    char cod_grupo[sizeof(mov.cod_cliente)];
    int hay_mov, cant;
    float facturado, pagado;

    pf_mov = fopen(path_mov, "rt");
    if(!pf_mov)
        return ERR_ARCHIVO;
    pf_sal = fopen(path_salida, "wt");
    if(!pf_sal)
    {
        fclose(pf_mov);
        return ERR_ARCHIVO;
    }

    hay_mov = leer_movimiento(pf_mov, &mov, trozar_movimiento);
    while(hay_mov)
    {
        strcpy(cod_grupo, mov.cod_cliente);           /* empieza un grupo */
        cant = 0;
        facturado = 0;
        pagado = 0;
        while(hay_mov && strcmp(mov.cod_cliente, cod_grupo) == 0)
        {
            cant++;
            if(mov.tipo == TIPO_FACTURA)
                facturado += mov.importe;
            else
                pagado += mov.importe;
            hay_mov = leer_movimiento(pf_mov, &mov, trozar_movimiento);
        }
        fprintf(pf_sal, "%s|%d|%.2f|%.2f\n", cod_grupo, cant, facturado, pagado);   /* se cerro */
    }

    fclose(pf_sal);
    fclose(pf_mov);
    return TODO_OK;
}

/*==============================================================================
  [V1] BAJAR UN ARCHIVO BINARIO A UN VECTOR DINAMICO
  QUE HACE  devuelve un vector con TODOS los registros del archivo y deja en
            *cant cuantos son. NULL si falla. Hay que liberarlo con free.
  COMO      "bajar al vector" son tres pasos: saber cuantos hay, pedir memoria,
            leer. Para saber cuantos: ir al final (fseek SEEK_END), preguntar
            la posicion (ftell, en bytes) y dividir por el tamano del registro.
            Despues volver al principio y leer todo de un saque con fread.
            ATENCION: en el apareo del parcial esta PROHIBIDO cargar el archivo
            en memoria. Esto es para cuando el enunciado lo permite o lo pide
            (un ordenamiento, un TOP, la defensa).
  ADAPTAR   el path y el tamano del registro (sizeof del tipo); despues
            casteas el resultado: t_socio *vec = bajar_a_vector(..., sizeof(t_socio), &cant);
==============================================================================*/
void *bajar_a_vector(const char *path, size_t tam_reg, int *cant)
{
    FILE *pf;
    void *vec;
    long bytes;

    *cant = 0;
    pf = fopen(path, "rb");
    if(!pf)
        return NULL;
    fseek(pf, 0L, SEEK_END);
    bytes = ftell(pf);
    fseek(pf, 0L, SEEK_SET);
    if(bytes <= 0)
    {
        fclose(pf);
        return NULL;
    }
    vec = malloc(bytes);
    if(!vec)
    {
        fclose(pf);
        return NULL;
    }
    *cant = (int)fread(vec, tam_reg, bytes / tam_reg, pf);
    fclose(pf);
    return vec;
}

/*==============================================================================
  [V2] QUEDARSE CON LOS N PRIMEROS, INSERTANDO EN ORDEN (EL TOP 10)
  QUE HACE  mantiene un vector de a lo sumo max elementos, siempre ordenado.
            Se llama una vez por cada registro que se lee del archivo.
  COMO      es como ordenar cartas en la mano:
            - si el vector esta lleno y el nuevo no le gana al ultimo, no entra.
            - si entra, se busca su lugar desde el final, corriendo uno a la
              derecha a los que van despues de el. Si estaba lleno, el ultimo
              se cae solo (se lo pisa).
            Asi nunca hay mas de max en memoria: es lo que pedia la defensa.
  ADAPTAR   el tipo del vector y la comparacion (cmp: <0 si a va antes que b).
==============================================================================*/
void insertar_top(t_socio *top, int *cant, int max, const t_socio *nuevo, int (*cmp)(const void *, const void *))
{
    int i;

    if(*cant == max && cmp(nuevo, &top[max - 1]) >= 0)
        return;                                     /* lleno y no le gana al ultimo */
    if(*cant < max)
        i = *cant;                                  /* hay lugar al final */
    else
        i = max - 1;                                /* lleno: se pisa el ultimo */
    while(i > 0 && cmp(nuevo, &top[i - 1]) < 0)
    {
        top[i] = top[i - 1];                        /* corro uno a la derecha */
        i--;
    }
    top[i] = *nuevo;
    if(*cant < max)
        (*cant)++;
}

/* Ejemplo de comparacion: mayor antiguedad primero; si empatan, menor numero. */
int cmp_antiguedad_desc(const void *a, const void *b)
{
    const t_socio *x = (const t_socio *)a;
    const t_socio *y = (const t_socio *)b;

    if(x->antiguedad != y->antiguedad)
        return y->antiguedad - x->antiguedad;
    return x->nro_socio - y->nro_socio;
}

/*==============================================================================
  [V3] ORDENAR CUALQUIER VECTOR CON UNA FUNCION DE COMPARACION
  QUE HACE  ordena un vector de cualquier tipo (burbujeo generico).
  COMO      como no se sabe el tipo, se trabaja con char * (bytes): el elemento
            j esta en base + j * tam. Para intercambiar dos elementos se usa
            memcpy con un auxiliar del mismo tamano.
            Para TOP N es mejor [V2]: no carga todo ni ordena todo.
  ADAPTAR   nada: le pasas el vector, la cantidad, sizeof(tipo) y la cmp.
==============================================================================*/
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

/*==============================================================================
  [N] VALIDAR NUMEROS
  QUE HACE  es_entero("123") -> 1; es_entero("12a") -> 0.
            es_importe("37000.50") -> 1; es_importe("1.2.3") -> 0.
  COMO      se recorre caracter por caracter: si aparece algo que no es digito
            (o un segundo punto), no es un numero. Tiene que haber al menos un
            digito. Se usa en el trozado antes del sscanf (la catedra lo cobra
            en "validacion de la linea").
==============================================================================*/
int es_entero(const char *s)
{
    if(*s == '-')
        s++;
    if(!*s)
        return 0;
    while(*s)
    {
        if(!ES_DIGITO(*s))
            return 0;
        s++;
    }
    return 1;
}

int es_importe(const char *s)
{
    int digitos = 0, puntos = 0;

    while(*s)
    {
        if(ES_DIGITO(*s))
            digitos++;
        else if(*s == '.')
            puntos++;
        else
            return 0;
        s++;
    }
    return digitos > 0 && puntos <= 1;
}

/*==============================================================================
  [S] CADENAS, SIN string.h NI ctype.h
  Reglas que la catedra cobra:
  - Recorrer con punteros: while(*p), sin calcular el largo antes.
  - Si hay que devolver el principio, copiar el puntero (char *p = cad) y
    trabajar con la copia.
  - Siempre cerrar con '\0' lo que escribis. Es un 2: %s sin '\0', copiar con =,
    comparar con ==.
  - Bordes que prueban: cadena vacia "", un solo caracter, solo espacios, lo
    que no esta.
==============================================================================*/

/* [S1] LARGO. COMO: avanzar hasta el '\0'; el largo es fin - principio. */
int mi_strlen(const char *s)
{
    const char *p = s;

    while(*p)
        p++;
    return (int)(p - s);
}

/* [S2] COPIAR. COMO: copiar de a uno hasta el '\0', y despues poner el '\0'.
   Devuelve dest (por eso se trabaja con la copia p). */
char *mi_strcpy(char *dest, const char *orig)
{
    char *p = dest;

    while(*orig)
        *p++ = *orig++;
    *p = '\0';
    return dest;
}

/* [S3] COMPARAR: <0, 0 o >0, como strcmp. COMO: avanzar mientras sean iguales
   y no se termine; la diferencia del primer caracter distinto da el orden.
   Para "sin distinguir mayusculas", comparar A_MINUS(*s1) con A_MINUS(*s2). */
int mi_strcmp(const char *s1, const char *s2)
{
    while(*s1 && *s1 == *s2)
    {
        s1++;
        s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

/* [S4] CONCATENAR. COMO: ir al final de dest y copiar ahi orig ([S2]). */
char *mi_strcat(char *dest, const char *orig)
{
    char *p = dest;

    while(*p)
        p++;
    while(*orig)
        *p++ = *orig++;
    *p = '\0';
    return dest;
}

/* [S5] BUSCAR UN CARACTER: el primero (strchr) y el ultimo (strrchr).
   COMO: recorrer; strchr devuelve en cuanto lo encuentra, strrchr se acuerda
   del ultimo que vio. Como en la ANSI C, buscar '\0' devuelve el final. */
char *mi_strchr(const char *s, int c)
{
    while(*s && *s != (char)c)
        s++;
    if(*s == (char)c)
        return (char *)s;
    return NULL;
}

char *mi_strrchr(const char *s, int c)
{
    const char *ult = NULL;

    while(*s)
    {
        if(*s == (char)c)
            ult = s;
        s++;
    }
    if((char)c == '\0')
        return (char *)s;
    return (char *)ult;
}

/* [S6] UNA CADENA DENTRO DE OTRA (strstr). Devuelve donde empieza sub en cad,
   o NULL. COMO: desde cada posicion de cad, comparar con dos punteros
   auxiliares (c y s). Si s llego al final, sub estaba entera. Si no, se prueba
   desde la posicion SIGUIENTE de cad (no desde donde fallo: en "abababc",
   buscar "ababc" tiene que dar la posicion 2). */
char *mi_strstr(const char *cad, const char *sub)
{
    const char *c, *s;

    if(!*sub)
        return (char *)cad;
    while(*cad)
    {
        c = cad;
        s = sub;
        while(*c && *s && *c == *s)
        {
            c++;
            s++;
        }
        if(!*s)
            return (char *)cad;
        cad++;
    }
    return NULL;
}

/* [S7] INVERTIR EN EL LUGAR: "hola" -> "aloh". COMO: un puntero al principio y
   otro al ultimo caracter; se intercambian y se acercan hasta cruzarse.
   invertir_tramo se reusa en [S8]. */
void invertir_tramo(char *ini, char *fin)
{
    char aux;

    while(ini < fin)
    {
        aux = *ini;
        *ini = *fin;
        *fin = aux;
        ini++;
        fin--;
    }
}

char *invertir(char *cad)
{
    char *fin = cad;

    if(!*cad)
        return cad;
    while(*fin)
        fin++;
    invertir_tramo(cad, fin - 1);       /* fin - 1: el ultimo antes del '\0' */
    return cad;
}

/* [S8] INVERTIR CADA PALABRA: " hola  mundo" -> " aloh  odnum". COMO: saltear
   blancos, marcar donde empieza la palabra, avanzar hasta el proximo blanco e
   invertir ese tramo. Los espacios quedan donde estaban. */
char *invertir_palabras(char *cad)
{
    char *p = cad, *ini;

    while(*p)
    {
        while(*p && ES_BLANCO(*p))
            p++;
        ini = p;
        while(*p && !ES_BLANCO(*p))
            p++;
        if(p > ini)
            invertir_tramo(ini, p - 1);
    }
    return cad;
}

/* [S9] NORMALIZAR: "  pEREZ   juan " -> "Perez Juan". Sin espacios al
   principio ni al final, uno solo entre palabras, cada palabra con la primera
   en mayuscula y el resto en minuscula.
   COMO: dos punteros sobre la MISMA cadena: lec (lee) avanza siempre y esc
   (escribe) solo cuando copia. Como nunca se escribe mas de lo que se leyo,
   esc nunca pisa lo que lec todavia no leyo. Antes de cada palabra, menos la
   primera, se escribe un espacio. Al final, '\0' donde quedo esc. */
char *normalizar(char *cad)
{
    char *lec = cad, *esc = cad;
    int primera;

    while(*lec)
    {
        while(ES_BLANCO(*lec))
            lec++;
        if(*lec && esc != cad)
            *esc++ = ' ';
        primera = 1;
        while(*lec && !ES_BLANCO(*lec))
        {
            if(primera)
                *esc = A_MAYUS(*lec);
            else
                *esc = A_MINUS(*lec);
            esc++;
            lec++;
            primera = 0;
        }
    }
    *esc = '\0';
    return cad;
}

/* [S10] CONTAR PALABRAS. COMO: una palabra empieza donde hay algo que no es
   blanco y antes habia un blanco (o el principio). La bandera dentro dice si
   estoy adentro de una palabra. */
int contar_palabras(const char *cad)
{
    int cant = 0, dentro = 0;

    while(*cad)
    {
        if(ES_BLANCO(*cad))
            dentro = 0;
        else if(!dentro)
        {
            dentro = 1;
            cant++;
        }
        cad++;
    }
    return cant;
}

/* [S11] PALINDROMO (el de Uran y Ghigo del 1C2025): "Anita LAVA la tina" -> 1.
   Sin distinguir mayusculas e ignorando espacios.
   COMO: igual que [S7], dos punteros que se acercan. Si uno esta en un blanco,
   ese avanza solo; si los dos estan en letras, se comparan en minuscula.
   Con "" fin queda antes del principio: el while no entra y da 1. */
int es_palindromo(const char *cad)
{
    const char *ini = cad, *fin = cad;

    while(*fin)
        fin++;
    fin--;
    while(ini < fin)
    {
        if(ES_BLANCO(*ini))
            ini++;
        else if(ES_BLANCO(*fin))
            fin--;
        else
        {
            if(A_MINUS(*ini) != A_MINUS(*fin))
                return 0;
            ini++;
            fin--;
        }
    }
    return 1;
}

/* [S12] SACAR UN CARACTER DE TODA LA CADENA: ("a-b--c", '-') -> "abc".
   COMO: el mismo lec/esc de [S9]: se copia todo menos el caracter. Sirve para
   sacar espacios, signos, lo que pidan. */
char *sacar_caracter(char *cad, char c)
{
    char *lec = cad, *esc = cad;

    while(*lec)
    {
        if(*lec != c)
        {
            *esc = *lec;
            esc++;
        }
        lec++;
    }
    *esc = '\0';
    return cad;
}

/* [S13] TODA LA CADENA A MAYUSCULA O A MINUSCULA. COMO: recorrer y pasar cada
   caracter por la macro de [M]; lo que no es letra queda igual. */
char *a_mayusculas(char *cad)
{
    char *p = cad;

    while(*p)
    {
        *p = A_MAYUS(*p);
        p++;
    }
    return cad;
}

char *a_minusculas(char *cad)
{
    char *p = cad;

    while(*p)
    {
        *p = A_MINUS(*p);
        p++;
    }
    return cad;
}

/* [S14] CONTAR CUANTAS VECES APARECE UNA SUBCADENA: ("la casa la", "la") -> 2.
   COMO: se busca con [S6]; cada vez que aparece, se cuenta y se sigue buscando
   DESPUES de lo encontrado (asi "aa" en "aaaa" cuenta 2, sin pisarse). Si el
   enunciado quiere contar las que se pisan (3), se sigue desde encontrado + 1.
   sub vacia: 0 (si no, se cuenta para siempre). */
int contar_apariciones(const char *cad, const char *sub)
{
    int cant = 0;
    const char *encontrado;

    if(!*sub)
        return 0;
    encontrado = mi_strstr(cad, sub);
    while(encontrado)
    {
        cant++;
        encontrado = mi_strstr(encontrado + mi_strlen(sub), sub);
    }
    return cant;
}

/* [S15] COPIAR Y COMPARAR LOS PRIMEROS n (strncpy, strncmp), como la ANSI C.
   COMO: igual que [S2] y [S3], pero cortando a los n caracteres.
   OJO con strncpy (asi esta en la ANSI C): si orig tiene n o mas caracteres, NO
   pone el '\0'; si tiene menos, rellena con '\0' hasta n. Si lo usas para copiar
   un campo, despues pone vos el '\0': dest[n] = '\0' (con lugar para eso). */
char *mi_strncpy(char *dest, const char *orig, int n)
{
    char *p = dest;

    while(n > 0 && *orig)
    {
        *p++ = *orig++;
        n--;
    }
    while(n > 0)
    {
        *p++ = '\0';
        n--;
    }
    return dest;
}

int mi_strncmp(const char *s1, const char *s2, int n)
{
    if(n <= 0)
        return 0;
    while(n > 1 && *s1 && *s1 == *s2)
    {
        s1++;
        s2++;
        n--;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

/* [S16] NORMALIZAR A OTRA CADENA: el prototipo del final 2C2025 es
   normalizar(const char *cadOri, char *cadDest). Es [S9] pero leyendo de orig y
   escribiendo en dest (que tiene que tener lugar). orig no se toca. */
char *normalizar_a(const char *orig, char *dest)
{
    const char *lec = orig;
    char *esc = dest;
    int primera;

    while(*lec)
    {
        while(ES_BLANCO(*lec))
            lec++;
        if(*lec && esc != dest)
            *esc++ = ' ';
        primera = 1;
        while(*lec && !ES_BLANCO(*lec))
        {
            if(primera)
                *esc = A_MAYUS(*lec);
            else
                *esc = A_MINUS(*lec);
            esc++;
            lec++;
            primera = 0;
        }
    }
    *esc = '\0';
    return dest;
}

/* [S17] SON ANAGRAMAS: mismas letras, la misma cantidad de veces, en otro orden.
   ("Roma", "amor") -> 1. Sin distinguir mayusculas; lo que no es letra se ignora.
   COMO: sin vectores auxiliares. Por cada letra de p1 se cuenta cuantas veces
   esta en p1 y cuantas en p2: si alguna da distinto, no son anagramas. Despues
   lo mismo con cada letra de p2 (por si p2 tiene una letra que p1 no tiene).
   contar_letra recorre la cadena contando una letra, sin distinguir
   mayusculas. */
int contar_letra(const char *cad, char letra)
{
    int cant = 0;

    while(*cad)
    {
        if(A_MINUS(*cad) == A_MINUS(letra))
            cant++;
        cad++;
    }
    return cant;
}

int son_anagramas(const char *p1, const char *p2)
{
    const char *p;

    for(p = p1; *p; p++)
        if(ES_LETRA(*p) && contar_letra(p1, *p) != contar_letra(p2, *p))
            return 0;
    for(p = p2; *p; p++)
        if(ES_LETRA(*p) && contar_letra(p1, *p) != contar_letra(p2, *p))
            return 0;
    return 1;
}

/* [S18] REEMPLAZAR UNA SUBCADENA POR OTRA, EN UNA CADENA DESTINO (el
   reemplazarSubcad del final 2C2025): ("la casa la", "la", "una", dest, tam)
   -> "una casa una". Devuelve dest.
   COMO: se recorre cad. En cada posicion se pregunta si ahi empieza sub
   (comparando con dos punteros, como en [S6]):
   - si empieza, se copia el reemplazo en dest y se salta sub en cad;
   - si no, se copia un caracter de cad.
   Nunca se escribe mas de tam_dest - 1 caracteres: dest no se desborda, y el
   ultimo lugar queda para el '\0'. */
char *reemplazar_subcad(const char *cad, const char *sub, const char *reemplazo, char *dest, int tam_dest)
{
    char *esc = dest;
    char *tope = dest + tam_dest - 1;
    const char *c, *s, *r;

    while(*cad && esc < tope)
    {
        c = cad;
        s = sub;
        while(*s && *c == *s)
        {
            c++;
            s++;
        }
        if(*sub && !*s)                         /* empieza sub: va el reemplazo */
        {
            r = reemplazo;
            while(*r && esc < tope)
                *esc++ = *r++;
            cad = c;                            /* salto sub entera */
        }
        else
            *esc++ = *cad++;
    }
    *esc = '\0';
    return dest;
}

/* [S19] ENCRIPTAR Y DESENCRIPTAR UNA LINEA CON UNA CLAVE (final 2C2025, mesa B)
   Encriptar:
     1. invertir la linea de a tramos del largo de la clave (el ultimo puede ser
        mas corto): con "clave" (5), "Cadena de Prueba" -> "nedaC ed abeurPa".
     2. sumarle a cada caracter el de la clave, repitiendo la clave:
        n+c, e+l, d+a, a+v, C+e, ' '+c, ...
   Desencriptar es hacer lo mismo al reves y en el orden inverso: primero RESTAR
   la clave y despues invertir los mismos tramos (invertir dos veces el mismo
   tramo lo deja como estaba).
   COMO: la suma puede dar 0 (overflow) y entonces la linea "terminaria" antes.
   Por eso el FIN de la linea se busca ANTES de tocar nada: es el '\n' (o el
   '\0' si no hay '\n'), y de ahi en mas se trabaja con ese puntero fin, sin
   mirar el '\0'. La suma se hace con unsigned char para que de la vuelta
   prolija.
   Si lo escribis a un archivo: abrilo en binario ("wb" y "rb"). En modo texto,
   Windows corta el archivo si aparece el byte 26 y cambia los \n.
   invertir_tramo es la de [S7]. */
char *fin_de_linea(char *linea)
{
    char *fin = linea;

    while(*fin && *fin != '\n')
        fin++;
    return fin;                                  /* apunta al '\n' o al '\0' */
}

void invertir_de_a_tramos(char *ini, char *fin, int largo)
{
    char *fin_tramo;

    while(ini < fin)
    {
        fin_tramo = ini + largo - 1;
        if(fin_tramo >= fin)
            fin_tramo = fin - 1;                 /* el ultimo tramo, mas corto */
        invertir_tramo(ini, fin_tramo);
        ini += largo;
    }
}

void encriptar_linea(char *linea, const char *clave)
{
    char *fin = fin_de_linea(linea);
    char *p;
    const char *k = clave;

    if(!*clave)
        return;
    invertir_de_a_tramos(linea, fin, mi_strlen(clave));
    for(p = linea; p < fin; p++)
    {
        *p = (char)((unsigned char)*p + (unsigned char)*k);
        k++;
        if(!*k)
            k = clave;                           /* se termino la clave: vuelve a empezar */
    }
}

void desencriptar_linea(char *linea, const char *clave)
{
    char *fin = fin_de_linea(linea);
    char *p;
    const char *k = clave;

    if(!*clave)
        return;
    for(p = linea; p < fin; p++)
    {
        *p = (char)((unsigned char)*p - (unsigned char)*k);
        k++;
        if(!*k)
            k = clave;
    }
    invertir_de_a_tramos(linea, fin, mi_strlen(clave));
}

/* [S20] CIFRAS: DE CARACTER A NUMERO, SUMAR CIFRAS, VALIDAR UNA CUENTA
   - De caracter a numero: '7' - '0' vale 7 (los digitos estan seguidos en la
     tabla ASCII). Al reves: 7 + '0' vale '7'.
   - Sumar cifras hasta que quede una: 9875 -> 9+8+7+5 = 29 -> 2+9 = 11 -> 2.
     n % 10 es la ultima cifra y n / 10 la saca.
   - validar_nro_cuenta: el del parcial CBSH (1C2026), que conto como el
     ejercicio de cadenas: "637043/2". Se resta (d0 d2 d4) - (d1 d3 d5) como
     numeros de tres cifras, valor absoluto, se suman las cifras hasta que
     quede una, y tiene que dar el digito despues de la '/'. Explicado linea
     por linea en apuntes/VALIDAR-NRO-CUENTA-de-pi-a-pa.pdf.
   ADAPTAR   la regla del digito verificador cambia en cada enunciado: lo que se
             reusa son las piezas (char a numero, sumar cifras). */
int sumar_cifras_hasta_una(int n)
{
    int suma;

    if(n < 0)
        n = -n;
    while(n > 9)
    {
        suma = 0;
        while(n > 0)
        {
            suma += n % 10;
            n /= 10;
        }
        n = suma;
    }
    return n;
}

int validar_nro_cuenta(const char *nro_cta)
{
    int d[6], i, resta;

    for(i = 0; i < 6; i++)
    {
        if(!ES_DIGITO(nro_cta[i]))
            return 0;
        d[i] = nro_cta[i] - '0';
    }
    if(nro_cta[6] != '/' || !ES_DIGITO(nro_cta[7]))
        return 0;
    resta = (d[0] * 100 + d[2] * 10 + d[4]) - (d[1] * 100 + d[3] * 10 + d[5]);
    return sumar_cifras_hasta_una(resta) == nro_cta[7] - '0';
}

/*==============================================================================
  [X] MATRICES (por si vuelven): diagonales, triangulos y traspuesta
  COMO      en una matriz cuadrada de orden n, la celda [i][j] esta:
              en la diagonal principal   si i == j
              arriba de la principal     si j >  i   (en la fila i: j de i+1 a n-1)
              debajo de la principal     si j <  i   (en la fila i: j de 0 a i-1)
              en la diagonal secundaria  si i + j == n - 1   (j = n - 1 - i)
              arriba de la secundaria    si i + j <  n - 1   (j de 0 a n-2-i)
              debajo de la secundaria    si i + j >  n - 1   (j de n-i a n-1)
            La catedra cobra recorrer SOLO esas celdas, poniendo los limites en
            el for, y no toda la matriz con un if.
  ADAPTAR   TAM_MAT por la constante del .h. "Sin incluir la diagonal" ya esta
            en los limites; para incluirla, correr un lugar el limite.
==============================================================================*/
#define TAM_MAT 10

int sumar_diagonal_principal(int m[][TAM_MAT], int n)
{
    int i, suma = 0;

    for(i = 0; i < n; i++)
        suma += m[i][i];
    return suma;
}

int sumar_diagonal_secundaria(int m[][TAM_MAT], int n)
{
    int i, suma = 0;

    for(i = 0; i < n; i++)
        suma += m[i][n - 1 - i];
    return suma;
}

int sumar_arriba_principal(int m[][TAM_MAT], int n)
{
    int i, j, suma = 0;

    for(i = 0; i < n - 1; i++)
        for(j = i + 1; j < n; j++)
            suma += m[i][j];
    return suma;
}

int sumar_debajo_principal(int m[][TAM_MAT], int n)
{
    int i, j, suma = 0;

    for(i = 1; i < n; i++)
        for(j = 0; j < i; j++)
            suma += m[i][j];
    return suma;
}

int sumar_arriba_secundaria(int m[][TAM_MAT], int n)
{
    int i, j, suma = 0;

    for(i = 0; i < n - 1; i++)
        for(j = 0; j < n - 1 - i; j++)
            suma += m[i][j];
    return suma;
}

int sumar_debajo_secundaria(int m[][TAM_MAT], int n)
{
    int i, j, suma = 0;

    for(i = 1; i < n; i++)
        for(j = n - i; j < n; j++)
            suma += m[i][j];
    return suma;
}

/* Traspuesta en el lugar: se intercambia cada celda de arriba de la diagonal
   con su espejo de abajo. Solo arriba: si recorres toda, la deshaces. */
void trasponer(int m[][TAM_MAT], int n)
{
    int i, j, aux;

    for(i = 0; i < n - 1; i++)
        for(j = i + 1; j < n; j++)
        {
            aux = m[i][j];
            m[i][j] = m[j][i];
            m[j][i] = aux;
        }
}

/*==============================================================================
  [Z] PRUEBA DEL KIT (NO SE COPIA)
  Compilar con: gcc -Wall -Wextra -pedantic -DPRUEBA_KIT -o kit kit.c
  Si todo esta bien, imprime "Kit OK". Usa archivos temporales kit_*.
==============================================================================*/
#ifdef PRUEBA_KIT
static int fallas = 0;

static void ver(int ok, const char *que)
{
    if(!ok)
    {
        printf("FALLA: %s\n", que);
        fallas++;
    }
}

static int archivo_es(const char *path, const char *esperado)
{
    FILE *pf = fopen(path, "rt");
    char leido[1000];
    size_t n;

    if(!pf)
        return 0;
    n = fread(leido, 1, sizeof(leido) - 1, pf);
    leido[n] = '\0';
    fclose(pf);
    return strcmp(leido, esperado) == 0;
}

static void escribir_texto(const char *path, const char *texto)
{
    FILE *pf = fopen(path, "wt");
    fputs(texto, pf);
    fclose(pf);
}

static void crear_clientes(const char *path)
{
    t_cliente v[] = {{"C00101", "Almacen Don Pepe", 15000, 50000},
                     {"C00150", "Kiosco Sin Movimiento", 60000, 50000},
                     {"C00215", "Libreria Justa", 30000, 30000},
                     {"C00230", "Ferreteria Centro", 20000, 50000}};
    FILE *pf = fopen(path, "wb");
    fwrite(v, sizeof(t_cliente), 4, pf);
    fclose(pf);
}

static void crear_socios_a(const char *path)
{
    t_socio v[] = {{1144, "Perez, Juan", 12}, {1211, "Gonzalez, Oscar", 38},
                   {1245, "Nunez, Alejandro", 26}, {1378, "Alvarez, Roberto", 22}};
    FILE *pf = fopen(path, "wb");
    fwrite(v, sizeof(t_socio), 4, pf);
    fclose(pf);
}

static int prueba_iguales(const char *a, const char *b)
{
    return strcmp(a, b) == 0;
}

int main(void)
{
    char buf[100], lin[100];
    t_movimiento mov;
    t_socio soc, top[3], *vec;
    t_cliente cli;
    FILE *pf;
    int cant;
    int m4[TAM_MAT][TAM_MAT] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int m1[TAM_MAT][TAM_MAT] = {{7}};
    const char *h = "abababc";

    /* [A4] [A5] trozado */
    strcpy(lin, "C00101|F|37000.00\n");
    ver(trozar_movimiento(lin, &mov) == LINEA_VALIDA && prueba_iguales(mov.cod_cliente, "C00101")
        && mov.tipo == 'F' && mov.importe == 37000.0f, "A4 trozar valida");
    strcpy(lin, "C00101|X|10");
    ver(trozar_movimiento(lin, &mov) == LINEA_INVAL, "A4 tipo invalido");
    strcpy(lin, "C00101|F|1.2.3");
    ver(trozar_movimiento(lin, &mov) == LINEA_INVAL, "A4 importe invalido");
    strcpy(lin, "C001010101|F|10");
    ver(trozar_movimiento(lin, &mov) == LINEA_INVAL, "A4 codigo largo");
    strcpy(lin, "1000|Antunez, Antonio|9\n");
    ver(trozar_socio(lin, &soc) == LINEA_VALIDA && soc.nro_socio == 1000 && soc.antiguedad == 9
        && prueba_iguales(soc.apyn, "Antunez, Antonio"), "A4 trozar socio");
    strcpy(lin, "C00101  F   37000.50\n");
    ver(trozar_movimiento_fijo(lin, &mov) == LINEA_VALIDA && prueba_iguales(mov.cod_cliente, "C00101")
        && mov.tipo == 'F' && mov.importe == 37000.5f, "A5 trozar fijo");

    /* [P1] apareo DIMAX + [A7] longitud fija */
    crear_clientes("kit_clientes.dat");
    escribir_texto("kit_movs.txt", "C00101|F|37000.00\nlinea basura\nC00230|F|40000.00\nC00230|P|5000.00\n");
    ver(actualizar_clientes("kit_clientes.dat", "kit_movs.txt", trozar_movimiento) == TODO_OK, "P1 devuelve OK");
    pf = fopen("kit_clientes.dat", "rb");
    {
        FILE *exc = fopen("kit_excedidos.txt", "wt");
        while(leer_cliente(pf, &cli))
            if(cli.saldo > cli.limite)
                escribir_excedido(exc, &cli);
        fclose(exc);
    }
    fclose(pf);
    ver(archivo_es("kit_excedidos.txt",
        "C00101  Almacen Don Pepe                  52000.00     2000.00\n"
        "C00150  Kiosco Sin Movimiento             60000.00    10000.00\n"
        "C00230  Ferreteria Centro                 55000.00     5000.00\n"), "P1 + A7 excedidos");
    escribir_texto("kit_movs.txt", "");
    crear_clientes("kit_clientes.dat");
    ver(actualizar_clientes("kit_clientes.dat", "kit_movs.txt", trozar_movimiento) == TODO_OK, "P1 sin movimientos");

    /* [P3] huerfanos */
    crear_clientes("kit_clientes.dat");
    escribir_texto("kit_movs.txt", "C00050|F|1.00\nC00101|P|1000.00\nC00200|F|2.00\nC00230|F|3.00\nC00999|P|4.00\n");
    actualizar_con_huerfanos("kit_clientes.dat", "kit_movs.txt", "kit_err.txt");
    ver(archivo_es("kit_err.txt", "C00050|F|1.00\nC00200|F|2.00\nC00999|P|4.00\n"), "P3 huerfanos");
    pf = fopen("kit_clientes.dat", "rb");
    leer_cliente(pf, &cli);
    ver(cli.saldo == 14000.0f, "P3 aplica el pago");
    leer_cliente(pf, &cli);
    leer_cliente(pf, &cli);
    leer_cliente(pf, &cli);
    ver(cli.saldo == 20003.0f, "P3 ultimo cliente");
    fclose(pf);

    /* [P2] fusion de clubes */
    crear_socios_a("kit_a.dat");
    escribir_texto("kit_b.txt", "1000|Antunez, Antonio|9\n1211|Gonzalez, Oscar|40\n1245|Nunez, Alejandro|23\n1500|Ultimo, De B|5\n");
    fusionar("kit_a.dat", "kit_b.txt", "kit_f.txt", socios_union);
    ver(archivo_es("kit_f.txt", "1000|Antunez, Antonio|9\n1144|Perez, Juan|12\n1211|Gonzalez, Oscar|40\n"
                   "1245|Nunez, Alejandro|26\n1378|Alvarez, Roberto|22\n1500|Ultimo, De B|5\n"), "P2 union");
    fusionar("kit_a.dat", "kit_b.txt", "kit_f.txt", socios_interseccion);
    ver(archivo_es("kit_f.txt", "1211|Gonzalez, Oscar|40\n1245|Nunez, Alejandro|26\n"), "P2 interseccion");
    fusionar("kit_a.dat", "kit_b.txt", "kit_f.txt", socios_resta);
    ver(archivo_es("kit_f.txt", "1144|Perez, Juan|12\n1378|Alvarez, Roberto|22\n"), "P2 resta");
    fusionar("kit_a.dat", "kit_b.txt", "kit_f.txt", socios_xor);
    ver(archivo_es("kit_f.txt", "1000|Antunez, Antonio|9\n1144|Perez, Juan|12\n1378|Alvarez, Roberto|22\n"
                   "1500|Ultimo, De B|5\n"), "P2 xor");
    escribir_texto("kit_b.txt", "");
    fusionar("kit_a.dat", "kit_b.txt", "kit_f.txt", socios_interseccion);
    ver(archivo_es("kit_f.txt", ""), "P2 B vacio");
    fusionar("kit_no_existe.dat", "kit_b.txt", "kit_f.txt", socios_union);   /* avisa y no se cuelga */

    /* [V1] [V2] [V3] */
    vec = (t_socio *)bajar_a_vector("kit_a.dat", sizeof(t_socio), &cant);
    ver(vec && cant == 4 && vec[3].nro_socio == 1378, "V1 bajar a vector");
    ordenar(vec, cant, sizeof(t_socio), cmp_antiguedad_desc);
    ver(vec[0].nro_socio == 1211 && vec[3].nro_socio == 1144, "V3 ordenar");
    cant = 0;
    pf = fopen("kit_a.dat", "rb");
    while(leer_socio_a(pf, &soc))
        insertar_top(top, &cant, 3, &soc, cmp_antiguedad_desc);
    fclose(pf);
    ver(cant == 3 && top[0].nro_socio == 1211 && top[1].nro_socio == 1245 && top[2].nro_socio == 1378, "V2 top 3");
    free(vec);
    ver(bajar_a_vector("kit_no_existe.dat", sizeof(t_socio), &cant) == NULL && cant == 0, "V1 sin archivo");

    /* [N] */
    ver(es_entero("123") && es_entero("-5") && !es_entero("") && !es_entero("1a"), "N entero");
    ver(es_importe("37000.50") && !es_importe("1.2.3") && !es_importe(".") && !es_importe(""), "N importe");

    /* [S] */
    ver(mi_strlen("hola") == 4 && mi_strlen("") == 0, "S1");
    ver(prueba_iguales(mi_strcpy(buf, "abc"), "abc"), "S2");
    ver(mi_strcmp("abc", "abd") < 0 && mi_strcmp("abc", "abc") == 0 && mi_strcmp("b", "abc") > 0 && mi_strcmp("ab", "abc") < 0, "S3");
    buf[0] = '\0';
    mi_strcat(buf, "hola");
    ver(prueba_iguales(mi_strcat(buf, " mundo"), "hola mundo"), "S4");
    ver(mi_strchr(h, 'b') == h + 1 && mi_strchr(h, 'z') == NULL && mi_strchr(h, '\0') == h + 7, "S5 strchr");
    ver(mi_strrchr(h, 'b') == h + 5 && mi_strrchr(h, 'z') == NULL && mi_strrchr(h, '\0') == h + 7, "S5 strrchr");
    ver(mi_strstr(h, "ababc") == h + 2 && mi_strstr(h, "x") == NULL && mi_strstr(h, "") == h
        && mi_strstr("ab", "abc") == NULL, "S6");
    strcpy(buf, "hola");
    ver(prueba_iguales(invertir(buf), "aloh"), "S7 par");
    strcpy(buf, "abc");
    ver(prueba_iguales(invertir(buf), "cba"), "S7 impar");
    buf[0] = '\0';
    ver(prueba_iguales(invertir(buf), ""), "S7 vacia");
    strcpy(buf, " hola  mundo c ");
    ver(prueba_iguales(invertir_palabras(buf), " aloh  odnum c "), "S8");
    strcpy(buf, "  pEREZ   juan ");
    ver(prueba_iguales(normalizar(buf), "Perez Juan"), "S9");
    strcpy(buf, "   ");
    ver(prueba_iguales(normalizar(buf), ""), "S9 solo espacios");
    ver(contar_palabras("  hola  mundo c ") == 3 && contar_palabras("") == 0 && contar_palabras("  ") == 0, "S10");
    ver(es_palindromo("Anita LAVA la tina") && es_palindromo("") && es_palindromo("a")
        && !es_palindromo("Anita lava la tinas") && !es_palindromo("ab"), "S11");
    strcpy(buf, "a-b--c-");
    ver(prueba_iguales(sacar_caracter(buf, '-'), "abc"), "S12");
    strcpy(buf, "Hola, Mundo 1");
    ver(prueba_iguales(a_mayusculas(buf), "HOLA, MUNDO 1"), "S13 mayusculas");
    ver(prueba_iguales(a_minusculas(buf), "hola, mundo 1"), "S13 minusculas");
    ver(contar_apariciones("la casa la", "la") == 2 && contar_apariciones("aaaa", "aa") == 2
        && contar_apariciones("abc", "x") == 0 && contar_apariciones("abc", "") == 0, "S14");
    memset(buf, 'X', 10);
    mi_strncpy(buf, "ab", 4);
    ver(buf[0] == 'a' && buf[1] == 'b' && buf[2] == '\0' && buf[3] == '\0' && buf[4] == 'X', "S15 strncpy corto");
    mi_strncpy(buf, "abcdef", 3);
    ver(buf[0] == 'a' && buf[2] == 'c' && buf[3] == '\0', "S15 strncpy largo (no pone el barra cero)");
    ver(mi_strncmp("abcx", "abcy", 3) == 0 && mi_strncmp("abcx", "abcy", 4) < 0 && mi_strncmp("ab", "abc", 3) < 0
        && mi_strncmp("b", "a", 0) == 0, "S15 strncmp");
    {
        char dest[50];
        const char *orig = "  pEREZ   juan ";
        ver(prueba_iguales(normalizar_a(orig, dest), "Perez Juan") && prueba_iguales(orig, "  pEREZ   juan "), "S16");
        ver(prueba_iguales(reemplazar_subcad("la casa la", "la", "una", dest, 50), "una casa una"), "S18");
        ver(prueba_iguales(reemplazar_subcad("abc", "", "x", dest, 50), "abc"), "S18 sub vacia");
        ver(prueba_iguales(reemplazar_subcad("aaaa", "a", "bb", dest, 6), "bbbbb"), "S18 no desborda");
    }
    ver(son_anagramas("Roma", "amor") && son_anagramas("La tierra", "Te Ralia r") && !son_anagramas("roma", "ramos")
        && son_anagramas("", ""), "S17");
    strcpy(buf, "Cadena de Prueba\n");
    encriptar_linea(buf, "clave");
    ver((unsigned char)buf[0] == (unsigned char)('n' + 'c') && buf[16] == '\n', "S19 encripta (invierte y suma)");
    desencriptar_linea(buf, "clave");
    ver(prueba_iguales(buf, "Cadena de Prueba\n"), "S19 desencripta");
    strcpy(buf, "\n");
    encriptar_linea(buf, "clave");
    ver(prueba_iguales(buf, "\n"), "S19 linea vacia");
    ver(sumar_cifras_hasta_una(9875) == 2 && sumar_cifras_hasta_una(7) == 7 && sumar_cifras_hasta_una(-371) == 2, "S20 cifras");
    ver(validar_nro_cuenta("637043/2") && !validar_nro_cuenta("637043/5") && !validar_nro_cuenta("63A043/2"), "S20 cuenta");

    /* [X] */
    ver(sumar_debajo_secundaria(m4, 4) == 76, "X debajo secundaria (el del 1P)");
    ver(sumar_arriba_secundaria(m4, 4) == 1 + 2 + 3 + 5 + 6 + 9, "X arriba secundaria");
    ver(sumar_diagonal_secundaria(m4, 4) == 4 + 7 + 10 + 13, "X diagonal secundaria");
    ver(sumar_diagonal_principal(m4, 4) == 1 + 6 + 11 + 16, "X diagonal principal");
    ver(sumar_arriba_principal(m4, 4) == 2 + 3 + 4 + 7 + 8 + 12, "X arriba principal");
    ver(sumar_debajo_principal(m4, 4) == 5 + 9 + 10 + 13 + 14 + 15, "X debajo principal");
    ver(sumar_debajo_secundaria(m1, 1) == 0 && sumar_diagonal_principal(m1, 1) == 7, "X orden 1");
    trasponer(m4, 4);
    ver(m4[0][1] == 5 && m4[1][0] == 2 && m4[3][0] == 4 && m4[2][2] == 11, "X traspuesta");

    /* [P4] */
    escribir_texto("kit_movs.txt", "C00101|F|100.00\nC00101|P|30.00\nC00101|F|5.50\nC00215|P|10.00\nC00230|F|1.00\n");
    corte_de_control("kit_movs.txt", "kit_f.txt");
    ver(archivo_es("kit_f.txt", "C00101|3|105.50|30.00\nC00215|1|0.00|10.00\nC00230|1|1.00|0.00\n"), "P4 corte de control");
    escribir_texto("kit_movs.txt", "");
    corte_de_control("kit_movs.txt", "kit_f.txt");
    ver(archivo_es("kit_f.txt", ""), "P4 vacio");

    remove("kit_clientes.dat");
    remove("kit_movs.txt");
    remove("kit_excedidos.txt");
    remove("kit_err.txt");
    remove("kit_a.dat");
    remove("kit_b.txt");
    remove("kit_f.txt");

    printf(fallas ? "%d fallas\n" : "Kit OK\n", fallas);
    return fallas != 0;
}
#endif
