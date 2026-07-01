#include <iostream>
#include <windows.h>
#include <wininet.h>
#include <string>

// Enlazar de forma estática la librería de red de Windows
#pragma comment(lib, "wininet.lib")

using namespace std;

// Función para realizar la petición HTTP GET
string realizarPeticionHTTP(const string& url) {
    string respuesta = "";
    HINTERNET hInternet = InternetOpenA("DevC++_BCV_Client", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    
    if (hInternet) {
        HINTERNET hConnect = InternetOpenUrlA(hInternet, url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0);
        if (hConnect) {
            char buffer[1024];
            DWORD bytesLeidos = 0;
            while (InternetReadFile(hConnect, buffer, sizeof(buffer) - 1, &bytesLeidos) && bytesLeidos > 0) {
                buffer[bytesLeidos] = '\0';
                respuesta += buffer;
            }
            InternetCloseHandle(hConnect);
        }
        InternetCloseHandle(hInternet);
    }
    return respuesta;
}

// Función básica para extraer un valor del JSON devuelto
string extraerValorJSON(const string& json, const string& clave) {
    size_t posicionClave = json.find("\"" + clave + "\"");
    if (posicionClave == string::npos) return "No encontrado";

    // Buscar los dos puntos ':' después de la clave
    size_t posicionDosPuntos = json.find(":", posicionClave);
    
    // Buscar donde empieza el valor numérico o texto
    size_t inicioValor = json.find_first_not_of(" \t\n\r\"", posicionDosPuntos + 1);
    
    // Buscar el fin del valor (hasta la coma o llave de cierre)
    size_t finValor = json.find_first_of(",}", inicioValor);
    
    string resultado = json.substr(inicioValor, finValor - inicioValor);
    
    // Limpiar comillas si quedaron remanentes
    if (!resultado.empty() && resultado.back() == '"') resultado.pop_back();
    
    return resultado;
}

int main() {
    // Configurar consola para mostrar caracteres especiales e internacionales de forma correcta
    setlocale(LC_ALL, "spanish");
    
    // Endpoint oficial para la tasa del Dólar BCV
    string urlAPI = "https://dolarapi.com";
    
    cout << "Conectando con DolarApi para obtener tasa BCV..." << endl;
    string jsonRespuesta = realizarPeticionHTTP(urlAPI);
    
    if (jsonRespuesta.empty()) {
        cerr << "Error: No se pudo conectar con el servidor de la API." << endl;
        return 1;
    }
    
    // Parsear campos específicos del JSON de forma nativa
    string moneda = extraerValorJSON(jsonRespuesta, "moneda");
    string precio = extraerValorJSON(jsonRespuesta, "promedio");
    string fechaActualizacion = extraerValorJSON(jsonRespuesta, "fechaActualizacion");
    
    // Mostrar resultados en pantalla
    cout << "\n=======================================" << endl;
    cout << "     TASA OFICIAL BANCO CENTRAL        " << endl;
    cout << "=======================================" << endl;
    cout << "Moneda de cambio: " << moneda << endl;
    cout << "Valor Promedio:   " << precio << " VES" << endl;
    cout << "Última Actualización: " << fechaActualizacion << endl;
    cout << "=======================================" << endl;
    
    system("pause");
    return 0;
}
