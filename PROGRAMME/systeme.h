#pragma once
#include <iostream>
#include "Montagne.h"
#include "Ciel.h"
#include "dessinable.h"
#include "support_a_dessin.h" 
#include "Potentiel.h"




class Systeme : public Dessinable{
	
	public:  //=====================================================================================
	
	//constructeur
	Systeme(Ciel const& ciel_autre, Chaine_Montagne const& mont, ChampPotentiels const& champ_autre) : ciel(ciel_autre),  m(mont.get_chaine()), Grand_cube(champ_autre) {};
	
	//getters
    Chaine_Montagne get_chaine_montagne() const&;
    Ciel get_ciel() const&;
    ChampPotentiels get_champ() const&;
    
    //evolution et demarrage (P13)
	void evolue(SupportADessin& support, double v_inf);
	void demarre(SupportADessin& support, double v_inf);
	
	//methode initialise
	void initialise(Chaine_Montagne const& CHAINE, double v, double s, double n, bool aff);
	
	//methode dessine
	virtual void dessine_sur(SupportADessin& support) override {
		support.dessine(*this);
	}; 
	
	//methodes affichage
    void affiche_vitesse_sys() const {Grand_cube.affiche_vitesse();};
    void affiche_ciel_sys() const {ciel.affiche();};
    
    //setter
    void set_dim_mont() {
		m.set_nx(Grand_cube.getNx());
		m.set_ny(Grand_cube.getNy());
	}
	
	private: //=====================================================================================
	
	Ciel ciel;
	Chaine_Montagne m;
	ChampPotentiels Grand_cube;
};

std::ostream& operator<<(std::ostream& sortie, Systeme const& S);

void affichage_exterieur(Systeme const& sys);

