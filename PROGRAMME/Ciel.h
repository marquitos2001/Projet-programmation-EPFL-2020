#pragma once
#include <iostream>
#include <vector>
#include "Potentiel.h"
#include "support_a_dessin.h"

double int_vers_double(int a);

class CubedAir {
  public:  //=====================================================================================
	
	//constructeur par défaut
	CubedAir(double h_ = 0.0, double T_ = 0.0, double P_ = 0.0, double Peau_ = 0.0, double Prosee_ = 0.0, double vx_ = 0.0, double vy_ = 0.0, double vz_ = 0.0, bool vap = false) :
		h(h_), T(T_), P(P_), P_eau(Peau_), P_rosee(Prosee_), vapeur(vap)
		{Vitesse = {vx_, vy_, vz_};}
		
	//setters
	void setX(double X);
	void setY(double Y);
	void setZ(double Z);
	
	//getters
	double geth() const;
	double getT() const;
	double getP() const;
	double getP_eau() const;
	double getP_rosee() const;
	Coordonnees getVitesse() const;
	
	//methodes vapeur
	bool getVapeur() const;
	void setVapeur();
	
	//methode setVitesse
	void setVitesse(Coordonnees c);
	double calcule_Bernouilli(double const& v_inf);

    //setters
	void seth(double a);
	void setT();
	void setP();
	void setP_eau();
	void setP_rosee();
	
  private:  //=====================================================================================
  
	//enthalpie par unité de masse
	double h;
	
	//température
	double T;
	
	//pression, pression de vaper d'eau et pression de vapeur saturante
    double P;
	double P_eau;
	double P_rosee;
	
	//vitesse du vent
	Coordonnees Vitesse;
	
	//bool vapeur oui/non
	bool vapeur;
	
	//coordonnees
	double x;
	double y;
	double z;
};

typedef vector<vector<vector<CubedAir>>> Grand_CubedAir;

class Ciel :public ChampPotentiels{  //faire heriter de CHAMPS POTENTIEL
  public: //=====================================================================================
	
	 //constructeur et constructeur par copie
	Ciel(ChampPotentiels const& copie) : Nx(copie.getNx()), Ny(copie.getNy()), Nz(copie.getNz()), lambda(copie.getlambda()), v_inf(copie.get_v_inf()) {}  
		
	Ciel(Ciel const& copie) : Nx(copie.getNx()), Ny(copie.getNy()), Nz(copie.getNz()), lambda(copie.get_Lambda()), v_inf(copie.get_vinf()) {} 
		 
    Ciel(double nx=0, double ny=0, double nz=0, double lambda=1, double v=20) : Nx(nx), Ny(ny), Nz(nz), lambda(lambda), v_inf(v) {}
			 
		
    //methode affiche
	void affiche() const;
	
	//methodes initialise
    void initialise_ciel();
    void initialise_cube_dair(double const& v_inf);
    
    //methode dessine
    virtual void dessine_sur(SupportADessin& support) override
    { support.dessine(*this); } 
     
    //operateur d affectation 
    void operator=(Ciel const& ciel1);
    
    //setters
    void setNx(unsigned int nx) { Nx=nx; return;}
    void setNy(unsigned int ny) { Ny=ny;return;}
    void setNz(unsigned int nz) { Nz=nz;return;}
    void setLambda(double l) {lambda=l; return;}
    void set_vitesse(ChampPotentiels const& champ) ;
    
    //getters
    double geth(double i, double j, double k) const {return ciel[i][j][k].geth();}
	double getT(double i, double j, double k) const{return ciel[i][j][k].geth();};
	double getP(double i, double j, double k) const{return ciel[i][j][k].geth();};
	double getP_eau(double i, double j, double k) const{return ciel[i][j][k].geth();};
	double getP_rosee(double i, double j, double k) const{return ciel[i][j][k].geth();};
	bool getVapeur(double i, double j, double k) const {return ciel[i][j][k].getVapeur();};
	Coordonnees getVitesse(double i, double j, double k) const {return ciel[i][j][k].getVitesse();};
    unsigned int getNx() const {return Nx;}
    unsigned int getNy() const {return Ny;}
    unsigned int getNz() const {return Nz;}
    double get_Lambda()const {return lambda;}
    double get_vinf() const {return v_inf;};
    Grand_CubedAir get_ciel() const;
    
    //initialisation complete du CHAMPS POTENTIEL
	void calcule(double v, ChampPotentiels const& champ) ;
	
  private://=====================================================================================		
	
	//nombre de cubes 
	unsigned int Nx;
	unsigned int Ny;
	unsigned int Nz;
	
	//pas d echantillonage
	double lambda;
	double v_inf;
	
	//environnement
	Grand_CubedAir ciel; 
};

std::ostream& operator<<(std::ostream& sortie, Ciel const& ciel);
	
