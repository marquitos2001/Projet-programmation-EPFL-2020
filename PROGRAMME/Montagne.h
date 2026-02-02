#pragma once
#include "dessinable.h"
#include "support_a_dessin.h"
#include <vector>
#include "Vecteur2D.h"
#include <iostream>


typedef std::vector<Montagne> Chaine;
void affiche_mont_ext(Montagne const& a);
std::ostream& operator<<(std::ostream& sortie, Montagne const& a);
std::ostream& operator<<(std::ostream& sortie, Chaine_Montagne const& CHAINE);

class Montagne : public Dessinable {
	
  private :  //=====================================================================================
  
	// coord du centre
	double x0;
	double y0;
	
	// hauteur de la montagne
	double h;
	
	// coeff etalement
	double etal_x;
	double etal_y;
	
  public :  //=====================================================================================
  
  //constructeur et constructeur par defaut de la montagne
  Montagne(double x0_autre=0, double y0_autre=0, double h_autre=0, double ex=0, double ey=0) : x0(x0_autre), y0(y0_autre), h(h_autre), etal_x(ex), etal_y(ey) {};
  
  //getters
  double get_x0();
  double get_y0();
  double get_h();
  double get_e_x();
  double get_e_y();
  
  //methode quiretourne la hauteur de la montagne au point (i,j)
  double altitude(unsigned int i, unsigned int j) const& ;
  
  //methode dessine
  virtual void dessine_sur(SupportADessin& support) override
    { support.dessine(*this); } 

}; 

class Chaine_Montagne : public Dessinable  {
	private:
	
	Chaine chaine;
	unsigned int Nx;
	unsigned int Ny;
	
	public:
	
	//getters
	Chaine get_chaine() const& {return chaine;};
	unsigned int get_nx() const& {return Nx;};
	unsigned int get_ny() const& {return Ny;};
	
	//setters
	void set_nx(int const& x) {Nx=x;};
	void set_ny(int const& y) {Ny=y;};
	void set_chaine(Montagne m) { chaine.push_back(m);};
	
	//constructeur
	Chaine_Montagne(Chaine const& CHAINE) : chaine(CHAINE) {};
	
	//methode affiche
	void affiche_chaine(unsigned int Nx, unsigned int Ny) const&;
	
	//mehtode qui retourne l altitude de la chaine au point (i,j)
	double altitude(unsigned int i, unsigned int j) const&;
	
	//methode dessine
    virtual void dessine_sur(SupportADessin& support) override
     { support.dessine(*this); }
};



