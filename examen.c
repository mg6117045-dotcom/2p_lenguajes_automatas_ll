#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int verificar_operandos(char *linea, int numero_linea);

// Analiza si el caracter recibido es un digito del 0 al 9.Regresa 1 si es un numero y 0 si no lo es.
int es_digito(char c) {
    int estado = 0;

    if (c >= '0' && c <= '9') {
        estado = 1;
    }

    return estado;
}
 
// Verifica si el caracter recibido es un operador matematico o logico, como +, -, *, /, %, <, >, !, & o |.
int es_operador(char c) {
    int estado = 0;

    if (c == '+' || c == '-' || c == '*' || c == '/'||c == '%' || c == '<' ||c == '>' || c == '!'|| c == '&'|| c == '|') {
        estado = 1;
    }

    return estado;
}

// Comprueba si el caracter es un parentesis de inicio ( o de cierre ).Devuelve 1 si es parentesis y 0 si no lo es.
int es_parentesis(char c) {
    int estado = 0;

    if (c == '(' || c == ')') {
        estado = 1;
    }

    return estado;
}

// Comprueba si el caracter es una llave de inicio { o de cierre }.Devuelve 1 si es parentesis y 0 si es.
int es_llave(char c){
 int estado = 0;

    if (c == '{' || c == '}') {
        estado = 1;
    }

    return estado;
}

// Verifica si el caracter es el signo de asignacion = 
int es_asignacion(char c) {
    int estado = 0;

     if (c == '=')  {
        estado = 1;
    }

    return estado;
}

// Comprueba si una palabra corresponde a un tipo de dato de C, como int, float, char, double o void. Regresa 1 si encuentra un tipo de dato y 0 si no.
int es_tipo(char *token) {
    int estado = 0;

    if (strcmp(token, "int") == 0 ||strcmp(token, "float") == 0 ||strcmp(token, "char") == 0 ||strcmp(token, "double") == 0 ||strcmp(token, "void") == 0) {
        estado = 1;
    }

    return estado;
}


// Comprueba si la palabra recibida es una palabra reservada del lenguaje C, como if, else, for, while o return. Regresa 1 si es reservada y 0 si no lo es.
int es_palabrar(char *token) {
    int estado = 0;

    if (strcmp(token, "if") == 0 ||strcmp(token, "else") == 0 ||strcmp(token, "for") == 0 ||strcmp(token, "while") == 0 ||strcmp(token, "return") == 0 ||strcmp(token, "break") == 0 ||strcmp(token, "continue") == 0 ||strcmp(token, "switch") == 0 ||strcmp(token, "case") == 0 ||strcmp(token, "default") == 0) {
        estado = 1;
    }

    return estado;
}


// Revisa si una cadena contiene un numero valido tambien permite numeros enteros y decimales con un solo punto.por otra parte no permite que el punto este al inicio o al final.
int token_es_numero(char *token) {
    int i = 0;
    int estado = 1;
    int punto = 0;

    if (token[0] == '\0') {
        return 0;
    }

    while (token[i] != '\0') {

        if (es_digito(token[i])) {
            i++;
        }
        else if (token[i] == '.' && punto == 0) {
            punto = 1;
            i++;
        }
        else {
            estado = 0;
            break;
        }
    }

    if (token[0] == '.' ||
        token[strlen(token) - 1] == '.') {
        estado = 0;
    }

    return estado;
}

/* Comprueba si una cadena puede ser el nombre de una variable.
 Primero verifica que comience con una letra o guion bajo.
 Despues comprueba que solo tenga letras, numeros o guion bajo.
 Tambien evita aceptar palabras reservadas y tipos de datos.*/
int token_es_variable(char *token) {
    int i = 0;
    int estado = 1;

    if (token[0] == '\0') {
        return 0;
    }

    if (!isalpha((unsigned char)token[0]) &&
        token[0] != '_') {
        return 0;
    }

    if (es_tipo(token) || es_palabrar(token)) {
        return 0;
    }

    while (token[i] != '\0') {

        if (!isalnum((unsigned char)token[i]) &&
            token[i] != '_') {
            estado = 0;
            break;
        }

        i++;
    }

    return estado;
}


// Verifica si el caracter recibido es un punto y coma ;.Regresa 1 si lo es y 0 si no lo es.
int es_finl(char c) {
    int estado = 0;

    if (c == ';') {
        estado = 1;
    }

    return estado;
}

// Comprueba si una cadena corresponde a un operador completo.Reconoce operadores como +, -, *, /, ==, !=, <=, >=, && y ||.

int token_es_operador(char *token) {
    int estado = 0;

    if (strcmp(token, "+") == 0 ||
        strcmp(token, "-") == 0 ||
        strcmp(token, "*") == 0 ||
        strcmp(token, "/") == 0 ||
        strcmp(token, "%") == 0 ||
        strcmp(token, "==") == 0 ||
        strcmp(token, "!=") == 0 ||
        strcmp(token, "<") == 0 ||
        strcmp(token, ">") == 0 ||
        strcmp(token, "<=") == 0 ||
        strcmp(token, ">=") == 0 ||
        strcmp(token, "&&") == 0 ||
        strcmp(token, "||") == 0 ||
        strcmp(token, "!") == 0) {
        estado = 1;
    }

    return estado;
}

/*Comprueba si el token recibido pertenece a alguno de los elementos que reconoce el analizador: numeros, variables,operadores, parentesis, llaves, punto y coma, asignacion o coma.
Regresa 1 si el token es valido y 0 si no lo es.*/

int token_es_valido(char *token) {
    int estado = 0;

    if (token_es_numero(token)) {
        estado = 1;
    }
    else if (token_es_variable(token)) {
        estado = 1;
    }
    else if (token_es_operador(token)) {
        estado = 1;
    }
    else if (strlen(token) == 1 &&
             es_parentesis(token[0])) {
        estado = 1;
    }
    else if (strlen(token) == 1 &&
             es_llave(token[0])) {
        estado = 1;
    }
    else if (strlen(token) == 1 &&
             es_finl(token[0])) {
        estado = 1;
    }
    else if (strlen(token) == 1 &&
             es_asignacion(token[0])) {
        estado = 1;
    }
    else if (strcmp(token, ",") == 0) {
        estado = 1;
    }

    return estado;
}

// Muestra en pantalla el token que se esta analizando.Recibe una cadena y la imprime para identificarla.
void print_token(char *token) {
    printf("El token es: %s\n", token);
}

/* Analiza un token y determina que tipo de elemento es.Identifica numeros, tipos de datos, palabras reservadas,variables, operadores, asignaciones, parentesis y llaves.
*Si reconoce el token, regresa 1; si no, muestra un error y regresa 0.*/

int analizar_token(char *token) {

    print_token(token);

    if (token_es_numero(token)) {
        printf("Es un numero\n");
    }
    else if (es_tipo(token)) {
        printf("Es un tipo de dato\n");
    }
    else if (es_palabrar(token)) {
        printf("Es una palabra reservada\n");
    }
    else if (token_es_variable(token)) {
        printf("Es una variable\n");
    }
    else if (token_es_operador(token)) {
        printf("Es un operador\n");
    }
    else if (strlen(token) == 1 &&
             es_asignacion(token[0])) {
        printf("Es una asignacion\n");
    }
    else if (strlen(token) == 1 &&
             es_finl(token[0])) {
        printf("Es fin de instruccion\n");
    }
    else if (strlen(token) == 1 &&
             es_parentesis(token[0])) {
        printf("Es un parentesis\n");
    }
    else if (strlen(token) == 1 &&
             es_llave(token[0])) {
        printf("Es una llave\n");
    }
    else if (strcmp(token, ",") == 0) {
        printf("Es una coma\n");
    }
    else {
        printf("Token no valido\n");
        return 0;
    }

    return 1;
}

/* Recorre una linea del archivo y separa su contenido en tokens.Ignora los espacios, identifica palabras, numeros y simbolos.
* Despues envia cada token a analizar_token() para comprobarsi es valido.
*Tambien detecta caracteres que el analizador no reconoce.Regresa la cantidad de errores encontrados en esa linea.
*/
int analizar_linea(char *linea, int numero_linea) {
    int i = 0;
    int j = 0;
    int errores = 0;
    char token[100];

    while (linea[i] != '\0') {

        if (isspace((unsigned char)linea[i])) {
            i++;
        }

        else if (isalnum((unsigned char)linea[i]) ||
                 linea[i] == '_') {

            j = 0;

            while ((isalnum((unsigned char)linea[i]) ||
                    linea[i] == '_') && j < 99) {
                token[j] = linea[i];
                i++;
                j++;
            }

            token[j] = '\0';

            if (!analizar_token(token)) {
                printf("Error en linea %d: token invalido '%s'\n",
                       numero_linea, token);
                errores++;
            }
        }

        else if (es_operador(linea[i]) ||
                 es_parentesis(linea[i]) ||
                 es_llave(linea[i]) ||
                 es_finl(linea[i]) ||
                 es_asignacion(linea[i]) ||
                 linea[i] == ',') {

            token[0] = linea[i];
            token[1] = '\0';
            i++;

            
            if ((token[0] == '=' && linea[i] == '=') ||
                (token[0] == '!' && linea[i] == '=') ||
                (token[0] == '<' && linea[i] == '=') ||
                (token[0] == '>' && linea[i] == '=') ||
                (token[0] == '&' && linea[i] == '&') ||
                (token[0] == '|' && linea[i] == '|')) {

                token[1] = linea[i];
                token[2] = '\0';
                i++;
            }

            if (!analizar_token(token)) {
                printf("Error en linea %d: token invalido '%s'\n",
                       numero_linea, token);
                errores++;
}
        }
        else {
            printf("Error en linea %d: caracter invalido '%c'\n",
                   numero_linea, linea[i]);
            errores++;
            i++;
        }
    }

    return errores;
}

/* Revisa que los parentesis y las llaves tengan su apertura y cierre correspondientes.
* Utiliza contadores que aumentan cuando encuentra '(' o '{' y disminuyen cuando encuentra ) o }.
* Si encuentra un cierre sin una apertura anterior,muestra un error indicando la linea. Regresa la cantidad de errores encontrados.*/

int verificar_estructura(char *linea, int *parentesis,int *llaves, int numero_linea) {
    int i = 0;
    int errores = 0;

    while (linea[i] != '\0') {

        if (linea[i] == '(') {
            (*parentesis)++;
        }
        else if (linea[i] == ')') {
            (*parentesis)--;

            if (*parentesis < 0) {
                printf("Error en linea %d: parentesis de cierre sin apertura\n",
                       numero_linea);
                errores++;
                *parentesis = 0;
            }
        }
        else if (linea[i] == '{') {
            (*llaves)++;
        }
        else if (linea[i] == '}') {
            (*llaves)--;

            if (*llaves < 0) {
                printf("Error en linea %d: llave de cierre sin apertura\n",
                       numero_linea);
                errores++;
                *llaves = 0;
            }
        }

        i++;
    }

    return errores;
}

/* Comprueba si una instruccion termina correctamente con punto y coma (;).Primero ignora los espacios que se encuentran al final.
*No exige punto y coma en lineas vacias, directivas que comienzan con #, llaves o estructuras como if, else,while y for.
*/

int verificar_fin_instruccion(char *linea, int numero_linea);
int leer_archivo(FILE *archivo) {
    char buffer[256];
    int numero_linea = 0;
    int errores = 0;
    int parentesis = 0;
    int llaves = 0;

    while (fgets(buffer, sizeof(buffer), archivo) != NULL) {

        numero_linea++;

        printf("\nAnalizando linea %d:\n", numero_linea);

       errores += analizar_linea(buffer, numero_linea);

       errores += verificar_estructura(buffer, &parentesis, &llaves, numero_linea);

       errores += verificar_fin_instruccion(buffer, numero_linea);

       errores += verificar_operandos(buffer, numero_linea);
    }

    if (parentesis > 0) {
        printf("Error: faltan cerrar parentesis.\n");
        errores++;
    }

    if (llaves > 0) {
        printf("Error: faltan cerrar llaves.\n");
        errores++;
    }

    return errores;
}

/* Comprueba si una instruccion termina correctamente con punto y coma (;).
* Primero ignora los espacios que se encuentran al final.
* No exige punto y coma en lineas vacias, directivas que comienzan con #, llaves o estructuras como if, else,while y for.
* Si falta el punto y coma, muestra un error con el numero de linea y regresa 1. Si esta correcto, regresa 0.*/
int verificar_fin_instruccion(char *linea, int numero_linea) {
    int estado = 0;
    int i = strlen(linea) - 1;

    while (i >= 0 && isspace((unsigned char)linea[i])) {
        i--;
    }

    if (i < 0) {
        return 0;
    }

    if (linea[0] == '#') {
        return 0;
    }

    if (linea[i] == '{' || linea[i] == '}') {
        return 0;
    }

    if (strncmp(linea, "if", 2) == 0 ||strncmp(linea, "else", 4) == 0 ||strncmp(linea, "while", 5) == 0 ||strncmp(linea, "for", 3) == 0) {
        return 0;
    }

    if (linea[i] != ';') {
        estado = 1;
        printf("Error en linea %d: falta punto y coma\n",
               numero_linea);
    }

    return estado;
}


/* Comprueba que las operaciones tengan un valor o variable despues de los operadores.
* Utiliza espera_valor para saber si encontro un operador que necesita otro valor.
* Reconoce asignaciones, comparaciones, operaciones matematicas y operadores logicos.
* Tambien reconoce ++ y -- como incrementos y decrementos,para evitar tratarlos como operadores que necesitan otro valor.
* Si llega a un punto y coma o al final de la linea mientras todavia espera un valor, muestra un error.Regresa la cantidad de errores encontrados.
*/
int verificar_operandos(char *linea, int numero_linea) {
    int i = 0;
    int espera_valor = 0;
    int errores = 0;

    while (linea[i] != '\0') {

        if (isspace((unsigned char)linea[i])) {
            i++;
        }

       
        else if (isalnum((unsigned char)linea[i]) ||
                 linea[i] == '_') {

            while (isalnum((unsigned char)linea[i]) ||
                   linea[i] == '_') {
                i++;
            }

            espera_valor = 0;
        }

        else if (linea[i] == '(') {
            espera_valor = 0;
            i++;
        }

                else if (linea[i] == '=') {

            if (linea[i + 1] == '=') {
                i += 2;
                espera_valor = 1;
            }
            else {
                espera_valor = 1;
                i++;
            }
        }
        
        else if ((linea[i] == '+' && linea[i + 1] == '+') ||
                 (linea[i] == '-' && linea[i + 1] == '-')) {

            i += 2;
            espera_valor = 0;
        }

        else if (linea[i] == '+' || linea[i] == '-' ||
                 linea[i] == '*' || linea[i] == '/' ||
                 linea[i] == '%' || linea[i] == '<' ||
                 linea[i] == '>' || linea[i] == '&' ||
                 linea[i] == '|') {

            espera_valor = 1;

            if ((linea[i] == '<' && linea[i + 1] == '=') ||
                (linea[i] == '>' && linea[i + 1] == '=') ||
                (linea[i] == '&' && linea[i + 1] == '&') ||
                (linea[i] == '|' && linea[i + 1] == '|')) {

                i += 2;
            }
            else {
                i++;
            }
        }

        else if (linea[i] == ';') {

            if (espera_valor == 1) {
                printf("Error en linea %d: falta un operando o valor.\n",
                       numero_linea);
                errores++;
            }

            espera_valor = 0;
            i++;
        }

        else {
            i++;
        }
    }

    
    if (espera_valor == 1) {
        printf("Error en linea %d: falta un operando o valor.\n",
               numero_linea);
        errores++;
    }

    return errores;
}


// Abre el archivo, inicia el analisis, cierra el archivo y muestra el resultado final con los errores encontrados.
int main() {

        FILE *archivo;
    int errores = 0;
// Abre el archivo ejemplo.txt
    archivo = fopen("ejemplo.txt", "r");

// Verifica si el archivo se abrio correctamente
    if (archivo == NULL) {
        printf("Error al abrir el archivo ejemplo.txt\n");
        return 1;
    }

    printf("Iniciando analisis del archivo...\n");

    errores = leer_archivo(archivo);

    fclose(archivo);
//Imprime en la pantalla si el codigo que se ejecuto esta escrito correctamente o no y devuleve los errores encontrados.
    printf("\n================================\n");

    if (errores > 0) {
        printf("El codigo NO se ejecuto correctamente.\n");
        printf("Total de errores encontrados: %d\n", errores);
    }
    else {
        printf("El codigo se ejecuto correctamente.\n");
        printf("No se encontraron errores.\n");
    }

    return 0;
}

