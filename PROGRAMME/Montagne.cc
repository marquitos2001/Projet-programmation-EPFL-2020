#include <iostream>
#include <cmath>
#include "Montagne.h"
#include <vector>
using namespace std;
double int_a_double2(unsigned int a);

// methodes classe MONTAGNE //=========================================================================

//altitude de la montagne au point de coordonnees (i,j)
double Montagne :: altitude(unsigned int i, unsigned int j) const& {

    // allocation dynamique de la memoire pour stocker l altitude
    double* z(new double());
	
	// calcul de l altitude
	*z= h*exp((-(int_a_double2(i) - x0)*(int_a_double2(i) - x0)/(2.0*etal_x*etal_x)) - ((int_a_double2(j) - y0)*(int_a_double2(j) - y0)/(2.0*etal_y*etal_y)));
	
	// condition pour les altitudes basses
	if (*z<0.5) { return 0;}
	
	// retour de l altitude
	else {return *z;};
	
	//desallocation de la memoire
	delete z;
	z=nullptr;
	
};

//getters
double Montagne::get_x0() {
	  return x0;
  };
double Montagne::get_y0() {
	  return y0;
  };
double Montagne::get_h() {
	  return h;
  };
double Montagne::get_e_x() {
	  return etal_x;
  };
double Montagne::get_e_y() {
	  return etal_y;
  };


  
// methodes classe CHAINE_MONTAGNE //==================================================================
 
//altitude de la chaine de montagnes au point de coordonnees (i,j)
double Chaine_Montagne::altitude(unsigned int i, unsigned int j) const& {
	
	//allocation dynamique de la memoire pour stocker l altitude
	 double* alt_max(new double(0.0));
	 
	 for (auto montagne : chaine) {
	 
	 //on considere que l altitude de la plus haute des montagnes en ce point
	 if (montagne.altitude(i,j) > *alt_max) {
				 *alt_max=montagne.altitude(i,j);
			 }; 
			 
		 }
		 
	//on retourne la plus haute des altitudes de chaque montagne en ce point
	return *alt_max;
	
	//desallocation de la memoire
	delete alt_max;
	alt_max=nullptr;
	 }

//affichage  de la chaine de montagnes
void Chaine_Montagne::affiche_chaine(unsigned int Nx, unsigned int Ny) const& {
	
	//allocation dynamique de la memoire pour stocker l altitude
	double* h (new double(0.0));
	
	for (unsigned int i(0); i < Nx; ++i) {
		for (unsigned int j(0) ; j <Nx; ++j) {
			//calcul de l altitude au point (i,j)
			*h=altitude(i,j);
			
			//affichage de cette altitude format: i j altitude
			cout << i << " " << j << " " << *h << endl; 
		} 
		cout << endl;
	}
	
	return;
	
	//desallocation de la memoire
	delete h;
	h=nullptr;
}
		 
// =====================================================================================================

//methode qui transforme des entiers en réels
double int_a_double2(unsigned int a) {
	double b(a);
	return b;
}	 

//operateur d affichage pour la classe MONTANGE
ostream& operator<<(ostream& sortie, Montagne const& a)	{ 
		 
		for(unsigned int i(0); i < 30; ++i) {
		for (unsigned int j(0); j<30; ++j) {
			
			//affichage de l altitude au point (i,j) format: i j altitude
			sortie << i << " " << j << " " << a.altitude(i,j) << endl;
			
		}
	} return sortie;
};

//operateur d affichage pour la classe CHAINE DE MONTAGNES
ostream& operator<<(ostream& sortie, Chaine_Montagne const& CHAINE)	{ 
	
	//allocation dynamique de la memoire pour stocker l altitude
	double* h (new double(0.0));
	
	for (unsigned int i(0); i < CHAINE.get_nx(); ++i) {
		for (unsigned int j(0) ; j <CHAINE.get_ny(); ++j) {
			
			//calcul de l altitude de la chaine au point (i,j)
			*h=CHAINE.altitude(i,j);
			
			//affichage de cette altitude format: i j altitude
			sortie << i << " " << j << " " << *h <<                                                                                                                                    endl; 
		}
	} 
    return sortie;
    
    //desallocation de la memoire
	delete h;
	h=nullptr;
};
		 

