#pragma once
#include <iostream>


 
class Vecteur2D {
	
public: //=====================================================================================

//constructeur par coord//
Vecteur2D(double X = 0.0, double Y = 0.0) : x(X), y(Y) {};

Vecteur2D(Vecteur2D const& autre) : x(autre.x), y(autre.y) {};


//getters//
double getCoordX() const;
double getCoordY() const;

//initialise les coords//
void setCoord(double X, double Y);

//retourne la norme d un vecteur//
double norme();

//retourne la norme au carre//
double norme2();

void operator=(Vecteur2D v2) {
	x = v2.getCoordX();
	y = v2.getCoordY();
};

private: //=====================================================================================

double x;
double y;

};

//operateur affiche//
std::ostream& operator<<(std::ostream& sortie, Vecteur2D const& v);

//operateur compare//
bool operator==(Vecteur2D const& v1, Vecteur2D const& v2);

//operateur compare 2//
bool operator!=(Vecteur2D const& v1, Vecteur2D const& v2);

//operateur d addition//
Vecteur2D operator+(Vecteur2D const& v1, Vecteur2D const& v2);

//operateur de soustraction//
Vecteur2D operator-(Vecteur2D const& v1, Vecteur2D const& v2);

//operateur  d oppose//
Vecteur2D operator-(Vecteur2D const& v);

//operateur de multiplication scalaire//
Vecteur2D operator*(Vecteur2D v, double k);

Vecteur2D operator*(double k, Vecteur2D v);

//operateur de produit scalaire//
double operator*(Vecteur2D v1, Vecteur2D v2);

//operateur de vecteur unitaire//
Vecteur2D operator~(Vecteur2D v);


