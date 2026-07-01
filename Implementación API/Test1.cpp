#include <iostream>
#include <windows.h>
#include <wininet.h>
#include <string>

#pragma comment(lib, "wininet.lib")

using namespace std;

// Función segura de lectura HTTP
string realizarPeticionHTTP(const string& url) {
    string respuesta = "";
    HINTERNET hInternet = InternetOpenA("DevC++_BCV_Client", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
    
    if (hInternet) {
        // Configurado para ignorar cookies locales y forzar recarga limpia desde el servidor
        HINTERNET hConnect = InternetOpenUrlA(hInternet, url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE, 0);
        if (hConnect) {
            char buffer[1024]; // Búfer de lectura intermedio expandido
            DWORD bytesLeidos = 0;
            
            while (InternetReadFile(hConnect, buffer, sizeof(buffer) - 1, &bytesLeidos) && bytesLeidos > 0) {
                buffer[bytesLeidos] = '\0';
                respuesta.append(buffer, bytesLeidos);
            }
            InternetCloseHandle(hConnect);
        }
        InternetCloseHandle(hInternet);
    }
    return respuesta;
}

// Extractor nativo de valores JSON
string extraerValorJSON(const string& json, const string& clave) {
    size_t posicionClave = json.find("\"" + clave + "\"");
    if (posicionClave == string::npos) return "No encontrado";

    size_t posicionDosPuntos = json.find(":", posicionClave);
    size_t inicioValor = json.find_first_not_of(" \t\n\r\"", posicionDosPuntos + 1);
    size_t finValor = json.find_first_of(",}", inicioValor);
    
    string resultado = json.substr(inicioValor, finValor - inicioValor);
    if (!resultado.empty() && resultado.back() == '"') resultado.pop_back();
    
    return resultado;
}

int main() {
    // Forzar la consola de Windows a renderizar fuentes e internacionalización UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    // ENDPOINT ACTUALIZADO: Subdominio regional oficial para Venezuela
    string urlAPI = "https://ve.dolarapi.com/v1/dolares/oficial";
    
    cout << "Conectando con DolarApi (ve.dolarapi.com)..." << endl;
    string jsonRespuesta = realizarPeticionHTTP(urlAPI);
    
    if (jsonRespuesta.empty()) {
        cerr << "Error crítico: No hubo respuesta del servidor de red." << endl;
        system("pause");
        return 1;
    }
    
    // Extraer campos del JSON recibido
    string moneda = extraerValorJSON(jsonRespuesta, "moneda");
    string precio = extraerValorJSON(jsonRespuesta, "promedio");
    string fechaActualizacion = extraerValorJSON(jsonRespuesta, "fechaActualizacion");
    
    // VALIDACIÓN INTERNA: Si el parseo falla, depuramos mostrando la respuesta cruda
    if (moneda == "No encontrado" || precio == "No encontrado") {
        cout << "\n[!] Advertencia: Estructura JSON inesperada o denegada por el servidor." << endl;
        cout << "Respuesta cruda del servidor para depurar:\n" << jsonRespuesta << endl;
        cout << "=======================================" << endl;
        system("pause");
        return 1;
    }
    
    if (fechaActualizacion.length() > 10) {
        fechaActualizacion = fechaActualizacion.substr(0, 10);
    }
    
    cout << "\n=======================================" << endl;
    cout << "     TASA OFICIAL BANCO CENTRAL        " << endl;
    cout << "=======================================" << endl;
    cout << "Moneda de cambio: " << moneda << endl;
    cout << "Valor Promedio:   " << precio << " VES" << endl;
    cout << "Última Actualizacion: " << fechaActualizacion << endl;
    cout << "=======================================" << endl;
    
    system("pause");
    return 0;
}
