#pragma once
#include <iostream>
#include "Montagne.h"
#include "Vecteur2D.h"
#include <vector>
#include "dessinable.h"
#include "support_a_dessin.h"
using std::vector;

//definition type environnement
typedef vector<vector<vector<Cube> > > Grand_Cube;
void affichage_exterieur(ChampPotentiels const& champ);
std::ostream& operator<<(std::ostream& sortie, ChampPotentiels const& champ);

//===========================================================================================================================================

class Potentiel {
	
	public: //=====================================================================================
	//constructeur et constructeur par defaut
	Potentiel(Vecteur2D v1=0, Vecteur2D v2=0) : potentiel(v1), laplacien(v2) {};
	//constructeur par copie
	Potentiel(Potentiel const& autre) : potentiel(autre.potentiel), laplacien(autre.laplacien) {};
	
	//setters
	void setLaplacien (double x, double y);
	void setPotentiel (double x, double y);
	
	//getters
	Vecteur2D getLaplacien() const ;
	Vecteur2D getPotentiel() const;
	double getLaplacienX() const;
	double getLaplacienY() const;
	double getPotentielX() const;
	double getPotentielY() const;
	
	protected: //====================================================================================
	
	//potentiel
	Vecteur2D potentiel;
	//laplacien
	Vecteur2D laplacien;
};

//===========================================================================================================================================

class Coordonnees {
	public: //=====================================================================================
	//constructeur et constructeur par defaut
	Coordonnees(double x=0, double y=0, double z=0) : x(x), y(y), z(z) {};
	//constructeur par copie
	Coordonnees(Coordonnees const& autre) : x(autre.x), y(autre.y), z(autre.z) {};
	
	//operateur d affectation pour les objets Coordonnes
	void operator=(Coordonnees const& b) {
	x=b.getCoordX();
	y=b.getCoordY();
	z=b.getCoordZ();
    };
	
	//getters
	double getCoordX() const;
	double getCoordY() const;
	double getCoordZ() const;
	
	//setters
	void setCoordX(double X);
	void setCoordY(double Y);
	void setCoordZ(double Z);
	
	protected: //=====================================================================================
	
	//coordonnees
	double x;
	double y;
	double z;
};

//===========================================================================================================================================

class Cube {
	public: //=====================================================================================
	//constructeur et constructeur par defaut
	Cube (Potentiel p_autre, Coordonnees c_autre) : p(p_autre), c(c_autre) {};

	//setters
	void setLaplacienCube(double x, double y);
	void setPotentielCube(double x, double y);
	void setCoordXCube (double a);
    void setCoordYCube (double a);
    void setCoordZCube (double a);
    
    //getters
    Vecteur2D getLaplacienCube() const;
	Vecteur2D getPotentielCube() const;
	double getLaplacienCubeX() const;
	double getLaplacienCubeY() const;
	double getPotentielCubeX() const;
	double getPotentielCubeY() const;
    double getCoordXCube() const;
    double getCoordYCube() const;
    double getCoordZCube() const;

	protected: //=====================================================================================
	
	//potentiel
	Potentiel p;
	//coordonnees
	Coordonnees c;
};

//===========================================================================================================================================

class ChampPotentiels : public Dessinable {
	
	public: //=====================================================================================
	
	//constructeur et constructeur par copie
	ChampPotentiels(double nx=0, double ny=0, double nz=0, double lambda=1, double V_inf=20) : Nx(nx), Ny(ny), Nz(nz), lambda(lambda), v_inf(V_inf) {}
	
	ChampPotentiels(ChampPotentiels const& autre) : Nx(autre.getNx()), Ny(autre.getNy()), Nz(autre.getNz()), lambda(autre.getlambda()) {}
	
	//getters
	unsigned int getNx() const;
	unsigned int getNy() const;
	unsigned int getNz() const;
	double getlambda() const;
	double get_v_inf() const;
	Grand_Cube get_grand_cube() const;
	Cube get_cube(unsigned int i, unsigned int j, unsigned int k) const;
	
	//methodes initialise
	void initialise_grand_cube();
	void initialise(double v, Chaine_Montagne const& chaine);
	void calcule(double v, double s, double n, bool aff, Chaine_Montagne const& CHAINE);

    //methodes affiche
    void affiche_potentiel() const;
    void affiche_laplacien() const;

    //methode calcul laplaciens
    void calcule_laplacien(Chaine_Montagne const& chaine);
    
    //methodes pour resoudre l equation de Laplace
   
    void resolution(double s, double n, bool v, Chaine_Montagne const& chaine) ;
    double erreur();
    void iteration();
    
    //methode calcul vitesse au cube (i,j,k)
    Coordonnees vitesse(double i, double j, double k) const;
    
    //methode affiche vitesse
    void affiche_vitesse() const;
    
    //methode dessine
    virtual void dessine_sur(SupportADessin& support) override
    { support.dessine(*this); }
    


	protected://=====================================================================================		

	//nombre de cubes 
	unsigned int Nx;
	unsigned int Ny;
	unsigned int Nz;
	
	//pas d echantillonage
	double lambda;
	
	//environnement
	Grand_Cube grand_cube;
    double v_inf;
};







