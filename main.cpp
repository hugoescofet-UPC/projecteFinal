#include <iostream>
#include <string>
#include <vector>
#include <functional>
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


void imprimirHeader(string titulo) {
	cout << "\t\t\t" << titulo << "\n-------------------------------------" << endl;
}



int main()
{
	imprimirHeader("hola");
}