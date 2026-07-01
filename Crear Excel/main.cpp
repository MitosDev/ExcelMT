#include "funciones.h"

using namespace std;

int main(){
	time_t ahora = time(nullptr);
	tm* now = localtime(&ahora);
	int anio = now->tm_year + 1900;
	int mes = now->tm_mon + 1;
	int dia = now->tm_mday;
	
	
	//cout<<"Ano: " << anio << " Mes: " << mes << " Dia: " << dia << endl; Línea inútil, comprobación de fecha
	
	ifstream origen("CUADRE DE CAJA ORIGINAL NUEVO.xlsx", ios::in | ios::binary);
	ofstream destino("COPIA - CUADRE DE CAJA ORIGINAL NUEVO.xlsx", ios::out | ios::binary);
	
	if (origen && destino){
		destino << origen.rdbuf();
		origen.close();
		destino.close();
	
		string NuevoNombre;
		if (dia < 10){
			if (mes >= 10){
				NuevoNombre = "VENTA 0" + to_string(dia) + to_string(mes) + to_string(anio);
			} else {
				NuevoNombre = "VENTA 0" + to_string(dia) + "0" + to_string(mes) + to_string(anio);
			}
		} else{
			if ( mes < 10){
				NuevoNombre = "VENTA " + to_string(dia) + "0" + to_string(mes) + to_string(anio);
			} else {
				NuevoNombre = "VENTA " + to_string(dia) + to_string(mes) + to_string(anio);
			}
		};
		NuevoNombre += ".xlsx";
		if(rename("COPIA - CUADRE DE CAJA ORIGINAL NUEVO.xlsx", NuevoNombre.c_str()) == 0){
			cout << "Archivo creado exitosamente." << endl;
			setNuevoNombre(NuevoNombre);
		} else {
			perror("Error al renombrar/mover");
			remove("COPIA - CUADRE DE CAJA ORIGINAL NUEVO.xlsx");
		}
	} else{
		cerr << "Error al abrir los archivos para copiar." << endl;
	}
	
	system("PAUSE");
	return 0;
}