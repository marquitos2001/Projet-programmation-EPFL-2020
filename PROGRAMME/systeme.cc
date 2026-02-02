#include <iostream>
#include "systeme.h"

using namespace std;

//operateur affichage pour SYSTEME
ostream& operator<<(ostream& sortie, Systeme const& S) {
	sortie << "Le système est constitué de: " << endl
	 << endl
	 << "une chaine de montagnes: " << endl
	 << endl
	 << "de gaussiennes de paramètres: " << endl;
	 for (auto montagne : S.get_chaine_montagne().get_chaine()) {
	  cout << "i0 = " << montagne.get_x0() << endl
	 << "j0 = " << montagne.get_y0() << endl
	 << "h = " << montagne.get_h() << endl
	 << "Si0 = " << montagne.get_e_x() << endl
	 << "Sj0 = " << montagne.get_e_y() << endl
	 << endl ;
	 }
	 
	 cout << "un champ de potentiels: " << endl
	 << "Nx = " << S.get_champ().getNx() << "   " << "Ny = " << S.get_champ().getNy() << "   " << "Nz = " << S.get_champ().getNz() << endl
	 << "lambda = " << S.get_champ().getlambda() << endl;
     return sortie;
}

//evolution du systeme		
void Systeme::evolue(SupportADessin& support, double v_inf) {
	ciel.initialise_cube_dair(v_inf);
	dessine_sur(support);
}

//demarrage
void Systeme::demarre(SupportADessin& support, double v_inf) {
	
	//resolution de l equation de Laplace pour l attribut champs potentiel du systeme
	Grand_cube.resolution(2.2621843e-5, 5000, false, m);
	
	//creation d un ciel a partir du champ potentiel resolu
	Ciel* ciell(new Ciel(Grand_cube));
	
	//affectation de ce ciel a l attribut ciel du systeme
	ciel=(*ciell);
	
	//initialisation de l attribut ciel du systeme
	ciel.initialise_cube_dair(v_inf);
	dessine_sur(support);
	evolue(support, v_inf);
	
	//desallocation dynamique de memoire
	delete ciell;
	ciell=nullptr;
}

//initialisation du systeme
void Systeme::initialise(Chaine_Montagne const& CHAINE, double v, double s, double n, bool aff) {
	
	//initialisation de l attribut champs potentiel
	Grand_cube.calcule(v, s, n, aff, CHAINE);
	
	//initialisation de l attribut ciel
	ciel.calcule(v, Grand_cube);
}

//getters
Chaine_Montagne Systeme::get_chaine_montagne() const& {
		 return m;
	 };
Ciel Systeme::get_ciel() const& {
		 return ciel;
	 };
ChampPotentiels Systeme::get_champ() const& {
		 return Grand_cube;
	 };
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
