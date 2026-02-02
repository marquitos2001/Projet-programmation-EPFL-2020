
#include <cmath>
#include <iostream>
#include "Vecteur2D.h"
using namespace std;

// methodes classe VECTEUR2D //=========================================================================

//setter
void Vecteur2D::setCoord(double X, double Y) {
	x=X;
	y=Y;
}

//getters
double Vecteur2D::getCoordX() const {                  
	return x;
};
double Vecteur2D::getCoordY() const {                 
	return y;
};

// ================================================================================================================

//operateur affiche// 
 ostream& operator<<(ostream& sortie, Vecteur2D const& v) {
	 //affiche le vecteur//
	sortie << "(" << v.getCoordX() << ", " << v.getCoordY() << ")" << endl;
	return sortie;
}

//operateur compare//
bool operator==(Vecteur2D const& v1, Vecteur2D const& v2) {
	if ((abs(v1.getCoordX() - v2.getCoordX()) <= 1e-10) and (abs(v1.getCoordY() - v2.getCoordY()) < 1e-10)) {
		//le retour est vrai si les composantes x et y des vecteurs ont les memes valeurs//
		
		   return true;
		} else {
			//le retour est faux si les composantes x et y n ont pas les memes valeurs//
			
			return false;
		};
}

//operateur compare 2//
bool operator!=(Vecteur2D const& v1, Vecteur2D const& v2) {
	if ((v1.getCoordX()!=v2.getCoordX()) or (v1.getCoordY()!=v2.getCoordY())) {
		//le retour est vrai si au moins une des composantes est différente//
		
			return true;
		} else {
			//le retour est faux si les composantes sont egales//
			return false;
		};
	};
	
//operateur addition//
Vecteur2D operator+(Vecteur2D const& v1, Vecteur2D const& v2) {
	//creation d un vecteur initialise avec la somme des vecteurs passes en parametre//
	Vecteur2D v(v1.getCoordX() + v2.getCoordX(), v1.getCoordY() + v2.getCoordY()); 
	return v;
}

//operateur soustraction//
Vecteur2D operator-(Vecteur2D const& v1, Vecteur2D const& v2) {
	//creation d un vecteur//
	Vecteur2D v(v1.getCoordX() - v2.getCoordX(), v1.getCoordY() - v2.getCoordY());
	//on affecte aux coordonnees du vecteur la somme des coordonnes des vecteurs passes en parametre// 
	return v;
}

//operateur oppose//
Vecteur2D operator-(Vecteur2D const& v) {
	//creation d un vecteur initialise avec la soustraction des vecteurs passes en parametre//
	Vecteur2D u(-v.getCoordX(), -v.getCoordY()); 
	return u;
}

//operateur multiplication par scalaire 1//
Vecteur2D operator*(Vecteur2D v, double k) {
	//creation d un vecteur initialise avec la multiplication  du vecteur passe en parametre par le scalaire passe en parametre//
	Vecteur2D u(k*v.getCoordX(), k*v.getCoordY());
	return u;
}

//operateur multiplication par scalaire 2//
Vecteur2D operator*(double k, Vecteur2D v) {
	//creation d un vecteur initialise avec la multiplication  du vecteur passe en parametre par le scalaire passe en parametre//
	Vecteur2D u(k*v.getCoordX(), k*v.getCoordY());
	return u;
}

//operateur produit scalaire//
double operator*(Vecteur2D v1, Vecteur2D v2) {
	//retourne le resultat du calcul du produit scalaire des vecteurs passes en parametre//
	return v1.getCoordX()*v2.getCoordX() + v1.getCoordY()*v2.getCoordY();
};

//calcule la norme d un vecteur//
double Vecteur2D::norme() {
	//retourne la norme du vecteur//
	return sqrt(x*x + y*y);

}

//calcule la norme au carre//
double Vecteur2D::norme2() {
	//retourne la norme au carre//
	return norme()*norme();

}

//operateur vecteur unitaire//
Vecteur2D operator~(Vecteur2D v) {
	//creation d un vecteur initialise avec les coordonnes du vecteur unitaire du vecteur passe en parametre//
	Vecteur2D u( v.getCoordX()/ sqrt( v.getCoordX()*v.getCoordX() + v.getCoordY()*v.getCoordY()), v.getCoordY()/ sqrt( v.getCoordX()*v.getCoordX() + v.getCoordY()*v.getCoordY()));
	return u;
}







