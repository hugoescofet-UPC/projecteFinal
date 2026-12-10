#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <stdlib.h>
using namespace std;


// Publicacion y sus tipos (Polimorfismo)
class Publicacion {
protected:
	int likes;
	string fecha;
public:
	explicit Publicacion(int likesI, string fechaI) :
		likes(likesI), fecha(fechaI) {
	}
	virtual void getDatos() const = 0;
};

class Estado : public Publicacion {
private:
	int caracteres;
public:
	explicit Estado(int likesI, string fechaI, int caracteresI) : Publicacion(likesI, fechaI), caracteres(caracteresI) {}

	void getDatos() const override {
		cout << "Caracteres: " << caracteres << "\nLikes: " << likes << "\t" << fecha << endl;
	}
};

class Historia : public Publicacion {
private:
	int duracion;
	string musica;
public:
	explicit Historia(int likesI, string fechaI, int duracionI, string musicaI) : Publicacion(likesI, fechaI), duracion(duracionI), musica(musicaI) {}

	void getDatos() const override {
		cout << "Musica: " << musica << "\nLikes: " << likes << "\tDuracion: " << duracion << "\t" << fecha << endl;
	}
};

class Carrusel : public Publicacion {
private:
	int cantidad;
	string hashtags;
public:
	explicit Carrusel(int likesI, string fechaI, int cantidadI, string hashtagsI) : Publicacion(likesI, fechaI), cantidad(cantidadI), hashtags(hashtagsI) {}

	void getDatos() const override {
		cout << "Cantidad: " << cantidad << "\nLikes: " << likes << "\t" << fecha << "\n" << hashtags << endl;
	}
};


class Perfil {
private:
	string nombre;
	int seguidores;
	int seguidos;
	vector <Estado> estados; //COMPOS 1:N
	vector <Historia> historias;
	vector <Carrusel> carruseles;
public:
	explicit Perfil(string nombreI = "undefined", int seguidoresI = 0, int seguidosI = 0) : nombre(nombreI), seguidores(seguidoresI), seguidos(seguidosI) {}

	~Perfil() { cout << "Se ha eliminado el perfil " << nombre << " y sus publicaciones." << endl; }

	string getNombre() const { return nombre; }
	int getSeguidores() const { return seguidores; }
	int getSeguidos() const { return seguidos; }

	void cambiarNombre(string nuevoNombre) { nombre = nuevoNombre; }

	void consultarPublicacion(const Publicacion& publi) const {
		publi.getDatos();
	} //ASOCIACION y referencia?

	void añadirEstado(int likesP, string fechaP, int caracteresP)
	{
		estados.emplace_back(likesP, fechaP, caracteresP);
	}

	void añadirHistoria(int likesP, string fechaP, int duracionP, string musicaP)
	{
		historias.emplace_back(likesP, fechaP, duracionP, musicaP);
	}

	void añadirCarrusel(int likesP, string fechaP, int cantidadP, string hashtagsP)
	{
		carruseles.emplace_back(likesP, fechaP, cantidadP, hashtagsP);
	}

	void eliminarPublicaciones() {
		estados.clear();
		historias.clear();
		carruseles.clear();
		cout << "Se han eliminado todas las publicaciones." << endl;
	}

	void mostrarPublicaciones() const {
		for (const auto& e : estados) {
			cout << "Estado" << endl;
			cout << "- ";
			e.getDatos();
		}
		for (const auto& h : historias) {
			cout << "Historia" << endl;
			cout << "- ";
			h.getDatos();
		}
		for (const auto& c : carruseles) {
			cout << "Carrusel" << endl;
			cout << "- ";
			c.getDatos();
		}
	}

};


class Usuario {
private:
	string correo;
	string ubicacion;
	vector <Perfil> perfiles; //COMPO 1:N
public:
	explicit Usuario(string correoI, string ubicacionI, string nombreI, int seguidoresI, int seguidosI) : correo(correoI), ubicacion(ubicacionI) {
		perfiles.emplace_back(nombreI, seguidoresI, seguidosI);
	}

	~Usuario() { cout << "Se ha eliminado el usuario y sus perfiles." << endl; }

	string getCorreo() const { return correo; }
	string getUbicacion() const { return ubicacion; }

	void añadirPerfil(string nombreP, int seguidoresP, int seguidosP)
	{
		perfiles.emplace_back(nombreP, seguidoresP, seguidosP);
	}

	string getNomPerfil(int perfilP) const
	{
		return perfiles[perfilP].getNombre();
	}

	void cambiarNomPerfil(string nombreP, int perfilP)
	{
		perfiles[perfilP].cambiarNombre(nombreP);
	}

	void publicar(int tipoP, int contenidoP, string stringP, int perfilP)
	{
		int likesTemp = 0;
		string fechaTemp = "2026";

		switch (tipoP)
		{
		case 1:
			perfiles[perfilP].añadirEstado(likesTemp, fechaTemp, contenidoP);
			break;
		case 2:
			perfiles[perfilP].añadirHistoria(likesTemp, fechaTemp, contenidoP, stringP);
			break;
		case 3:
			perfiles[perfilP].añadirCarrusel(likesTemp, fechaTemp, contenidoP, stringP);
			break;
		}
	}

	void eliminarPerfil()
	{
		if (!perfiles.empty()) {
			perfiles.pop_back();
			cout << "Perfiles restantes: " << perfiles.size() << endl;
		}

		else { cout << "No hay perfiles para eliminar" << endl; }
	}

	void listarPerfiles() const {
		for (const auto& p : perfiles) {
			cout << "Perfil" << endl;
			cout << "- " << p.getNombre() << endl;
			cout << "- Seguidores: " << p.getSeguidores() << endl;
			cout << "- Seguidos: " << p.getSeguidos() << endl;
		}
	}

	Perfil& getPerfil(int indice) {
		if (indice >= 0 && indice < perfiles.size()) {
			return perfiles[indice];
		}
		else {
			return perfiles[0];
		}
	}
};


class Comunidad {
private:
	vector <reference_wrapper <Perfil>> perfils; //AGREGACIO 1:N
	reference_wrapper<Perfil> propietario; //AGREGACIO 1:1
public:
	explicit Comunidad(Perfil& propI) : propietario(propI) {}

	~Comunidad() { cout << "Se ha eliminado la comunidad." << endl; }

	void entrarPerfil(Perfil& p) { perfils.push_back(p); }
	void listaPerfiles() const {
		for (const Perfil& p : perfils) {
			cout << "Perfil" << endl;
			cout << "- " << p.getNombre() << endl;
			cout << "- Seguidores: " << p.getSeguidores() << endl;
			cout << "- Seguidos: " << p.getSeguidos() << endl;
		}
	}
	void buscarPerfiles(int minSeguidores) const {
		for (const Perfil& p : perfils) {
			if (p.getSeguidores() >= minSeguidores) {
				cout << "Perfil" << endl;
				cout << "- " << p.getNombre() << endl;
				cout << "- Seguidores: " << p.getSeguidores() << endl;
			}
		}
	}

	void cambiarPropietario(Perfil& nuevoPropietario)
	{
		propietario = nuevoPropietario;
	} //PREGUNTAR

	string getPropietario() const { return propietario.get().getNombre(); }
};


//DESTRUCTORES? usar per altres funcions, passin coses, n perfils
//Constructores, minimo, no negativos




void imprimirHeader(string titulo) {
	cout << "\t\t\t" << titulo << "\n-------------------------------------------------------" << endl;
}

// Registro subfunciones
string registrarCorreo() {
	system("cls");
	string correoTemp;
	imprimirHeader("Registrar > Correo");
	cout << "\nBienvenid@,\nIntroduzca un correo para crear su usuario.\n\nCorreo: " << endl;
	cin >> correoTemp;
	return correoTemp;
}

string registrarUbicacion() {
	system("cls");
	string ubicacionTemp;
	imprimirHeader("Registrar > Ubicacion");
	cout << "\nPara continuar, introduzca su ubicacion.\n\nUbicacion: " << endl;
	cin >> ubicacionTemp;
	return ubicacionTemp;
}

string registrarPerfil() {
	system("cls");
	string perfilTemp;
	imprimirHeader("Registrar > Usuario");
	cout << "\nPara usar esta red social necesita crear un perfil,\nporfavor, introduzca un nombre para su perfil.\n\nNombre: " << endl;
	cin >> perfilTemp;
	return perfilTemp;
}


// Registro
Usuario registrar() {
	string correo = registrarCorreo();
	string ubicacion = registrarUbicacion();
	string perfil = registrarPerfil();
	return Usuario(correo, ubicacion, perfil, 0, 0);
}

string menuCambionom(Usuario user1) {
	system("cls");
	string nomTemp;
	imprimirHeader("Cambiar nombre");
	cout << "\nNombre actual: " << user1.getNomPerfil(0) << endl;
	cout << "\n\nNombre nuevo: " << endl;
	cin >> nomTemp;
	return nomTemp;
}


//Publicar
void publicarEstado(Usuario user1)
{
	system("cls");
	int numChar = 0;
	imprimirHeader("Publicar estado");
	cout << "Introduzca cuantos caracteres va a contener el estado: " << endl;
	cin >> numChar;
	user1.publicar(2, numChar, 0, 0);
}

void publicarHistoria(Usuario user1)
{
	system("cls");
	string nomMusica;
	imprimirHeader("Publicar historia");
	cout << "Introduzca que musica utilizar: " << endl;
	cin >> nomMusica;
	user1.publicar(2, 30, nomMusica, 0);
}

void publicarCarrusel(Usuario user1)
{
	system("cls");
	int numDiapos = 0;
	string hashtags;
	imprimirHeader("Publicar carrusel");
	cout << "Introduzca la cantidad de diapositivas que va a contener el carrusel: " << endl;
	cin >> numDiapos;
	cout << "Introduzca tambien los hashtags: " << endl;
	cin >> hashtags;
	user1.publicar(3, numDiapos, hashtags, 0);
}

void publicarMenu(Usuario user1)
{
	system("cls");
	int opcion = 0;
	imprimirHeader("Publicar");
	cout << "1. Publicar estado" << endl;
	cout << "2. Publicar historia" << endl;
	cout << "3. Publicar carrusel" << endl;
	cout << "4. Salir" << endl;
	do {
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion)
		{
		case 1:
			publicarEstado(user1);
			break;

		case 2:
			publicarHistoria(user1);
			break;

		case 3:
			publicarCarrusel(user1);
			break;

		case 4:
			cout << "Has salido correctamente de este menu." << endl;
			break;

		default:
			cout << "No es una opcion disponible." << endl;
			break;
		}
	} while (opcion != 4);
}


// Perfil
void ejecutarMenuPerfil(Usuario user1) {
	int opcion = 0;
	Estado Bienvenido(100, "2026", 15);

	system("cls");
	imprimirHeader("Perfil");
	cout << user1.getNomPerfil(0) << endl;

	cout << "1. Cambiar nombre" << endl;
	cout << "2. Añadir publicacion" << endl;
	cout << "3. Datos del perfil" << endl;
	cout << "4. Consultar publicacion de bienvenida" << endl;
	cout << "5. Mostrar publicaciones" << endl;
	cout << "6. Eliminar publicaciones" << endl;
	cout << "7. Salir" << endl;

	do {
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion)
		{
		case 1:
			user1.cambiarNomPerfil(menuCambionom(user1), 0);
			break;

		case 2:
			publicarMenu(user1);
			break;

		case 3:
			cout << "Nombre: " << user1.getPerfil(0).getNombre() << "\nSeguidores: " << user1.getPerfil(0).getSeguidores() << "\nSeguidos: " << user1.getPerfil(0).getSeguidos() << endl;
			break;

		case 4:
			user1.getPerfil(0).consultarPublicacion(Bienvenido);
			break;

		case 5:
			user1.getPerfil(0).mostrarPublicaciones();
			break;

		case 6:
			user1.getPerfil(0).eliminarPublicaciones();
			break;

		case 7:
			cout << "Has salido correctamente de este menu." << endl;
			break;

		default:
			cout << "No es una opcion disponible." << endl;
			break;
		}

	} while (opcion != 7);

}




//Variables datos (globales?)
string nomPropTemp;
int sgdrsPropTemp, sgdsPropTemp;


//Función base para pedir datos
void pedirDatos() {
	cout << "Nombre: " << endl;
	cin >> nomPropTemp;
	do {
		cout << "Seguidores: " << endl;
		cin >> sgdrsPropTemp;
	} while (sgdrsPropTemp < 0);
	do {
		cout << "Seguidos: " << endl;
		cin >> sgdsPropTemp;
	} while (sgdsPropTemp < 0);
}


//Comunidad
void menuComunidad() {
	imprimirHeader("Comunidad");
	cout << "1. Nombre del propietario" << endl;
	cout << "2. Cambiar de propietario" << endl;
	cout << "3. Añadir perfiles a la comunidad" << endl;
	cout << "4. Listar perfiles de la comunidad" << endl;
	cout << "5. Buscar perfiles por minimo de seguidores" << endl;
	cout << "6. Salir de este menu" << endl;
}


//Función principal de Comunidad
void ejecutarMenuComunidad() {
	cout << "Datos del propietario inicial:\n";
	pedirDatos();
	Perfil propInicial(nomPropTemp, sgdrsPropTemp, sgdsPropTemp);

	//Variables auxiliares
	Perfil propNuevo;
	Perfil p1Com;
	Perfil p2Com;
	int contadorPerfiles = 0;
	int minSeg;

	Comunidad Com1(propInicial);
	int opcion = 0;

	do {
		menuComunidad();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion) {
		case 1:
			cout << "Nombre del propietario: " << Com1.getPropietario() << endl;
			break;

		case 2:
			pedirDatos();
			propNuevo = Perfil(nomPropTemp, sgdrsPropTemp, sgdsPropTemp);
			Com1.cambiarPropietario(propNuevo);
			break;

		case 3:
			if (contadorPerfiles == 0) {
				pedirDatos();
				p1Com = Perfil(nomPropTemp, sgdrsPropTemp, sgdsPropTemp);
				Com1.entrarPerfil(p1Com);
				contadorPerfiles++;
			}

			else if (contadorPerfiles == 1) {
				pedirDatos();
				p2Com = Perfil(nomPropTemp, sgdrsPropTemp, sgdsPropTemp);
				Com1.entrarPerfil(p2Com);
				contadorPerfiles++;
			}

			else {
				cout << "Max. de perfiles alcanzado en la comunidad." << endl;
			}
			break;

		case 4:
			Com1.listaPerfiles();
			break;

		case 5:
			cout << "Minimo de seguidores: ";
			cin >> minSeg;
			Com1.buscarPerfiles(minSeg);
			break;

		case 6:
			cout << "Has salido correctamente de este menú. " << endl;
			break;

		default:
			cout << "No es una opcion disponible." << endl;
			break;
		}

	} while (opcion != 6);
}


//CONTINUACIÓN USUARIO PAU
void menuUsuario() {
	imprimirHeader("Usuario");
	cout << "1. Ver datos de la cuenta" << endl;
	cout << "2. Añadir nuevo perfil" << endl;
	cout << "3. Eliminar ultimo perfil" << endl;
	cout << "4. Listar mis perfiles" << endl;
	cout << "5. Salir de este menu" << endl;
}


void ejecutarMenuUsuario(Usuario user1) {
	int opcion = 0;

	do {
		menuUsuario();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion) {
		case 1:
			cout << "Correo: " << user1.getCorreo() << endl;
			cout << "Ubicacion: " << user1.getUbicacion() << endl;
			break;

		case 2:
			pedirDatos();
			user1.añadirPerfil(nomPropTemp, sgdrsPropTemp, sgdsPropTemp);
			break;

		case 3:
			user1.eliminarPerfil();
			break;

		case 4:
			user1.listarPerfiles();
			break;

		case 5:
			cout << "Has salido correctamente de este menu." << endl;
			break;

		default:
			cout << "No es una opcion disponible." << endl;
			break;
		}

	} while (opcion != 5);
}


//Menu principal provisional
void menuPrincipal() {
	imprimirHeader("Menu Principal");
	cout << "1. Opciones de Usuario" << endl;
	cout << "2. Opciones de Perfil" << endl;
	cout << "3. Opciones de Comunidad" << endl;
	cout << "4. Salir del codigo" << endl;
}

void ejecutarMenuPrincipal(Usuario user1) {
	int opcion = 0;

	do {
		menuPrincipal();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion) {
		case 1:
			ejecutarMenuUsuario(user1);
			break;

		case 2:
			ejecutarMenuPerfil(user1);
			break;

		case 3:
			ejecutarMenuComunidad();
			break;

		case 4:
			cout << "Has salido correctamente del programa." << endl;
			break;

		default:
			cout << "No es una opcion disponible." << endl;
			break;
		}

	} while (opcion != 4);
}


int main()
{
	int opcion;
	Usuario user1(registrar());

	ejecutarMenuPrincipal(user1);

}