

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
		cout << "Se ha creado un usuario con los siguientes datos:\n - Correo: " << correoI << "\n - Ubicacion: " << ubicacionI << endl;
		perfiles.reserve(20);
		añadirPerfil(nombreI, seguidoresI, seguidosI);
	}

	~Usuario() { cout << "Se ha eliminado el usuario y sus perfiles." << endl; }

	string getCorreo() const { return correo; }
	string getUbicacion() const { return ubicacion; }

	void añadirPerfil(string nombreP, int seguidoresP, int seguidosP)
	{
		perfiles.emplace_back(nombreP, seguidoresP, seguidosP);
		cout << "Se ha creado el perfil '" << nombreP << "'" << endl;
	}

	string getNomPerfil(int perfilP) const
	{
		return perfiles[perfilP].getNombre();
	}

	void cambiarNomPerfil(string nombreP, int perfilP)
	{
		perfiles[perfilP].cambiarNombre(nombreP);
	}


	void eliminarPerfil()
	{
		if (perfiles.size() > 2) {
			perfiles.pop_back();
			cout << "Perfiles restantes: " << perfiles.size() << endl;
		}
		else { cout << "En la version de prueba no se pueden eliminar los dos perfiles iniciales. Crea nuevos perfiles para hacer uso de esta funcion." << endl; }
	}

	void listarPerfiles() const {
		int i = 0;
		for (const auto& p : perfiles) {
			cout << "Perfil " << i << endl;
			cout << "- " << p.getNombre() << endl;
			cout << "- Seguidores: " << p.getSeguidores() << endl;
			cout << "- Seguidos: " << p.getSeguidos() << endl;
			i++;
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

	int getPerfilesSize() const { return perfiles.size(); }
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
void publicarEstado(Usuario& user1, int& indice)
{
	system("cls");
	int numChar = 0;
	imprimirHeader("Publicar estado");
	cout << "Introduzca cuantos caracteres va a contener el estado: " << endl;
	cin >> numChar;
	user1.getPerfil(indice).añadirEstado(2, "0", numChar);
}

void publicarHistoria(Usuario& user1, int& indice)
{
	system("cls");
	string nomMusica;
	imprimirHeader("Publicar historia");
	cout << "Introduzca que musica utilizar: " << endl;
	cin >> nomMusica;
	user1.getPerfil(indice).añadirHistoria(0, "0", 60, nomMusica);
}

void publicarCarrusel(Usuario& user1, int& indice)
{
	system("cls");
	int numDiapos = 0;
	string hashtags;
	imprimirHeader("Publicar carrusel");
	cout << "Introduzca la cantidad de diapositivas que va a contener el carrusel: " << endl;
	cin >> numDiapos;
	cout << "Introduzca tambien los hashtags: " << endl;
	cin >> hashtags;
	user1.getPerfil(indice).añadirCarrusel(0, "0", numDiapos, hashtags);
}

void menuPublicar()
{
	imprimirHeader("Publicar");
	cout << "1. Publicar estado" << endl;
	cout << "2. Publicar historia" << endl;
	cout << "3. Publicar carrusel" << endl;
	cout << "4. Salir" << endl;
}

void ejecutarMenuPublicar(Usuario& user1, int& indice)
{
	system("cls");
	int opcion = 0;

	do {
		menuPublicar();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion)
		{
		case 1:
			publicarEstado(user1, indice);
			system("cls");
			cout << "Se ha publicado el estado." << endl;
			break;

		case 2:
			publicarHistoria(user1, indice);
			system("cls");
			cout << "Se ha publicado la historia." << endl;
			break;

		case 3:
			publicarCarrusel(user1, indice);
			system("cls");
			cout << "Se ha publicado el carrusel." << endl;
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

void menuCambiarPerfil(Usuario& user1, int& indice) {

	int indiceTemp;
	do {
		cout << "Perfil actual: " << user1.getNomPerfil(indice) << "\n" << endl;
		user1.listarPerfiles();
		cout << "Introduzca a que perfil cambiar: " << endl;
		cin >> indiceTemp;

		if ((indiceTemp + 1) > user1.getPerfilesSize() || indiceTemp < 0)
		{
			system("cls");
			cout << "El perfil '" << indiceTemp << "' no existe. Por favor, introduzca otro numero." << endl;
		}
		else
		{
			indice = indiceTemp;
			system("cls");
			cout << "Se ha cambiado al perfil '" << indice << ". " << user1.getNomPerfil(indice) << "'" << endl;
			return;
		}
	} while (true);
}

void menuPerfil(string nomP) {
	imprimirHeader("Perfil");
	cout << nomP << endl;
	cout << "1. Cambiar nombre" << endl;
	cout << "2. Agregar publicacion" << endl;
	cout << "3. Datos del perfil" << endl;
	cout << "4. Consultar publicacion de bienvenida" << endl;
	cout << "5. Mostrar publicaciones" << endl;
	cout << "6. Eliminar publicaciones" << endl;
	cout << "7. Cambiar perfil" << endl;
	cout << "8. Salir" << endl;
}

// Perfil 0 o 1, preguntar, de user1, crear variable q sera 0 o 1. 
void ejecutarMenuPerfil(Usuario& user1, int& indice) {
	int opcion = 0;
	Estado Bienvenido(100, "2026", 15);

	system("cls");

	do {
		menuPerfil(user1.getNomPerfil(indice));
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion)
		{
		case 1:
			user1.cambiarNomPerfil(menuCambionom(user1), indice);
			break;

		case 2:
			ejecutarMenuPublicar(user1, indice); //Perfil?
			system("cls");
			break;

		case 3:
			system("cls");
			cout << "Nombre: " << user1.getPerfil(indice).getNombre() << "\nSeguidores: " << user1.getPerfil(indice).getSeguidores() << "\nSeguidos: " << user1.getPerfil(indice).getSeguidos() << endl;
			break;

		case 4:
			system("cls");
			user1.getPerfil(indice).consultarPublicacion(Bienvenido);
			break;

		case 5:
			system("cls");
			user1.getPerfil(indice).mostrarPublicaciones();
			break;

		case 6:
			system("cls");
			user1.getPerfil(indice).eliminarPublicaciones();
			break;

		case 7:
			system("cls");
			menuCambiarPerfil(user1, indice);
			break;

		case 8:
			system("cls");
			cout << "Has salido correctamente de este menu." << endl;
			break;

		default:
			system("cls");
			cout << "No es una opcion disponible." << endl;
			break;
		}

	} while (opcion != 8);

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
	cout << "3. Agregar perfiles a la comunidad" << endl;
	cout << "4. Listar perfiles de la comunidad" << endl;
	cout << "5. Buscar perfiles por minimo de seguidores" << endl;
	cout << "6. Salir de este menu" << endl;
}


//Función principal de Comunidad
void ejecutarMenuComunidad(Comunidad& com1, Usuario& user1, Usuario& user2) {

	//Variables auxiliares
	static int contadorPerfiles = 0;
	static int indice = 1;
	int minSeg;

	int opcion = 0;
	system("cls");

	do {
		menuComunidad();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion) {
		case 1:
			system("cls");
			cout << "Nombre del propietario: " << com1.getPropietario() << endl;
			break;

		case 2:
			system("cls");
			cout << "Se va a cambiar de propietario al otro perfil de tu usuario" << endl;
			com1.cambiarPropietario(user1.getPerfil(indice));
			if (indice == 1) { indice--; }
			else { indice++; }
			break;

		case 3:
			system("cls");
			if (contadorPerfiles == 0) {
				cout << "Se va a agregar tu otro perfil" << endl;
				com1.entrarPerfil(user1.getPerfil(1));
				contadorPerfiles++;
			}

			else if (contadorPerfiles == 1) {
				cout << "Se va a agregar un perfil de un usuaio ajeno" << endl;
				com1.entrarPerfil(user2.getPerfil(0));
				contadorPerfiles++;
			}

			else {
				cout << "Max. de perfiles alcanzado en la comunidad para el plan gratuito." << endl;
			}
			break;

		case 4:
			system("cls");
			com1.listaPerfiles();
			break;

		case 5:
			system("cls");
			cout << "Minimo de seguidores: ";
			cin >> minSeg;
			com1.buscarPerfiles(minSeg);
			break;

		case 6:
			system("cls");
			cout << "Has salido correctamente de este menú. " << endl;
			break;

		default:
			system("cls");
			cout << "No es una opcion disponible." << endl;
			break;
		}

	} while (opcion != 6);
}


//MENU USUARIO PAU
void menuUsuario() {
	imprimirHeader("Usuario");
	cout << "1. Ver datos de la cuenta" << endl;
	cout << "2. Agregar nuevo perfil" << endl;
	cout << "3. Eliminar ultimo perfil" << endl;
	cout << "4. Listar mis perfiles" << endl;
	cout << "5. Salir de este menu" << endl;
}


void ejecutarMenuUsuario(Usuario& user1) {
	int opcion = 0;
	system("cls");

	do {
		menuUsuario();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion) {
		case 1:
			system("cls");
			cout << "Correo: " << user1.getCorreo() << endl;
			cout << "Ubicacion: " << user1.getUbicacion() << endl;
			break;

		case 2:
			system("cls");
			cout << "Introduce los datos del nuevo perfil" << endl;
			pedirDatos();
			user1.añadirPerfil(nomPropTemp, sgdrsPropTemp, sgdsPropTemp);
			break;

		case 3:
			system("cls");
			user1.eliminarPerfil();
			break;

		case 4:
			system("cls");
			user1.listarPerfiles();
			break;

		case 5:
			system("cls");
			cout << "Has salido correctamente de este menu." << endl;
			break;

		default:
			system("cls");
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

void ejecutarMenuPrincipal(Usuario& user1, Usuario& user2, Comunidad& com1, int& indice) {
	int opcion = 0;
	system("cls");

	do {
		menuPrincipal();
		cout << "Escoge una opcion: ";
		cin >> opcion;

		switch (opcion) {
		case 1:
			ejecutarMenuUsuario(user1);
			break;

		case 2:
			ejecutarMenuPerfil(user1, indice);
			break;

		case 3:
			ejecutarMenuComunidad(com1, user1, user2);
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
	int perfilActual = 0;
	Usuario user1("johndoe@gmail.com", "America", "John Doe", 0, 0);
	user1.añadirPerfil("Jane Doe", 0, 0);

	Usuario user2("david@gmail.com", "Europa", "David Sanchez", 0, 0);

	Comunidad com1(user1.getPerfil(0));

	ejecutarMenuPrincipal(user1, user2, com1, perfilActual);

}