#include <iostream>
#include <cmath>
#include <vector>
#include "Ciel.h"
#include "Potentiel.h"
#include "constantes.h"

using namespace std;




// methodes classe CUBEDAIR //=========================================================================


//getters
double CubedAir::geth() const{
	return h;
}
double CubedAir::getT() const {
	return T;
}
double CubedAir::getP() const {
	return P;
}
double CubedAir::getP_eau() const {
	return P_eau;
}
double CubedAir::getP_rosee() const {
	return P_rosee;
}
bool CubedAir::getVapeur() const {
	return vapeur;
}
Coordonnees CubedAir::getVitesse() const {
	return Vitesse;
}

//calcul de la constante de Bernouilli
double calcule_Bernouilli(double v_inf) {
	return (1.0/2.0)*v_inf*v_inf + Physique::h_inf;
}

//setters
void CubedAir::setX(double X) {
	x = X;
}
void CubedAir::setY(double Y) {
	y = Y;
}
void CubedAir::setZ(double Z) {
	z = Z;
}
void CubedAir::setVitesse(Coordonnees c) {
	Vitesse.setCoordX(c.getCoordX());
	Vitesse.setCoordY(c.getCoordY());
	Vitesse.setCoordZ(c.getCoordZ());
}
void CubedAir::seth(double v) {
	h = Physique::Bern - Physique::g * z  - (0.5)*(v );
}
void CubedAir::setT() {
	T = (2./7.)*((Physique::M_sec)/(Physique::R))* h;
}
void CubedAir::setP() {
	P = Physique::P_ref * pow(Physique::T_sol, -7./2.) * pow(T, 7./2.);
}
void CubedAir::setP_eau() {
	P_eau = Physique::tau / ((Physique::M_vap / Physique::M_sec) + Physique::tau) * P;
}
void CubedAir::setP_rosee() {
	P_rosee = Physique::P_ref * exp(13.96 - (5208. / T));
	
	if(P_rosee < P_eau) {vapeur = true;} else {vapeur = false;};
}
void CubedAir::setVapeur() {
	setP_rosee();
}



// methodes classe CIEL //=========================================================================


//initialisation de chaque cube d air du ciel
void Ciel::initialise_cube_dair(double const& v_inf) { 
	
	//allocation dynamique de la memoire
	Coordonnees* ptr_v(new Coordonnees(0.0,0.0,0.0));
	double* v_2(new double(0.0));
	
	for (unsigned int i(1) ; i < Nx; ++i) {
			for(unsigned int j(1); j < Ny; ++j) {
				for(unsigned int k(1); k < Nz; ++k) {
					
					 //calcul de la vitesse
					 *ptr_v= ciel[i][j][k].getVitesse();
					
					 //calcul de la norme au carre de la vitesse
					 *v_2=(*ptr_v).getCoordX()*(*ptr_v).getCoordX() + (*ptr_v).getCoordY()*(*ptr_v).getCoordY() + (*ptr_v).getCoordZ()*(*ptr_v).getCoordZ();
									
					 //calcul de la coordonnee x de la vitesse
					 ciel[i][j][k].setX(int_vers_double(i));
					 
					 //calcul de la coordonnee y de la vitesse
					 ciel[i][j][k].setY(int_vers_double(j));
					 
					 //calcul de la coordonnee z de la vitesse
					 ciel[i][j][k].setZ(int_vers_double(k));
					 
					 //calcul de l enthalpie
					 ciel[i][j][k].seth(*v_2);
					 
					 //calcul de la temperature
					 ciel[i][j][k].setT();
					 
					 //calcul de la pression
	                 ciel[i][j][k].setP();
	                 
	                 //calcul de la pression partielle de vapeur d eau
	                 ciel[i][j][k].setP_eau();
	                 
	                 //calcul de la pression de vapeur saturante d eau
	                 ciel[i][j][k].setP_rosee();
	                 
	                 //calcul de la vapeur
	                 ciel[i][j][k].setVapeur();
				 }
			 }
		 }
		 
		 //desallocation de la memoire
		 delete ptr_v;
		 ptr_v=nullptr;
		 
		 delete v_2;
		 v_2=nullptr;
		 
	
	
	
}

//creation d un ciel vide
void Ciel::initialise_ciel() {
	
	//creation d un objet coordonnees
	Coordonnees coord(0.0, 0.0, 0.0);
	
	//creation d un cube d air
	CubedAir c (0.0, 0.0, 0.0, 0.0, 0.0, coord.getCoordX(), coord.getCoordY(), coord.getCoordZ(), false);
	
	//creation du "Grand_CubedAir"
	vector<vector<vector<CubedAir > > > ciel_autre(Nx, vector<vector<CubedAir> >(Ny, vector<CubedAir> (Nz, c)));
	
	//affectation a l attribut ciel de la classe
	ciel = ciel_autre;
	
	
	
}

//affichage du ciel
void Ciel::affiche() const {
	
	
    //creation de pointeurs pour allouer dynamiquement de la memoire aux attributs
    double* ptr_vit_0 (new double(0.));
    double* ptr_vit_1 (new double(0.));
    double* ptr_vit_2 (new double(0.));
    double* ptr_h (new double(0.));
    double* ptr_T (new double(0.));
    double* ptr_P (new double(0.));
    double* ptr_P_eau (new double(0.));
    double* ptr_P_rosee (new double(0.));
    double* ptr_vapeur (new double(0.));
    
    
    cout << "## Format: i j k V2 h T P P_eau P_rosee nuage" << endl;
    
	for (unsigned int i(1) ; i < Nx-1; ++i) {
			for(unsigned int j(1); j < Ny-1; ++j) {
				for(unsigned int k(1); k < Nz-1; ++k) {
					
		             //affectations aux pointeurs avec les valeurs des attributs en chaque cube
					*ptr_vit_0 = ciel[i][j][k].getVitesse().getCoordX();
					*ptr_vit_1 = ciel[i][j][k].getVitesse().getCoordY();
					*ptr_vit_2 = ciel[i][j][k].getVitesse().getCoordZ();
					*ptr_h = ciel[i][j][k].geth();
					*ptr_T = ciel[i][j][k].getT();
					*ptr_P = ciel[i][j][k].getP();
					*ptr_P_eau = ciel[i][j][k].getP_eau();
					*ptr_P_rosee = ciel[i][j][k].getP_rosee();
					*ptr_vapeur = ciel[i][j][k].getVapeur();
					
					//affichage format: i j k V2 h T P P_eau P_rosee nuage
					cout << i << " " << j << " " << k << " "
					<< (*ptr_vit_0)*(*ptr_vit_0) + (*ptr_vit_1)*(*ptr_vit_1)  + (*ptr_vit_2)*(*ptr_vit_2)  
					<< " " << *ptr_h 
					<< " " << *ptr_T 
					<< " " << *ptr_P
					<< " " << *ptr_P_eau
				    << " " << *ptr_P_rosee 
				    << " " << *ptr_vapeur  << endl;
		   }
	    }
     }
     
     //desallocation dynamique de la memoire
     delete ptr_vit_0;
     ptr_vit_0 = nullptr;
     delete ptr_vit_1;
     ptr_vit_1 = nullptr;
     delete ptr_vit_2;
     ptr_vit_2 = nullptr;
     delete ptr_h;
     ptr_h = nullptr;
     delete ptr_T;
     ptr_T = nullptr;
     delete ptr_P;
     ptr_P = nullptr;
     delete ptr_P_eau;
     ptr_P_eau = nullptr;
     delete ptr_P_rosee;
     ptr_P_rosee = nullptr;
     delete ptr_vapeur;
     ptr_vapeur = nullptr; 
     
     
}

//operateur d affectation pour la classe CIEL
void Ciel::operator=(Ciel const& ciel1) {
	setNx(ciel1.getNx());
	setNy(ciel1.getNy());
	setNz(ciel1.getNz());
	setLambda(ciel1.get_Lambda());
	
	};

//calcul des vitesses
void Ciel::set_vitesse(ChampPotentiels const& champ) {
	
	//creation d un pointeur pour allour dynamiquement de la memoire aux vitesses
	Coordonnees* coord_v(new Coordonnees(0.0,0.0,0.0)); 
	
	for (unsigned int i(1) ; i < champ.getNx(); ++i) {
				for(unsigned int j(1); j < champ.getNy(); ++j) {
					for(unsigned int k(0); k < champ.getNz(); ++k) {
						   
						    //calcul de la vitesse au cube du champ potentiel passe en parametre de coordonnees (i,j,k)
						   *coord_v= champ.vitesse(int_vers_double(i), int_vers_double(j), int_vers_double(k)) ; 
						   
						    //affectation de la vitesse calculee au cube du ciel de coordonnes (i,j,k)
						    ciel[i][j][k].setVitesse(*coord_v);
			     }
			   }
			 }
			 
   //desallocation dynamique de la memoire
	delete coord_v;
	coord_v=nullptr;
}

//initialisation complete de l instance de classe CIEL
void Ciel::calcule(double v, ChampPotentiels const& champ) {
	
	//creation d un ciel vide
	initialise_ciel();
	
	//calcul des vitesses
	set_vitesse(champ);
	
	//initialisation du ciel
	initialise_cube_dair(v);
}

//getter
Grand_CubedAir Ciel::get_ciel() const {
	return ciel;
}

// ================================================================================================================

//methode qui transforme des entiers en réels
double int_vers_double(int i) {
	double j(i);
	return j;
}

//operateur d affiche pour la classe CIEL
ostream& operator<<(ostream& sortie, Ciel const& ciel) {
	
	//creation de pointeurs pour allouer dynamiquement de la memoire aux attributs
    double* ptr_vit_0 (new double(0.));
    double* ptr_vit_1 (new double(0.));
    double* ptr_vit_2 (new double(0.));
    double* ptr_h (new double(0.));
    double* ptr_T (new double(0.));
    double* ptr_P (new double(0.));
    double* ptr_P_eau (new double(0.));
    double* ptr_P_rosee (new double(0.));
    bool* ptr_vapeur (new bool(false));
    
    cout << "## Format: i j k V2 h T P P_eau P_rosee nuage" << endl;

	for (unsigned int i(1) ; i < ciel.getNx()-1; ++i) {
			for(unsigned int j(1); j < ciel.getNy()-1; ++j) {
				for(unsigned int k(1); k < ciel.getNz()-1; ++k) {
					
					//affectations aux pointeurs avec les valeurs des attributs en chaque cube
					*ptr_vit_0 = ciel.getVitesse(int_vers_double(i), int_vers_double(j), int_vers_double(k)).getCoordX(); 
					*ptr_vit_1 = ciel.getVitesse(int_vers_double(i), int_vers_double(j), int_vers_double(k)).getCoordY();
					*ptr_vit_2 = ciel.getVitesse(int_vers_double(i), int_vers_double(j), int_vers_double(k)).getCoordZ();
					*ptr_h = ciel.geth(int_vers_double(i), int_vers_double(j), int_vers_double(k));
					*ptr_T = ciel.getT(int_vers_double(i), int_vers_double(j), int_vers_double(k));
					*ptr_P = ciel.getP(int_vers_double(i), int_vers_double(j), int_vers_double(k));
					*ptr_P_eau = ciel.getP_eau(int_vers_double(i), int_vers_double(j), int_vers_double(k));
					*ptr_P_rosee = ciel.getP_rosee(int_vers_double(i), int_vers_double(j), int_vers_double(k));
					*ptr_vapeur = ciel.getVapeur(int_vers_double(i), int_vers_double(j), int_vers_double(k));
					
					//affichage format: i j k V2 h T P P_eau P_rosee nuage
					sortie << i << " " << j << " " << k << " "
					<< (*ptr_vit_0)*(*ptr_vit_0)  + (*ptr_vit_1)*(*ptr_vit_1)  + (*ptr_vit_2)*(*ptr_vit_2)  
					<< " " << *ptr_h 
					<< " " << *ptr_T 
					<< " " << *ptr_P
					<< " " << *ptr_P_eau 
					<< " " << *ptr_P_rosee 
					<< " " << *ptr_vapeur  << endl;
		   }
	    }
     }
     return sortie;
     
     //desallocation dynamique de la memoire
     delete ptr_vit_0;
     ptr_vit_0 = nullptr;
     delete ptr_vit_1;
     ptr_vit_1 = nullptr;
     delete ptr_vit_2;
     ptr_vit_2 = nullptr;
     delete ptr_h;
     ptr_h = nullptr;
     delete ptr_T;
     ptr_T = nullptr;
     delete ptr_P;
     ptr_P = nullptr;
     delete ptr_P_eau;
     ptr_P_eau = nullptr;
     delete ptr_P_rosee;
     ptr_P_rosee = nullptr;
     delete ptr_vapeur;
     ptr_vapeur = nullptr; 
       return sortie;
     
}







