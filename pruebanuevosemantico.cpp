#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <conio.h>
#include <iomanip>
#include <cstdlib>  
#include <fstream>
#include <algorithm>  
#define TOTALPILA 100 
using namespace std;
const std::string WHITESPACE = " \n\r\t\f\v";
std::string ltrim(const std::string &s) {
    size_t start = s.find_first_not_of(WHITESPACE);
    return (start == std::string::npos) ? "" : s.substr(start);
}
std::string rtrim(const std::string &s) {
    size_t end = s.find_last_not_of(WHITESPACE);
    return (end == std::string::npos) ? "" : s.substr(0, end + 1);
}
std::string trim(const std::string &s) {
    return rtrim(ltrim(s));
}
struct SimboloSimple {
    string lexema;
    int token;
    string tipo;
    SimboloSimple(string l, int t, string tip) : lexema(l), token(t), tipo(tip) {}
};
vector<SimboloSimple> tablaSimbolosSimples;
void agregarSimboloSimple(string lexema, int token, string tipo) {
    for(int i = 0; i < tablaSimbolosSimples.size(); i++) {
        if(tablaSimbolosSimples[i].lexema == lexema) {
            return; 
        }
    }
    tablaSimbolosSimples.push_back(SimboloSimple(lexema, token, tipo));
}
void mostrarTablaSimbolosSimples() {
    cout << "\n" << string(80, '=');
    cout << "\n                 TABLA DE SIMBOLOS SIMPLES";
    cout << "\n" << string(80, '=');
    cout << "\n| " << setw(20) << left << "LEXEMA" 
         << " | " << setw(10) << left << "TOKEN" 
         << " | " << setw(20) << left << "TIPO" << " |";
    cout << "\n" << string(80, '-');
    for(int i = 0; i < tablaSimbolosSimples.size(); i++) {
        cout << "\n| " << setw(20) << left << tablaSimbolosSimples[i].lexema 
             << " | " << setw(10) << left << tablaSimbolosSimples[i].token 
             << " | " << setw(20) << left << tablaSimbolosSimples[i].tipo << " |";
    }
    cout << "\n" << string(80, '=');
}
void guardarTablaSimbolosSimples() {
    ofstream archivo("TablaSimbolosSimples.txt");
    if (!archivo.is_open()) {
        cout << "\nError: No se pudo crear TablaSimbolosSimples.txt" << endl;
        return;
    }
    archivo << "======================================================================" << endl;
    archivo << "                    TABLA DE SIMBOLOS SIMPLES" << endl;
    archivo << "======================================================================" << endl;
    archivo << "LEXEMA\t\t\tTOKEN\t\t\tTIPO" << endl;
    archivo << "======================================================================" << endl;
    for(int i = 0; i < tablaSimbolosSimples.size(); i++) {
        archivo << tablaSimbolosSimples[i].lexema << "\t\t\t" 
                << tablaSimbolosSimples[i].token << "\t\t\t" 
                << tablaSimbolosSimples[i].tipo << endl;
    }
    archivo << "======================================================================" << endl;
    archivo.close();
}
string obtenerTipoToken(int token) {
    if (token >= 100 && token <= 121) {
        return "Palabra Reservada";
    } else if (token >= 200 && token <= 223) {
        return "Simbolo";
    } else if (token >= 400 && token <= 411) {
        return "Operador";
    } else {
        return "Otro";
    }
}
struct Simbolo {
    string nombre;
    string tipo;
    string categoria;
    Simbolo(string n, string t, string c) : nombre(n), tipo(t), categoria(c) {}
};
vector<Simbolo> tablaSimbolos;
string tipoActual = "";
bool enDeclaracion = false;
bool saltarProximoId = false;
void agregarSimbolo(string nombre, string tipo, string categoria) {
    for(int i = 0; i < tablaSimbolos.size(); i++) {
        if(tablaSimbolos[i].nombre == nombre) {
            cout << "\nWarning: Variable '" << nombre << "' ya fue declarada" << endl;
            return;
        }
    }
    tablaSimbolos.push_back(Simbolo(nombre, tipo, categoria));
}
void mostrarTablaSimbolos() {
    cout << "\n" << string(80, '=');
    cout << "\n                    TABLA DE SIMBOLOS";
    cout << "\n" << string(80, '=');
    cout << "\n| " << setw(20) << left << "NOMBRE" 
         << " | " << setw(15) << left << "TIPO" 
         << " | " << setw(15) << left << "CATEGORIA" << " |";
    cout << "\n" << string(80, '-');
    for(int i = 0; i < tablaSimbolos.size(); i++) {
        cout << "\n| " << setw(20) << left << tablaSimbolos[i].nombre 
             << " | " << setw(15) << left << tablaSimbolos[i].tipo 
             << " | " << setw(15) << left << tablaSimbolos[i].categoria << " |";
    }
    cout << "\n" << string(80, '=');
}
void guardarTablaSimbolos() {
    ofstream archivo("TablaSimbolos.txt");
    if (!archivo.is_open()) {
        cout << "\nError: No se pudo crear TablaSimbolos.txt" << endl;
        return;
    }
    archivo << "======================================================================" << endl;
    archivo << "                         TABLA DE SIMBOLOS" << endl;
    archivo << "======================================================================" << endl;
    archivo << "NOMBRE\t\t\tTIPO\t\t\tCATEGORIA" << endl;
    archivo << "======================================================================" << endl;
    for(int i = 0; i < tablaSimbolos.size(); i++) {
        archivo << tablaSimbolos[i].nombre << "\t\t\t" 
                << tablaSimbolos[i].tipo << "\t\t\t" 
                << tablaSimbolos[i].categoria << endl;
    }
    archivo << "======================================================================" << endl;
    archivo.close();
}
class LEXICO {
private:
    std::vector<std::string> palabraReservadas;
    std::vector<std::string> operadores;
    std::vector<std::string> simbolos;
    int ind; 
    std::string codigo; 
    std::string buffer;
    std::string temporal;
public:
	string obtenerBuffer() {
        return buffer;
    }
    LEXICO() : ind(0) {
        palabraReservadas.push_back("permanente");
        palabraReservadas.push_back("log");
        palabraReservadas.push_back("ent");
        palabraReservadas.push_back("dec");
        palabraReservadas.push_back("car");
        palabraReservadas.push_back("cad");
        palabraReservadas.push_back("tipo");
        palabraReservadas.push_back("publico");
        palabraReservadas.push_back("privado");
        palabraReservadas.push_back("crear");
        palabraReservadas.push_back("dev");
        palabraReservadas.push_back("principal");
        palabraReservadas.push_back("rlec");
        palabraReservadas.push_back("resc");
        palabraReservadas.push_back("cond");
        palabraReservadas.push_back("nocond");
        palabraReservadas.push_back("durante");
        palabraReservadas.push_back("porcada");
        palabraReservadas.push_back("vac");
        palabraReservadas.push_back("verdad");
        palabraReservadas.push_back("falso");
        palabraReservadas.push_back("mientras");
        operadores.push_back(":=");    
        operadores.push_back("%=");    
        operadores.push_back("<=");    
        operadores.push_back(">=");    
        operadores.push_back("**");    
        operadores.push_back("/*");    
        operadores.push_back("+=");    
        operadores.push_back("-=");    
        operadores.push_back("yy");    
        operadores.push_back("oo");    
        operadores.push_back("<-");    
        operadores.push_back("->");    
        simbolos.push_back("+");       
        simbolos.push_back("-");       
        simbolos.push_back("*");       
        simbolos.push_back("/");       
        simbolos.push_back("=");       
        simbolos.push_back("<");       
        simbolos.push_back(">");       
        simbolos.push_back("[");       
        simbolos.push_back("]");       
        simbolos.push_back("(");       
        simbolos.push_back(")");       
        simbolos.push_back("{");       
        simbolos.push_back("}");       
        simbolos.push_back("¿");       
        simbolos.push_back("?");       
        simbolos.push_back(".");       
        simbolos.push_back(",");       
        simbolos.push_back(":");       
        simbolos.push_back("|");       
        simbolos.push_back("'");       
        simbolos.push_back("\"");      
        simbolos.push_back("!");       
        simbolos.push_back(";");       
        simbolos.push_back("$");       
    }
int palabrasReservadas(const std::string &palabra) {
    if (palabra == "yy") {
        return 408;
    }
    if (palabra == "oo") {
        return 409;
    }
    for (size_t i = 0; i < palabraReservadas.size(); i++) {
        if (palabra == palabraReservadas[i]) {
            int idLexico = 100 + static_cast<int>(i);
            return idLexico;
        }
    }
    return 300;
}
	int buscarOperador(const std::string &op) {
	    for (size_t i = 0; i < operadores.size(); i++) {
	        if (op == operadores[i]) {
	            int idLexico = 400 + static_cast<int>(i);
	            return idLexico;
	        }
	    }
	    return 911;
	}
	int buscarSimbolo(const std::string &simbolo) {
	    for (size_t i = 0; i < simbolos.size(); i++) {
	        if (simbolo == simbolos[i]) {
	            int idLexico = 200 + static_cast<int>(i);
	            return idLexico;
	        }
	    }
	    return 911;
	}
	void LECTURA() {
	    ifstream archivo("codigo.txt");
	    if (!archivo.is_open()) {
	        cout << "\nError: No se pudo abrir el archivo 'codigo.txt'" << endl;
	        cout << "Asegurese de que el archivo existe en el directorio del programa." << endl;
	        cout << "\nIngrese codigo RaizCode manualmente: ";
	        getline(cin, codigo);
	    } else {
	        cout << "\nLeyendo codigo desde archivo 'codigo.txt'..." << endl;
	        string linea;
	        codigo = "";
	        while (getline(archivo, linea)) {
	            codigo += linea;
				if (!linea.empty() && linea[linea.length() - 1] != ' ') {
				    codigo += " ";
				}
	        }
	        archivo.close();
	        cout << "\nCodigo leido del archivo:" << endl;
	        cout << string(50, '-') << endl;
	        cout << codigo << endl;
	        cout << string(50, '-') << endl;
	        if (codigo.empty()) {
	            cout << "\nError: El archivo 'codigo.txt' esta vacio." << endl;
	            cout << "Ingrese codigo RaizCode manualmente: ";
	            getline(cin, codigo);
	        }
	    }
	    codigo = codigo + "$#"; 
	    temporal = codigo;
	}
    string RETENTRADA() { 
        return temporal; 
    } 
void MOVER() {
    temporal = trim(temporal);
    string puente = "";
    size_t pos = 0;
    if (!buffer.empty() && buffer[0] == '\"') {
        size_t inicio = temporal.find('\"');
        if (inicio != string::npos) {
            size_t fin = temporal.find('\"', inicio + 1);
            if (fin != string::npos) {
                pos = fin + 1;
            } else {
                pos = buffer.length();
            }
        } else {
            pos = buffer.length();
        }
    }
    else if (!buffer.empty() && buffer[0] == '\'') {
        size_t inicio = temporal.find('\'');
        if (inicio != string::npos) {
            size_t fin = temporal.find('\'', inicio + 1);
            if (fin != string::npos) {
                pos = fin + 1;
            } else {
                pos = buffer.length();
            }
        } else {
            pos = buffer.length();
        }
    }
    else {
        pos = buffer.length();
    }
    for(size_t i = pos; i < temporal.length(); i++) {
        puente = puente + temporal[i];
    }
    temporal = puente;
}
    bool esOperadorCompuesto(char actual, char siguiente) {
        string op = "";
        op += actual;
        op += siguiente;
        return (op == ":=" || op == "%=" || op == "<=" || op == ">=" || 
                op == "**" || op == "/*" || op == "+=" || op == "-=" ||
                op == "yy" || op == "oo" || op == "<-" || op == "->");
    }
    int scanner() {
        buffer = "";
        int e = 0, i = 0;
        char a;
        bool puntoDecimal = false;
        bool enComentario = false;
        while (true) {
            if (ind >= codigo.length()) return 0;
            a = codigo[ind];
            if (a == '#' && i == 0) {
                return 0;
            } else {
                if (!enComentario) {
                    buffer = trim(buffer);
                }
                switch (e) {
                    case 0: 
                        if (a == '!') {
                            enComentario = !enComentario;
                            if (!enComentario) {
                                buffer = "";
                                ind++;
                                continue;
                            } else {
                                buffer = "";
                                e = 5; 
                                ind++;
                                continue;
                            }
                        }
                        if (enComentario) {
                            e = 5; 
                            break;
                        }
                        buffer += a;
                        if (isalpha(a) || a == '_') {
                            e = 1; i++;
                        } else if (isdigit(a)) {
                            e = 2; i++;
                        } else if (a == '\'') {
                            e = 3; i++;
                        } else if (a == '\"') {
                            e = 4; i++;
                        } else if (!isspace(a)) {
                            if (ind + 1 < static_cast<int>(codigo.length()) && 
                                esOperadorCompuesto(a, codigo[ind + 1])) {
                                buffer += codigo[ind + 1];
                                ind += 2;
                                return buscarOperador(buffer);
                            } 
							else {
                                string simbolo(1, a);
                                ind++;
                                return buscarSimbolo(simbolo);
                            }
                        } else {
                            buffer = "";
                            e = 0;
                        } 
                        break;
                    case 1: 
                        if (isalpha(a) || isdigit(a) || a == '_') {
                            buffer += a;
                            e = 1;
                        } else {
                            return palabrasReservadas(buffer);
                        }
                        i++;
                        break;
                    case 2: 
                        if (isdigit(a)) {
                            buffer += a;
                            e = 2;
                        } else if (a == '.' && !puntoDecimal) {
                            buffer += a;
                            puntoDecimal = true;
                            e = 2;
                        } else if (puntoDecimal && a == '.') {
                            return 911; 
						} else {
						    if(puntoDecimal) {
						        return 503;
						    } else {
						        return 502;
						    }
						}
                        i++;
                        break;
                    case 3: 
                        if (a != '\'') {
                            buffer += a;
                            e = 3;
                        } else {
                            buffer += a;
                            ind++;
                            return 504; 
                        }
                        break;
                    case 4: 
                        if (a != '\"') {
                            buffer += a;
                            e = 4;
                        } else {
                            buffer += a;
                            ind++;
                            return 505; 
                        }
                        break;
                    case 5: 
                        if (a == '!') {
                            enComentario = false;
                            e = 0;
                            buffer = "";
                            i = 0;
                        }
                        break;
                }
            }
            ind++;
        }
        return 911;
    }
    string ae(int t) {
        switch(t) {
            case 100: return "permanente";
            case 101: return "log";
            case 102: return "ent";
            case 103: return "dec";
            case 104: return "car";
            case 105: return "cad";
            case 106: return "tipo";
            case 107: return "publico";
            case 108: return "privado";
            case 109: return "crear";
            case 110: return "dev";
            case 111: return "principal";
            case 112: return "rlec";
            case 113: return "resc";
            case 114: return "cond";
            case 115: return "nocond";
            case 116: return "durante";
            case 117: return "porcada";
            case 118: return "vac";
            case 119: return "verdad";
            case 120: return "falso";
            case 121: return "mientras";    
            case 200: return "+";       
            case 201: return "-";       
            case 202: return "*";       
            case 203: return "/";       
            case 204: return "=";       
            case 205: return "<";       
            case 206: return ">";       
            case 207: return "[";       
            case 208: return "]";       
            case 209: return "(";       
            case 210: return ")";       
            case 211: return "{";       
            case 212: return "}";       
            case 213: return "¿";       
            case 214: return "?";       
            case 215: return ".";       
            case 216: return ",";       
            case 217: return ":";       
            case 218: return "|";       
            case 219: return "'";       
            case 220: return "\"";      
            case 221: return "!";       
            case 222: return ";";       
            case 223: return "$";       
            case 400: return ":=";      
            case 401: return "%=";      
            case 402: return "<=";      
            case 403: return ">=";      
            case 404: return "**";      
            case 405: return "/*";      
            case 406: return "+=";      
            case 407: return "-=";      
            case 408: return "yy";      
            case 409: return "oo";      
            case 410: return "<-";      
            case 411: return "->";      
            case 300: return "id";           
            case 502: return "ent_const";    
            case 503: return "dec_const";    
            case 504: return "car_const";    
            case 505: return "cad_const";    
            case 911: return "ERROR_LEXICO";
            default: return "Token_desconocido";
        }
    }
};
string tipoDeclaracion = "";
string tipoClase = "";
string nombreObjetoTemporal = "";  
class PARSER {
    string M[80][80]; 
    std::string vt[80];    
    string pila[TOTALPILA];
    int i, t;
private:
// Variables globales adicionales para control de parámetros de función
bool enParametrosFuncion = false;



string revisarSemantica(string XX, string produccion, LEXICO& lex, int tokenActual) {
    string accionSemantica = "";
    if (TERMINAL(XX) && tokenActual != 300 && tokenActual != 502 && tokenActual != 503 && 
        tokenActual != 504 && tokenActual != 505) {
        string tipoToken = obtenerTipoToken(tokenActual);
        agregarSimboloSimple(lex.ae(tokenActual), tokenActual, tipoToken);
    }
    if (!TERMINAL(XX)) {
        if (produccion.find("DECLARACIONTIPO TIPO") != string::npos) {
            enDeclaracion = true;
            tipoDeclaracion = "variable";
            accionSemantica = " [INICIANDO DECLARACION]";
        }
        else if (produccion.find("; ASIGNACION id TIPO permanente") != string::npos) {
            enDeclaracion = true;
            tipoDeclaracion = "constante";
            accionSemantica = " [INICIANDO CONSTANTE]";
        }
        else if (produccion.find("; } CUERPOCLASE { id tipo") != string::npos) {
            enDeclaracion = true;
            tipoDeclaracion = "clase";
            tipoClase = "tipo";
            accionSemantica = " [INICIANDO CLASE]";
        }
        else if (produccion.find("; ) ARGUMENTOS ( id crear = id") != string::npos) {
            enDeclaracion = true;
            tipoDeclaracion = "objeto";
            accionSemantica = " [INICIANDO CREACION DE OBJETO]";
        }
        else if (produccion.find("} INSTRUCCIONES { ) PARAMETROS ( id TIPO") != string::npos) {
            enDeclaracion = true;
            tipoDeclaracion = "funcion";
            accionSemantica = " [INICIANDO FUNCION CON RETORNO]";
        }
        else if (produccion.find("} INSTRUCCIONES { ) PARAMETROS ( id vac") != string::npos) {
            enDeclaracion = true;
            tipoDeclaracion = "funcion";
            tipoActual = "vac";
            accionSemantica = " [INICIANDO FUNCION SIN RETORNO]";
        }
    } else {
        // Control de parámetros de función
        if (XX == "(" && lex.ae(tokenActual) == "(" && tipoDeclaracion == "funcion") {
            enParametrosFuncion = true;
            accionSemantica = " [INICIANDO PARAMETROS DE FUNCION - IDs IGNORADOS]";
        }
        else if (XX == ")" && lex.ae(tokenActual) == ")" && enParametrosFuncion) {
            enParametrosFuncion = false;
            accionSemantica = " [FIN PARAMETROS DE FUNCION - IDs ACTIVOS]";
        }
        else if (XX == lex.ae(tokenActual) && (lex.ae(tokenActual) == "ent" || lex.ae(tokenActual) == "dec" || 
                                          lex.ae(tokenActual) == "car" || lex.ae(tokenActual) == "cad" || 
                                          lex.ae(tokenActual) == "log" || lex.ae(tokenActual) == "vac")) {
            tipoActual = lex.ae(tokenActual);
            accionSemantica = " [TIPO: " + tipoActual + "]";
        }
        else if (XX == "tipo" && lex.ae(tokenActual) == "tipo" && tipoDeclaracion == "clase") {
            tipoActual = "tipo";
            accionSemantica = " [TIPO CLASE: tipo]";
        }
        else if (XX == "crear" && lex.ae(tokenActual) == "crear" && tipoDeclaracion == "objeto") {
            accionSemantica = " [PALABRA CREAR DETECTADA]";
        }
        else if (XX == "id" && lex.ae(tokenActual) == "id" && enDeclaracion && !saltarProximoId && !enParametrosFuncion) {
            string categoria = tipoDeclaracion;
            string tipoParaTabla = tipoActual;
            if (categoria == "objeto") {
                if (nombreObjetoTemporal == "") {
                    nombreObjetoTemporal = lex.obtenerBuffer();
                    accionSemantica = " [NOMBRE OBJETO: " + nombreObjetoTemporal + " - ESPERANDO TIPO]";
                    return accionSemantica;
                } else {
                    string tipoObjeto = lex.obtenerBuffer();
                    accionSemantica = " [OBJETO CREADO: " + nombreObjetoTemporal + " TIPO: " + tipoObjeto + "]";
                    agregarSimbolo(nombreObjetoTemporal, tipoObjeto, "objeto");
                    nombreObjetoTemporal = "";
                    return accionSemantica;
                }
            }
            else if (categoria == "clase") {
                tipoParaTabla = "tipo";
            }
            if (categoria != "objeto") {
                if (categoria == "constante") {
                    accionSemantica = " [CONSTANTE AGREGADA: " + lex.obtenerBuffer() + " TIPO: " + tipoParaTabla + "]";
                } else if (categoria == "funcion") {
                    accionSemantica = " [FUNCION AGREGADA: " + lex.obtenerBuffer() + " TIPO: " + tipoParaTabla + "]";
                } else if (categoria == "clase") {
                    accionSemantica = " [CLASE AGREGADA: " + lex.obtenerBuffer() + " TIPO: " + tipoParaTabla + "]";
                } else {
                    accionSemantica = " [ID AGREGADO: " + lex.obtenerBuffer() + " TIPO: " + tipoParaTabla + "]";
                }
                agregarSimbolo(lex.obtenerBuffer(), tipoParaTabla, categoria);
            }
        }
        else if (XX == "id" && lex.ae(tokenActual) == "id" && enParametrosFuncion) {
            accionSemantica = " [ID PARAMETRO IGNORADO: " + lex.obtenerBuffer() + "]";
        }
        else if (XX == "=" && lex.ae(tokenActual) == "=" && enDeclaracion) {
            if (tipoDeclaracion != "objeto") {
                saltarProximoId = true;
            }
            accionSemantica = " [ASIGNACION DETECTADA]";
        }
        else if (XX == "," && lex.ae(tokenActual) == "," && enDeclaracion) {
            saltarProximoId = false;
            accionSemantica = " [PREPARANDO SIGUIENTE ID]";
        }
        else if (XX == ";" && lex.ae(tokenActual) == ";" && enDeclaracion) {
            enDeclaracion = false;
            saltarProximoId = false;
            tipoActual = "";
            tipoDeclaracion = "";
            tipoClase = "";
            nombreObjetoTemporal = "";
            enParametrosFuncion = false; // Reset al finalizar declaración
            accionSemantica = " [FIN DECLARACION]";
        }
        else if (XX == "{" && lex.ae(tokenActual) == "{" && tipoDeclaracion == "funcion") {
            // Reiniciar todos los parámetros al iniciar el cuerpo de la función
            enDeclaracion = false;
            saltarProximoId = false;
            tipoActual = "";
            tipoDeclaracion = "";
            tipoClase = "";
            nombreObjetoTemporal = "";
            enParametrosFuncion = false;
            accionSemantica = " [INICIO CUERPO FUNCION - PARAMETROS REINICIADOS]";
        }
        else if (XX == "}" && lex.ae(tokenActual) == "}" && enDeclaracion) {
            enDeclaracion = false;
            saltarProximoId = false;
            tipoActual = "";
            tipoDeclaracion = "";
            tipoClase = "";
            nombreObjetoTemporal = "";
            enParametrosFuncion = false; // Reset al finalizar función
            accionSemantica = " [FIN FUNCION]";
        }
    }
    return accionSemantica;
}
public:
void escribirEnLog(ofstream& archivo, int paso, const string& pilaCompleta, 
                   const string& cadenaEntrada, const string& accion) {
    archivo << "PASO " << paso << ":\t\t"
            << pilaCompleta << "\t\t"
            << cadenaEntrada << "\t\t"
            << accion << endl;
}
string obtenerPilaCompleta() {
    string pilaCompleta = "";
    for(int j = 0; j < i; j++) {
        if(j > 0) pilaCompleta += " ";
        pilaCompleta += pila[j];
    }
    return pilaCompleta;
}
    PARSER();       
    int TERMINAL(string car);
    int INTERSECCION(string XX, string ae, string &produccion);
    void error() { 
        cout << "\n" << string(70, '=');
        cout << "\n ERROR DE SINTAXIS en RaizCode ";
        cout << "\n" << string(70, '=');
        getch(); 
        exit(0); 
    }
    void EMPILAR(string produccion);
    void SINTACTICO();
    string RETPILA();
    string formatearPila() {
        string pilaFormateada = "[";
        for(int j = i-1; j >= 0; j--) {
            if(j < i-1) pilaFormateada += ", ";
            pilaFormateada += pila[j];
        }
        pilaFormateada += "]";
        return pilaFormateada;
    }
    string mostrarCimaPila() {
        if(i > 0) {
            return " " + pila[i-1];
        }
        return " [vacía]";
    }
    void mostrarCabeceraDebug() {
        cout << "\n" << string(120, '=');
        cout << "\n ANALISIS SINTACTICO PASO A PASO - RaizCode";
        cout << "\n" << string(120, '=');
        cout << "\n| " << setw(4) << "PASO" << " | " << setw(20) << "CIMA PILA" << " | " 
             << setw(30) << "PILA COMPLETA" << " | " << setw(20) << "ENTRADA" << " | " 
             << setw(15) << "TOKEN" << " | " << "ACCION" << " |";
        cout << "\n" << string(120, '-');
    }
};
PARSER::PARSER() {
    pila[0] = "$"; pila[1] = "S"; i = 2;
  
    // Inicializar matriz M (aumentar tamaño para la gramática completa)
    for(int x = 0; x < 80; x++)
        for(int y = 0; y < 80; y++) M[x][y] = " ";
    
    // Array de terminales completo para RaizCode
    vt[0] = "";
    vt[1] = "principal"; vt[2] = "("; vt[3] = ")"; vt[4] = "{"; vt[5] = "}";
    vt[6] = "permanente"; vt[7] = "id"; vt[8] = ";"; vt[9] = "["; vt[10] = "ent_const";
    vt[11] = "]"; vt[12] = "tipo"; vt[13] = "log"; vt[14] = "ent"; vt[15] = "dec";
    vt[16] = "car"; vt[17] = "cad"; vt[18] = ","; vt[19] = "="; vt[20] = "publico";
    vt[21] = "privado"; vt[22] = "crear"; vt[23] = "vac"; vt[24] = "dev"; vt[25] = "rlec";
    vt[26] = "<-"; vt[27] = "."; vt[28] = "resc"; vt[29] = "->"; vt[30] = "+=";
    vt[31] = "-="; vt[32] = "cond"; vt[33] = "nocond"; vt[34] = "mientras"; vt[35] = "porcada";
    vt[36] = "ent_constero"; vt[37] = "cad_const"; vt[38] = "car_const"; vt[39] = "dec_const";
    vt[40] = "verdad"; vt[41] = "falso"; vt[42] = "yy"; vt[43] = "oo"; vt[44] = ":=";
    vt[45] = "%="; vt[46] = "<"; vt[47] = ">"; vt[48] = "<="; vt[49] = ">=";
    vt[50] = "-"; vt[51] = "*"; vt[52] = "+"; vt[53] = "/"; vt[54] = "**"; vt[55] = "/*";
    vt[56] = "$";
    
    // Encabezados de terminales
    M[0][1] = "principal"; M[0][2] = "("; M[0][3] = ")"; M[0][4] = "{"; M[0][5] = "}";
    M[0][6] = "permanente"; M[0][7] = "id"; M[0][8] = ";"; M[0][9] = "["; M[0][10] = "ent_const";
    M[0][11] = "]"; M[0][12] = "tipo"; M[0][13] = "log"; M[0][14] = "ent"; M[0][15] = "dec";
    M[0][16] = "car"; M[0][17] = "cad"; M[0][18] = ","; M[0][19] = "="; M[0][20] = "publico";
    M[0][21] = "privado"; M[0][22] = "crear"; M[0][23] = "vac"; M[0][24] = "dev"; M[0][25] = "rlec";
    M[0][26] = "<-"; M[0][27] = "."; M[0][28] = "resc"; M[0][29] = "->"; M[0][30] = "+=";
    M[0][31] = "-="; M[0][32] = "cond"; M[0][33] = "nocond"; M[0][34] = "mientras"; M[0][35] = "porcada";
    M[0][36] = "ent_constero"; M[0][37] = "cad_const"; M[0][38] = "car_const"; M[0][39] = "dec_const";
    M[0][40] = "verdad"; M[0][41] = "falso"; M[0][42] = "yy"; M[0][43] = "oo"; M[0][44] = ":=";
    M[0][45] = "%="; M[0][46] = "<"; M[0][47] = ">"; M[0][48] = "<="; M[0][49] = ">=";
    M[0][50] = "-"; M[0][51] = "*"; M[0][52] = "+"; M[0][53] = "/"; M[0][54] = "**"; M[0][55] = "/*";
    M[0][56] = "$";
    
    // No terminales (nota: vac está en posición 23, no 24)
    M[1][0] = "S";
    M[2][0] = "PROGRAMA";
    M[3][0] = "DECLARACIONESGLOBALES";
    M[4][0] = "MASDECLARACIONES";
    M[5][0] = "DECLARACION";
    M[6][0] = "DECLARACIONTIPO";
    M[7][0] = "DECLCONSTANTE";
    M[8][0] = "DECLVARIABLE";
    M[9][0] = "DECLVECTOR";
    M[10][0] = "DECLCLASE";
    M[11][0] = "TIPO";
    M[12][0] = "LISTAIDS";
    M[13][0] = "MASIDS";
    M[14][0] = "ASIGNACION";
    M[15][0] = "ASIGNACIONVECTOR";
    M[16][0] = "ELEMENTOSVECTOR";
    M[17][0] = "MASELEMENTOS";
    M[18][0] = "CUERPOCLASE";
    M[19][0] = "VISIBILIDAD";
    M[20][0] = "ATRIBUTOS";
    M[21][0] = "ATRIBUTO";
    M[22][0] = "DECLARACIONSINTIPO";
    M[23][0] = "CONSTRUCTOR";
    M[24][0] = "METODOS";
    M[25][0] = "METODO";
    M[26][0] = "SUBPROGRAMASUNO";
    M[27][0] = "SUBPROGRAMAS";
    M[28][0] = "MASSUBPROGRAMAS";
    M[29][0] = "FUNCION";
    M[30][0] = "PROCEDIMIENTO";
    M[31][0] = "PARAMETROS";
    M[32][0] = "MASPARAMETROS";
    M[33][0] = "INSTRUCCIONES";
    M[34][0] = "MASINSTRUCCIONES";
    M[35][0] = "INSTRUCCION";
    M[36][0] = "INSTRUCCIONID";
    M[37][0] = "INSTRASIGNACION";
    M[38][0] = "TIPOASIGNACION";
    M[39][0] = "ASIGNACIONSIMPLE";
    M[40][0] = "ASIGNACIONVECTORPOS";
    M[41][0] = "INSTRLECTURA";
    M[42][0] = "ATRIBUTOCLASE";
    M[43][0] = "INSTRESCRITURA";
    M[44][0] = "INSTRLLAMADA";
    M[45][0] = "LLAMADAPROCEDIMIENTO";
    M[46][0] = "INSTRCLASE";
    M[47][0] = "CREAROBJETO";
    M[48][0] = "ACCESOMIEMBRO";
    M[49][0] = "ARGUMENTOS";
    M[50][0] = "MASARGUMENTOS";
    M[51][0] = "INCREMENTO";
    M[52][0] = "INSTRCONDICIONAL";
    M[53][0] = "PARTEELSE";
    M[54][0] = "INSTRBUCLE";
    M[55][0] = "BUCLEMIENTRAS";
    M[56][0] = "BUCLEPARA";
    M[57][0] = "PARAMETROSPARA";
    M[58][0] = "PASO";
    M[59][0] = "VALOR";
    M[60][0] = "EXP_LOGICA";
    M[61][0] = "EXP_LOGICA_PRIMA";
    M[62][0] = "EXP_RELACIONAL";
    M[63][0] = "EXP_RELACIONAL_PRIMA";
    M[64][0] = "EXP_ARITMETICA";
    M[65][0] = "EXP_ARITMETICA_PRIMA";
    M[66][0] = "TERMINO";
    M[67][0] = "TERMINOID";
    M[68][0] = "LLAMADA_FUNCION";
    M[69][0] = "LLAMADA_FUNCION_CLASE";
    M[70][0] = "ESMETODO";
    M[71][0] = "CONSTANTES";
    M[72][0] = "OPERADOR_LOGICO";
    M[73][0] = "OPERADOR_RELACIONAL";
    M[74][0] = "OPERADOR";
    
    // === REGLAS DE PRODUCCIÓN ACTUALIZADAS ===
    
    // S -> PROGRAMA
    M[1][1] = "PROGRAMA";   // principal
    M[1][6] = "PROGRAMA";   // permanente
    M[1][12] = "PROGRAMA";  // tipo
    M[1][13] = "PROGRAMA";  // log
    M[1][14] = "PROGRAMA";  // ent
    M[1][15] = "PROGRAMA";  // dec
    M[1][16] = "PROGRAMA";  // car
    M[1][17] = "PROGRAMA";  // cad
    
    // PROGRAMA -> DECLARACIONESGLOBALES principal ( ) { INSTRUCCIONES } SUBPROGRAMAS
    M[2][1] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][6] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][12] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][13] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][14] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][15] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][16] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    M[2][17] = "SUBPROGRAMAS } INSTRUCCIONES { ) ( principal DECLARACIONESGLOBALES";
    
    // DECLARACIONESGLOBALES
    M[3][1] = "&";    // epsilon para principal
    M[3][6] = "MASDECLARACIONES DECLARACION";   // permanente
    M[3][12] = "MASDECLARACIONES DECLARACION";  // tipo
    M[3][13] = "MASDECLARACIONES DECLARACION";  // log
    M[3][14] = "MASDECLARACIONES DECLARACION";  // ent
    M[3][15] = "MASDECLARACIONES DECLARACION";  // dec
    M[3][16] = "MASDECLARACIONES DECLARACION";  // car
    M[3][17] = "MASDECLARACIONES DECLARACION";  // cad
    
    // MASDECLARACIONES
    M[4][1] = "&";    // epsilon para principal
    M[4][6] = "MASDECLARACIONES DECLARACION";   // permanente
    M[4][12] = "MASDECLARACIONES DECLARACION";  // tipo
    M[4][13] = "MASDECLARACIONES DECLARACION";  // log
    M[4][14] = "MASDECLARACIONES DECLARACION";  // ent
    M[4][15] = "MASDECLARACIONES DECLARACION";  // dec
    M[4][16] = "MASDECLARACIONES DECLARACION";  // car
    M[4][17] = "MASDECLARACIONES DECLARACION";  // cad
    
    // DECLARACION
    M[5][6] = "DECLCONSTANTE";              // permanente
    M[5][12] = "DECLCLASE";                 // tipo
    M[5][13] = "DECLARACIONTIPO TIPO";      // log
    M[5][14] = "DECLARACIONTIPO TIPO";      // ent
    M[5][15] = "DECLARACIONTIPO TIPO";      // dec
    M[5][16] = "DECLARACIONTIPO TIPO";      // car
    M[5][17] = "DECLARACIONTIPO TIPO";      // cad
    
    // DECLARACIONTIPO
    M[6][7] = "DECLVARIABLE";               // id
    M[6][9] = "DECLVECTOR";                 // [
    
    // DECLCONSTANTE -> permanente TIPO id ASIGNACION ;
    M[7][6] = "; ASIGNACION id TIPO permanente";
    
    // DECLVARIABLE -> LISTAIDS ;
    M[8][7] = "; LISTAIDS";
    
    // DECLVECTOR -> [ ent_const ] id ASIGNACIONVECTOR ;
    M[9][9] = "; ASIGNACIONVECTOR id ] ent_const [";
    
    // DECLCLASE -> tipo id { CUERPOCLASE } ;
    M[10][12] = "; } CUERPOCLASE { id tipo";
    
    // TIPO
    M[11][13] = "log";
    M[11][14] = "ent";
    M[11][15] = "dec";
    M[11][16] = "car";
    M[11][17] = "cad";
    
    // LISTAIDS -> id ASIGNACION MASIDS
    M[12][7] = "MASIDS ASIGNACION id";
    
    // MASIDS
    M[13][8] = "&";    // epsilon para ;
    M[13][18] = "MASIDS ASIGNACION id ,";   // ,
    
    // ASIGNACION
    M[14][8] = "&";   // epsilon para ;
    M[14][18] = "&";  // epsilon para ,
    M[14][19] = "VALOR =";    // =
    
    // ASIGNACIONVECTOR
    M[15][8] = "&";   // epsilon para ;
    M[15][19] = "} ELEMENTOSVECTOR { =";    // =
    
    // ELEMENTOSVECTOR -> VALOR MASELEMENTOS
    M[16][2] = "MASELEMENTOS VALOR";   // (
    M[16][7] = "MASELEMENTOS VALOR";   // id
    M[16][10] = "MASELEMENTOS VALOR";  // ent_const
    M[16][37] = "MASELEMENTOS VALOR";  // cad_const
    M[16][38] = "MASELEMENTOS VALOR";  // car_const
    M[16][39] = "MASELEMENTOS VALOR";  // dec_const
    M[16][40] = "MASELEMENTOS VALOR";  // verdad
    M[16][41] = "MASELEMENTOS VALOR";  // falso
    
    // MASELEMENTOS
    M[17][5] = "&";     // epsilon para }
    M[17][18] = "MASELEMENTOS VALOR ,";     // ,
    
    // CUERPOCLASE -> ATRIBUTOS CONSTRUCTOR METODOS
    M[18][5] = "METODOS CONSTRUCTOR ATRIBUTOS";   // }
    M[18][20] = "METODOS CONSTRUCTOR ATRIBUTOS";  // publico
    M[18][21] = "METODOS CONSTRUCTOR ATRIBUTOS";  // privado
    M[18][22] = "METODOS CONSTRUCTOR ATRIBUTOS";  // crear
    
    // VISIBILIDAD
    M[19][20] = "publico";
    M[19][21] = "privado";
    
    // ATRIBUTOS
    M[20][20] = "ATRIBUTOS ATRIBUTO";  // publico
    M[20][21] = "ATRIBUTOS ATRIBUTO";  // privado
    M[20][22] = "&";                   // epsilon para crear
    
    // ATRIBUTO -> VISIBILIDAD DECLARACIONSINTIPO
    M[21][20] = "DECLARACIONSINTIPO VISIBILIDAD";
    M[21][21] = "DECLARACIONSINTIPO VISIBILIDAD";
    
    // DECLARACIONSINTIPO
    M[22][6] = "DECLCONSTANTE";             // permanente
    M[22][13] = "DECLARACIONTIPO TIPO";     // log
    M[22][14] = "DECLARACIONTIPO TIPO";     // ent
    M[22][15] = "DECLARACIONTIPO TIPO";     // dec
    M[22][16] = "DECLARACIONTIPO TIPO";     // car
    M[22][17] = "DECLARACIONTIPO TIPO";     // cad
    
    // CONSTRUCTOR -> crear id ( PARAMETROS ) { INSTRUCCIONES }
    M[23][22] = "} INSTRUCCIONES { ) PARAMETROS ( id crear";
    
    // METODOS
    M[24][5] = "&";                     // epsilon para }
    M[24][20] = "METODOS METODO";        // publico
    M[24][21] = "METODOS METODO";        // privado
    
    // METODO -> VISIBILIDAD SUBPROGRAMASUNO
    M[25][20] = "SUBPROGRAMASUNO VISIBILIDAD";
    M[25][21] = "SUBPROGRAMASUNO VISIBILIDAD";
    
    // SUBPROGRAMASUNO
    M[26][13] = "FUNCION";       // log
    M[26][14] = "FUNCION";       // ent
    M[26][15] = "FUNCION";       // dec
    M[26][16] = "FUNCION";       // car
    M[26][17] = "FUNCION";       // cad
    M[26][23] = "PROCEDIMIENTO"; // vac (índice 23, no 24)
    
    // SUBPROGRAMAS
    M[27][13] = "MASSUBPROGRAMAS FUNCION";       // log
    M[27][14] = "MASSUBPROGRAMAS FUNCION";       // ent
    M[27][15] = "MASSUBPROGRAMAS FUNCION";       // dec
    M[27][16] = "MASSUBPROGRAMAS FUNCION";       // car
    M[27][17] = "MASSUBPROGRAMAS FUNCION";       // cad
    M[27][23] = "MASSUBPROGRAMAS PROCEDIMIENTO"; // vac
    M[27][56] = "&";                             // epsilon para $
    
    // MASSUBPROGRAMAS
    M[28][13] = "MASSUBPROGRAMAS FUNCION";       // log
    M[28][14] = "MASSUBPROGRAMAS FUNCION";       // ent
    M[28][15] = "MASSUBPROGRAMAS FUNCION";       // dec
    M[28][16] = "MASSUBPROGRAMAS FUNCION";       // car
    M[28][17] = "MASSUBPROGRAMAS FUNCION";       // cad
    M[28][23] = "MASSUBPROGRAMAS PROCEDIMIENTO"; // vac
    M[28][56] = "&";                             // epsilon para $
    
    // FUNCION -> TIPO id ( PARAMETROS ) { INSTRUCCIONES }
    M[29][13] = "} INSTRUCCIONES { ) PARAMETROS ( id TIPO";
    M[29][14] = "} INSTRUCCIONES { ) PARAMETROS ( id TIPO";
    M[29][15] = "} INSTRUCCIONES { ) PARAMETROS ( id TIPO";
    M[29][16] = "} INSTRUCCIONES { ) PARAMETROS ( id TIPO";
    M[29][17] = "} INSTRUCCIONES { ) PARAMETROS ( id TIPO";
    
    // PROCEDIMIENTO -> vac id ( PARAMETROS ) { INSTRUCCIONES }
    M[30][23] = "} INSTRUCCIONES { ) PARAMETROS ( id vac";
    
    // PARAMETROS
    M[31][3] = "&";   // epsilon para )
    M[31][13] = "MASPARAMETROS id TIPO";    // log
    M[31][14] = "MASPARAMETROS id TIPO";    // ent
    M[31][15] = "MASPARAMETROS id TIPO";    // dec
    M[31][16] = "MASPARAMETROS id TIPO";    // car
    M[31][17] = "MASPARAMETROS id TIPO";    // cad
    
    // MASPARAMETROS
    M[32][3] = "&";   // epsilon para )
    M[32][18] = "MASPARAMETROS id TIPO ,";  // ,
    
    // INSTRUCCIONES
    M[33][5] = "&";    // epsilon para }
    M[33][6] = "MASINSTRUCCIONES INSTRUCCION";   // permanente
    M[33][7] = "MASINSTRUCCIONES INSTRUCCION";   // id
    M[33][13] = "MASINSTRUCCIONES INSTRUCCION";  // log
    M[33][14] = "MASINSTRUCCIONES INSTRUCCION";  // ent
    M[33][15] = "MASINSTRUCCIONES INSTRUCCION";  // dec
    M[33][16] = "MASINSTRUCCIONES INSTRUCCION";  // car
    M[33][17] = "MASINSTRUCCIONES INSTRUCCION";  // cad
    M[33][24] = "MASINSTRUCCIONES INSTRUCCION";  // dev
    M[33][25] = "MASINSTRUCCIONES INSTRUCCION";  // rlec
    M[33][28] = "MASINSTRUCCIONES INSTRUCCION";  // resc
    M[33][32] = "MASINSTRUCCIONES INSTRUCCION";  // cond
    M[33][34] = "MASINSTRUCCIONES INSTRUCCION";  // mientras
    M[33][35] = "MASINSTRUCCIONES INSTRUCCION";  // porcada
    
    // MASINSTRUCCIONES
    M[34][5] = "&";    // epsilon para }
    M[34][6] = "MASINSTRUCCIONES INSTRUCCION";   // permanente
    M[34][7] = "MASINSTRUCCIONES INSTRUCCION";   // id
    M[34][13] = "MASINSTRUCCIONES INSTRUCCION";  // log
    M[34][14] = "MASINSTRUCCIONES INSTRUCCION";  // ent
    M[34][15] = "MASINSTRUCCIONES INSTRUCCION";  // dec
    M[34][16] = "MASINSTRUCCIONES INSTRUCCION";  // car
    M[34][17] = "MASINSTRUCCIONES INSTRUCCION";  // cad
    M[34][24] = "MASINSTRUCCIONES INSTRUCCION";  // dev
    M[34][25] = "MASINSTRUCCIONES INSTRUCCION";  // rlec
    M[34][28] = "MASINSTRUCCIONES INSTRUCCION";  // resc
    M[34][32] = "MASINSTRUCCIONES INSTRUCCION";  // cond
    M[34][34] = "MASINSTRUCCIONES INSTRUCCION";  // mientras
    M[34][35] = "MASINSTRUCCIONES INSTRUCCION";  // porcada
    
    // INSTRUCCION
    M[35][6] = "DECLARACIONSINTIPO";             // permanente
    M[35][7] = "INSTRUCCIONID id";               // id
    M[35][13] = "DECLARACIONSINTIPO";            // log
    M[35][14] = "DECLARACIONSINTIPO";            // ent
    M[35][15] = "DECLARACIONSINTIPO";            // dec
    M[35][16] = "DECLARACIONSINTIPO";            // car
    M[35][17] = "DECLARACIONSINTIPO";            // cad
    M[35][24] = "; VALOR dev";                   // dev
    M[35][25] = "INSTRLECTURA";                  // rlec
    M[35][28] = "INSTRESCRITURA";                // resc
    M[35][32] = "INSTRCONDICIONAL";              // cond
    M[35][34] = "INSTRBUCLE";                    // mientras
    M[35][35] = "INSTRBUCLE";                    // porcada
    
    // INSTRUCCIONID
    M[36][2] = "INSTRLLAMADA";      // (
    M[36][7] = "INSTRCLASE";        // id
    M[36][9] = "INSTRASIGNACION";   // [
    M[36][19] = "INSTRASIGNACION";  // =
    M[36][27] = "INSTRCLASE";       // .
    M[36][30] = "INCREMENTO";       // +=
    M[36][31] = "INCREMENTO";       // -=
    
    // INSTRASIGNACION -> TIPOASIGNACION ;
    M[37][9] = "; TIPOASIGNACION";   // [
    M[37][19] = "; TIPOASIGNACION";  // =
    
    // TIPOASIGNACION
    M[38][9] = "ASIGNACIONVECTORPOS";   // [
    M[38][19] = "ASIGNACIONSIMPLE";     // =
    
    // ASIGNACIONSIMPLE -> = VALOR
    M[39][19] = "VALOR =";
    
    // ASIGNACIONVECTORPOS -> [ ent_const ] = VALOR
    M[40][9] = "VALOR = ] ent_const [";
    
    // INSTRLECTURA -> rlec <- id ATRIBUTOCLASE ;
    M[41][25] = "; ATRIBUTOCLASE id <- rlec";
    
    // ATRIBUTOCLASE
    M[42][8] = "&";     // epsilon para ;
    M[42][9] = "] ent_const [";  // [
    M[42][27] = "id ."; // .
    
    // INSTRESCRITURA -> resc -> VALOR ;
    M[43][28] = "; VALOR -> resc";
    
    // INSTRLLAMADA -> LLAMADAPROCEDIMIENTO ;
    M[44][2] = "; LLAMADAPROCEDIMIENTO";
    
    // LLAMADAPROCEDIMIENTO -> ( ARGUMENTOS )
    M[45][2] = ") ARGUMENTOS (";
    
    // INSTRCLASE
    M[46][7] = "CREAROBJETO";       // id
    M[46][27] = "ACCESOMIEMBRO";    // .
    
    // CREAROBJETO -> id = crear id ( ARGUMENTOS ) ;
    M[47][7] = "; ) ARGUMENTOS ( id crear = id";
    
    // ACCESOMIEMBRO -> . id ( ARGUMENTOS ) ;
    M[48][27] = "; ) ARGUMENTOS ( id .";
    
    // ARGUMENTOS
    M[49][2] = "MASARGUMENTOS VALOR";   // (
    M[49][3] = "&";                     // epsilon para )
    M[49][7] = "MASARGUMENTOS VALOR";   // id
    M[49][10] = "MASARGUMENTOS VALOR";  // ent_const
    M[49][37] = "MASARGUMENTOS VALOR";  // cad_const
    M[49][38] = "MASARGUMENTOS VALOR";  // car_const
    M[49][39] = "MASARGUMENTOS VALOR";  // dec_const
    M[49][40] = "MASARGUMENTOS VALOR";  // verdad
    M[49][41] = "MASARGUMENTOS VALOR";  // falso
    
    // MASARGUMENTOS
    M[50][3] = "&";                     // epsilon para )
    M[50][18] = "MASARGUMENTOS VALOR ,"; // ,
    
    // INCREMENTO
    M[51][30] = "; +=";     // +=
    M[51][31] = "; -=";     // -=
    
    // INSTRCONDICIONAL -> cond ( VALOR ) { INSTRUCCIONES } PARTEELSE ;
    M[52][32] = "; PARTEELSE } INSTRUCCIONES { ) VALOR ( cond";
    
    // PARTEELSE
    M[53][8] = "&";     // epsilon para ;
    M[53][33] = "} INSTRUCCIONES { nocond";     // nocond
    
    // INSTRBUCLE
    M[54][34] = "BUCLEMIENTRAS";    // mientras
    M[54][35] = "BUCLEPARA";        // porcada
    
    // BUCLEMIENTRAS -> mientras ( VALOR ) { INSTRUCCIONES } ;
    M[55][34] = "; } INSTRUCCIONES { ) VALOR ( mientras";
    
    // BUCLEPARA -> porcada ( PARAMETROSPARA ) { INSTRUCCIONES } ;
    M[56][35] = "; } INSTRUCCIONES { ) PARAMETROSPARA ( porcada";
    
    // PARAMETROSPARA -> id = ent_const , id OPERADOR_RELACIONAL ent_const , id PASO
    M[57][7] = "PASO id , ent_const OPERADOR_RELACIONAL id , ent_const = id";
    
    // PASO
    M[58][19] = "ent_constero OPERADOR id =";   // =
    M[58][30] = "+=";                           // +=
    M[58][31] = "-=";                           // -=
    
    // VALOR
    M[59][2] = "EXP_LOGICA";        // (
    M[59][7] = "EXP_LOGICA";        // id
    M[59][10] = "EXP_LOGICA";       // ent_const
    M[59][37] = "cad_const";        // cad_const
    M[59][38] = "car_const";        // car_const
    M[59][39] = "EXP_LOGICA";       // dec_const
    M[59][40] = "EXP_LOGICA";       // verdad
    M[59][41] = "EXP_LOGICA";       // falso
    
    // EXP_LOGICA -> EXP_RELACIONAL EXP_LOGICA_PRIMA
    M[60][2] = "EXP_LOGICA_PRIMA EXP_RELACIONAL";   // (
    M[60][7] = "EXP_LOGICA_PRIMA EXP_RELACIONAL";   // id
    M[60][10] = "EXP_LOGICA_PRIMA EXP_RELACIONAL";  // ent_const
    M[60][39] = "EXP_LOGICA_PRIMA EXP_RELACIONAL";  // dec_const
    M[60][40] = "EXP_LOGICA_PRIMA EXP_RELACIONAL";  // verdad
    M[60][41] = "EXP_LOGICA_PRIMA EXP_RELACIONAL";  // falso
    
    // EXP_LOGICA_PRIMA
    M[61][3] = "&";     // epsilon para )
    M[61][5] = "&";     // epsilon para }
    M[61][8] = "&";     // epsilon para ;
    M[61][18] = "&";    // epsilon para ,
    M[61][42] = "EXP_LOGICA_PRIMA EXP_RELACIONAL OPERADOR_LOGICO";  // yy
    M[61][43] = "EXP_LOGICA_PRIMA EXP_RELACIONAL OPERADOR_LOGICO";  // oo
    
    // EXP_RELACIONAL -> EXP_ARITMETICA EXP_RELACIONAL_PRIMA
    M[62][2] = "EXP_RELACIONAL_PRIMA EXP_ARITMETICA";   // (
    M[62][7] = "EXP_RELACIONAL_PRIMA EXP_ARITMETICA";   // id
    M[62][10] = "EXP_RELACIONAL_PRIMA EXP_ARITMETICA";  // ent_const
    M[62][39] = "EXP_RELACIONAL_PRIMA EXP_ARITMETICA";  // dec_const
    M[62][40] = "EXP_RELACIONAL_PRIMA EXP_ARITMETICA";  // verdad
    M[62][41] = "EXP_RELACIONAL_PRIMA EXP_ARITMETICA";  // falso
    
    // EXP_RELACIONAL_PRIMA
    M[63][3] = "&";     // epsilon para )
    M[63][5] = "&";     // epsilon para }
    M[63][8] = "&";     // epsilon para ;
    M[63][18] = "&";    // epsilon para ,
    M[63][42] = "&";    // epsilon para yy
    M[63][43] = "&";    // epsilon para oo
    M[63][44] = "EXP_ARITMETICA OPERADOR_RELACIONAL";   // :=
    M[63][45] = "EXP_ARITMETICA OPERADOR_RELACIONAL";   // %=
    M[63][46] = "EXP_ARITMETICA OPERADOR_RELACIONAL";   // <
    M[63][47] = "EXP_ARITMETICA OPERADOR_RELACIONAL";   // >
    M[63][48] = "EXP_ARITMETICA OPERADOR_RELACIONAL";   // <=
    M[63][49] = "EXP_ARITMETICA OPERADOR_RELACIONAL";   // >=
    
    // EXP_ARITMETICA -> TERMINO EXP_ARITMETICA_PRIMA
    M[64][2] = "EXP_ARITMETICA_PRIMA TERMINO";   // (
    M[64][7] = "EXP_ARITMETICA_PRIMA TERMINO";   // id
    M[64][10] = "EXP_ARITMETICA_PRIMA TERMINO";  // ent_const
    M[64][39] = "EXP_ARITMETICA_PRIMA TERMINO";  // dec_const
    M[64][40] = "EXP_ARITMETICA_PRIMA TERMINO";  // verdad
    M[64][41] = "EXP_ARITMETICA_PRIMA TERMINO";  // falso
    
    // EXP_ARITMETICA_PRIMA
    M[65][3] = "&";     // epsilon para )
    M[65][5] = "&";     // epsilon para }
    M[65][8] = "&";     // epsilon para ;
    M[65][18] = "&";    // epsilon para ,
    M[65][42] = "&";    // epsilon para yy
    M[65][43] = "&";    // epsilon para oo
    M[65][44] = "&";    // epsilon para :=
    M[65][45] = "&";    // epsilon para %=
    M[65][46] = "&";    // epsilon para <
    M[65][47] = "&";    // epsilon para >
    M[65][48] = "&";    // epsilon para <=
    M[65][49] = "&";    // epsilon para >=
    M[65][50] = "EXP_ARITMETICA_PRIMA TERMINO OPERADOR";    // -
    M[65][51] = "EXP_ARITMETICA_PRIMA TERMINO OPERADOR";    // *
    M[65][52] = "EXP_ARITMETICA_PRIMA TERMINO OPERADOR";    // +
    M[65][53] = "EXP_ARITMETICA_PRIMA TERMINO OPERADOR";    // /
    M[65][54] = "EXP_ARITMETICA_PRIMA TERMINO OPERADOR";    // **
    M[65][55] = "EXP_ARITMETICA_PRIMA TERMINO OPERADOR";    // /*
    
    // TERMINO
    M[66][2] = ") EXP_LOGICA (";        // (
    M[66][7] = "TERMINOID id";          // id
    M[66][10] = "CONSTANTES";           // ent_const
    M[66][39] = "CONSTANTES";           // dec_const
    M[66][40] = "CONSTANTES";           // verdad
    M[66][41] = "CONSTANTES";           // falso
    
    // TERMINOID
    M[67][2] = "LLAMADA_FUNCION";       // (
    M[67][3] = "&";     // epsilon para )
    M[67][5] = "&";     // epsilon para }
    M[67][8] = "&";     // epsilon para ;
    M[67][9] = "] ent_const [";  // [
    M[67][18] = "&";    // epsilon para ,
    M[67][27] = "LLAMADA_FUNCION_CLASE";    // .
    M[67][42] = "&";    // epsilon para yy
    M[67][43] = "&";    // epsilon para oo
    M[67][44] = "&";    // epsilon para :=
    M[67][45] = "&";    // epsilon para %=
    M[67][46] = "&";    // epsilon para <
    M[67][47] = "&";    // epsilon para >
    M[67][48] = "&";    // epsilon para <=
    M[67][49] = "&";    // epsilon para >=
    M[67][50] = "&";    // epsilon para -
    M[67][51] = "&";    // epsilon para *
    M[67][52] = "&";    // epsilon para +
    M[67][53] = "&";    // epsilon para /
    M[67][54] = "&";    // epsilon para **
    M[67][55] = "&";    // epsilon para /*
    
    // LLAMADA_FUNCION -> ( ARGUMENTOS )
    M[68][2] = ") ARGUMENTOS (";
    
    // LLAMADA_FUNCION_CLASE -> . id ESMETODO
    M[69][27] = "ESMETODO id .";
    
    // ESMETODO
    M[70][2] = ") ARGUMENTOS (";    // (
    M[70][3] = "&";     // epsilon para )
    M[70][5] = "&";     // epsilon para }
    M[70][8] = "&";     // epsilon para ;
    M[70][18] = "&";    // epsilon para ,
    M[70][42] = "&";    // epsilon para yy
    M[70][43] = "&";    // epsilon para oo
    M[70][44] = "&";    // epsilon para :=
    M[70][45] = "&";    // epsilon para %=
    M[70][46] = "&";    // epsilon para <
    M[70][47] = "&";    // epsilon para >
    M[70][48] = "&";    // epsilon para <=
    M[70][49] = "&";    // epsilon para >=
    M[70][50] = "&";    // epsilon para -
    M[70][51] = "&";    // epsilon para *
    M[70][52] = "&";    // epsilon para +
    M[70][53] = "&";    // epsilon para /
    M[70][54] = "&";    // epsilon para **
    M[70][55] = "&";    // epsilon para /*
    
    // CONSTANTES
    M[71][10] = "ent_const";    // ent_const
    M[71][39] = "dec_const";    // dec_const
    M[71][40] = "verdad";       // verdad
    M[71][41] = "falso";        // falso
    
    // OPERADOR_LOGICO
    M[72][42] = "yy";   // yy
    M[72][43] = "oo";   // oo
    
    // OPERADOR_RELACIONAL
    M[73][44] = ":=";   // :=
    M[73][45] = "%=";   // %=
    M[73][46] = "<";    // <
    M[73][47] = ">";    // >
    M[73][48] = "<=";   // <=
    M[73][49] = ">=";   // >=
    
    // OPERADOR
    M[74][50] = "-";    // -
    M[74][51] = "*";    // *
    M[74][52] = "+";    // +
    M[74][53] = "/";    // /
    M[74][54] = "**";   // **
    M[74][55] = "/*";   // /*
}
int PARSER::TERMINAL(string car) {
    for(int j = 1; j < 80; j++) {
        if(car == vt[j]) {
            return 1;
        }
    }
    return 0;
}
int PARSER::INTERSECCION(string XX, string ae, string &produccion) {
    int j, x = 0, y = 0;																																																				
    for(j = 1; j <= 80; j++) {
        if(!ae.compare(M[0][j])) { 
            x = j;
            break;
        } 
    }
    for(j = 1; j <= 80; j++) {
        if(!XX.compare(M[j][0])) {
            y = j;
            break;
        }
    }
    if(x == 0 || y == 0) return 0;
    else if(!M[y][x].compare(" ")) return 0;
    else { 
        produccion = M[y][x]; 
        return 1;
    } 
}
string PARSER::RETPILA() {
    string CadPila = "";
    for(int j = 0; j < i; j++) CadPila = CadPila + pila[j] + " ";
    return CadPila;
}
void PARSER::EMPILAR(string produccion) {
    int k = i;
    pila[i] = "";
    for(int j = 0; j < static_cast<int>(produccion.length()); j++)
        if(produccion.at(j) != ' ') { 
            pila[i] = pila[i] + produccion.at(j); 
        }
        else {  
            i++; 
            pila[i] = ""; 
            k = i;		 
        } 
    if(k == i) i++;  
}
void PARSER::SINTACTICO() {
    int ite = 0;
    LEXICO lex;
    string XX, produccion; 
    ofstream archivoLog("PilaLogs.txt");
    if (!archivoLog.is_open()) {
        cout << "\nError: No se pudo crear el archivo PilaLogs.txt" << endl;
        return;
    }
    archivoLog << "======================================================================" << endl;
    archivoLog << "                    REGISTRO COMPLETO DEL ANALISIS SINTACTICO" << endl;
    archivoLog << "======================================================================" << endl;
    archivoLog << "FORMATO: PASO:\t\tPILA_COMPLETA\t\tCADENA_ENTRADA\t\tACCION" << endl;
    archivoLog << "======================================================================" << endl << endl;
    cout << "\n" << string(70, '=');
    cout << "\n COMPILADOR RAIZCODE - ANALISIS SINTACTICO ";
    cout << "\n" << string(70, '=');
    lex.LECTURA();
    t = lex.scanner();
    mostrarCabeceraDebug();
    do {
        ite++;
        XX = pila[i-1]; 
        string pilaCompleta = obtenerPilaCompleta();
        string cadenaEntrada = lex.RETENTRADA();
        string accion = "";
        string entradaCorta = cadenaEntrada;
        if(entradaCorta.length() > 18) {
            entradaCorta = entradaCorta.substr(0, 15) + "...";
        }
        string pilaFormateada = formatearPila();
        if(pilaFormateada.length() > 28) {
            pilaFormateada = pilaFormateada.substr(0, 25) + "...";
        }
        string cimaPila = mostrarCimaPila();
        if(cimaPila.length() > 18) {
            cimaPila = cimaPila.substr(0, 15) + "...";
        }
        cout << "\n| " << setw(4) << ite << " | " 
             << setw(20) << left << cimaPila << " | " 
             << setw(30) << left << pilaFormateada << " | " 
             << setw(20) << left << entradaCorta << " | " 
             << setw(15) << left << lex.ae(t) << " | ";
        if(TERMINAL(XX)) {
            if(!XX.compare(lex.ae(t))) { 
                accion = "MATCH! (" + XX + " = " + lex.ae(t) + ")";
                cout << " " << accion;
                string accionSemantica = revisarSemantica(XX, "", lex, t);
                cout << accionSemantica;
                escribirEnLog(archivoLog, ite, pilaCompleta, cadenaEntrada, accion + accionSemantica);
                i = i - 1; 
                lex.MOVER();
                t = lex.scanner();	
            } 
            else {  
                accion = "ERROR MATCH - Se esperaba '" + XX + "' pero se encontro '" + lex.ae(t) + "'";
                cout << " " << accion;
                escribirEnLog(archivoLog, ite, pilaCompleta, cadenaEntrada, accion);
                cout << "\n" << string(120, '-');
                cout << "\n ERROR: Se esperaba '" << XX << "' pero se encontro '" << lex.ae(t) << "'";
                archivoLog.close(); 
                error();
            }
        }
        else {
            if (INTERSECCION(XX, lex.ae(t), produccion)) {
                accion = "Empilar " + XX + " -> " + produccion;
                cout << accion;
                string accionSemantica = revisarSemantica(XX, produccion, lex, t);
                cout << accionSemantica;
                escribirEnLog(archivoLog, ite, pilaCompleta, cadenaEntrada, accion + accionSemantica);
                i = i - 1;   
                if(produccion.compare("&")) {
                    EMPILAR(produccion);
                } else {
                    cout << " [EPSILON]";
                }
            }
            else {  
                accion = "ERROR REGLA - No hay regla para " + XX + " con token " + lex.ae(t);
                cout << " " << accion;
                escribirEnLog(archivoLog, ite, pilaCompleta, cadenaEntrada, accion);
                cout << "\n" << string(120, '-');
                cout << "\n ERROR: No hay regla para " + XX + " con token " + lex.ae(t);
                archivoLog.close(); 
                error();
            }
        }
    } while(XX.compare("$"));
    archivoLog << endl << "======================================================================" << endl;
    archivoLog << "ANALISIS SINTACTICO COMPLETADO EXITOSAMENTE" << endl;
    archivoLog << "Total de pasos ejecutados: " << ite << endl;
    archivoLog << "======================================================================" << endl;
    archivoLog.close();
    cout << "\n" << string(100, '=');
    cout << "\n ANALISIS SINTACTICO EXITOSO ! ";
    cout << "\n El codigo RaizCode es sintacticamente valido.";
    cout << "\n Total de pasos: " << ite;
    cout << "\n Archivo PilaLogs.txt generado correctamente.";
    cout << "\n" << string(100, '=');
    mostrarTablaSimbolos();
    guardarTablaSimbolos();
    cout << "\n\nArchivo TablaSimbolos.txt generado correctamente.";
    mostrarTablaSimbolosSimples();
    guardarTablaSimbolosSimples();
    cout << "\n\nArchivo TablaSimbolosSimples.txt generado correctamente.";
    cout << "\n\nPresiona cualquier tecla para continuar...";
    getch();
}
int main() {
    cout << "\n" << string(50, '=');
    cout << "\n COMPILADOR RAIZCODE v1.0 ";
    cout << "\n" << string(50, '=');
    PARSER p;
    p.SINTACTICO();
    cout << "\n\nPresiona cualquier tecla para salir...";
    getch();
    return 0;
}
