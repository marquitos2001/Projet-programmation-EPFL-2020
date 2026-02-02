#include <iostream>
#include <vector>
#include "Vecteur2D.h"
#include "Montagne.h"
#include "Potentiel.h"
#include <iomanip> 
using namespace std;

typedef vector<vector<vector<Cube> > > Grand_Cube;
double int_a_double(int a);


// methodes classe CHAMPS POTENTIELS //=========================================================================

//getters
unsigned int ChampPotentiels::getNx() const {
	return Nx;
}
unsigned int ChampPotentiels::getNy() const{
	return Ny;}
unsigned int ChampPotentiels::getNz() const{
	return Nz;
}
double ChampPotentiels::getlambda() const {
	return lambda;
}
double ChampPotentiels::get_v_inf() const {
	return v_inf;
	};
Grand_Cube ChampPotentiels::get_grand_cube() const {
	return grand_cube;
	};
Cube ChampPotentiels::get_cube(unsigned int i, unsigned int j, unsigned int k) const {
	return grand_cube[i][j][k];
}


//methodes initialise
void ChampPotentiels::initialise_grand_cube() {
	
	//creation d un objet coordonnees
	Coordonnees coord(0.0, 0.0, 0.0);
	
	//creation de deux vecteur nuls
	Vecteur2D un(0.0,0.0);
	Vecteur2D deux(un);
	
	//creation d un objet potentiel dont les vecteurs sont nuls
	Potentiel p(un, deux);
	
	//creation d un cube 
	Cube c(p, coord);
	
	//creation de l environnement
	grand_cube = vector<vector<vector<Cube > > > (Nx, vector<vector<Cube> >(Ny, vector<Cube> (Nz, c)));
}
void ChampPotentiels::initialise( double v, Chaine_Montagne const& chaine) {
	    
	    //creation de l environnement
	    
	    //creation d un environnement vide
	    initialise_grand_cube();
	    
	    //allocation dynamique de la memoire 
	    double* z_k(new double(0.));
	    double* y_j(new double(0.));
	    double* pot_x(new double(0.));
	    double* pot_y(new double(0.));
	    
		for (unsigned int i(0) ; i < Nx; ++i) {
			for(unsigned int j(0); j < Ny; ++j) {
				for(unsigned int k(0); k < Nz ; ++k) {
					
					//initialisation des laplaciens a zero
					 grand_cube[i][j][k].setLaplacienCube(0.0,0.0);
					 
					 //calcul des coordonnees
					 *z_k = int_a_double(k)*lambda;
					 *y_j = (int_a_double(j) - ((int_a_double(Nx) -1.0)/2.0))*lambda;
					 
					 //calcul des potentiels
					 *pot_x = (-v/2.0)*(*z_k);
					 *pot_y = (v/2.0)*(*y_j);
					 
					
					//conditions au bords
					if ((i == 0) or (i==Nx-1) or (j==0) or (j==Ny-1) or (k==0) or (k==Nz-1)) {
						
						//calcul des potentiels
						grand_cube[i][j][k].setPotentielCube(*pot_x, *pot_y);
					}
					
                    
                         //condition sous la montagne
                    if ((int_a_double(k) <chaine.altitude(i,j)))  {
						
						    //affectation des potentiels a zero
					        grand_cube[i][j][k].setPotentielCube(0.0,0.0);
					
					} else {
						
						 //calcul des potentiels
				         grand_cube[i][j][k].setPotentielCube(*pot_x, *pot_y);                    

					 } 
				}
			}
		}
		
		//desallocation de la memoire
		delete z_k;
		z_k=nullptr;
		
		delete y_j;
		y_j=nullptr;
		
		delete pot_x;
		pot_x=nullptr;
		
		delete pot_y;
		pot_y=nullptr;
		
		
	}


//methode calcul laplacien	
void ChampPotentiels::calcule_laplacien(Chaine_Montagne const& chaine){
	
	//allocation dynamique de la memoire pour stocker les coordonnees du laplacien
	double* x(new double(0.0));
	double* y(new double(0.0));
	
	for (unsigned int i(1) ; i <= Nx - 2; ++i) {
			for(unsigned int j(1); j <= Ny-2; ++j) {
				for(unsigned int k(1); k <= Nz-2; ++k) { 
					
					 //condition sur la montagne
					 if ((chaine.altitude(i,j) <= int_a_double(k)))  
					 {
						
					    //calcul des coordonnees
                          *x= grand_cube[i-1.][j][k].getPotentielCubeX()
                              + grand_cube[i][j-1.][k].getPotentielCubeX()
                              + grand_cube[i][j][k-1.].getPotentielCubeX()
                              - 6.0*grand_cube[i][j][k].getPotentielCubeX()
                              + grand_cube[i+1.][j][k].getPotentielCubeX()
                              + grand_cube[i][j+1.][k].getPotentielCubeX()
                              + grand_cube[i][j][k+1.].getPotentielCubeX();



                         *y = grand_cube[i-1.][j][k].getPotentielCubeY()
                              + grand_cube[i][j-1.][k].getPotentielCubeY()
                              + grand_cube[i][j][k-1.].getPotentielCubeY()
                              - 6.0*grand_cube[i][j][k].getPotentielCubeY()
                              + grand_cube[i+1.][j][k].getPotentielCubeY()
                              + grand_cube[i][j+1.][k].getPotentielCubeY()
                              + grand_cube[i][j][k+1.].getPotentielCubeY();


                       //affectation des coordonnes au laplacien du cube (i,j,k)
                         grand_cube[i][j][k].setLaplacienCube(*x,*y);
					    	

	}
}
}
}

//desallocation de la memoire
delete x;
x=nullptr;
delete y;
y=nullptr;
}

				
//methodes affiche
void ChampPotentiels::affiche_potentiel() const {
	for (unsigned int i(0) ; i <Nx; ++i) {
			for(unsigned int j(0); j <Ny; ++j) {
				for(unsigned int k(0); k <Nz ; ++k) {
					
					//affiche coordonnes de chaque cube
			        cout << i << " " << j << " " << k  ;
			        
			        //affiche potentiel du cube (on utilise pas l operateur "<<" surcharge de la classe Vecteur2D pour pouvoir afficher les resultats sur gnuplot)
					cout << setprecision(14) << " " << grand_cube[i][j][k].getPotentielCube().getCoordX(); 
					cout << setprecision(14) << " " << grand_cube[i][j][k].getPotentielCube().getCoordY() << endl;
				}
			}
		}
	}
void ChampPotentiels::affiche_laplacien() const {
	for (unsigned int i(1) ; i <= Nx-2; ++i) {
			for(unsigned int j(1); j <= Ny-2; ++j) {
				for(unsigned int k(1); k <= Nz-2; ++k) {
					
					//affiche coordonnes de chaque cube
			        cout << i << " " << j << " " << k  ;
			        
			        //affiche laplacien du cube (on utilise pas l operateur "<<" surcharge de la classe Vecteur2D pour pouvoir afficher les resultats sur gnuplot)
					cout << setprecision(14) << " " << grand_cube[i][j][k].getLaplacienCubeX();
                    cout << setprecision(14) << " " << grand_cube[i][j][k].getLaplacienCubeY() << endl;
				}
			}
		}
	}			


//================================

//methodes pour resoudre l equation de Laplace
double ChampPotentiels::erreur(){
	//allocation dynamique de la memoire pour stocker l erreur
	double* error(new double(0.0));
	
	for (unsigned int i(1) ; i < Nx; ++i) {
			for(unsigned int j(1); j < Ny; ++j) {
				for(unsigned int k(1); k < Nz ; ++k) {
					//calcul de l erreur
					*error += grand_cube[i][j][k].getLaplacienCube().norme2();
				}
			}
		}
		return *error;
		
		//desallocation de la memoire
		delete error;
		error=nullptr;
		
}
void ChampPotentiels::iteration() {
	
	//allocation dynamique de la memoire
	double* epsilon(new double(0.1));
	double* lapl_x(new double(0.));
	double* lapl_y(new double(0.));
	
	for (unsigned int i(0) ; i < Nx-1; ++i) {
			for(unsigned int j(0); j < Ny-1; ++j) {
				for(unsigned int k(0); k < Nz-1; ++k) {
					
					//calcul du laplacien du cube (i,j,k)
					*lapl_x = grand_cube[i][j][k].getLaplacienCubeX();
					*lapl_y = grand_cube[i][j][k].getLaplacienCubeY();
					
					//affectation au potentiel du cube (i,j,k)
					grand_cube[i][j][k].setPotentielCube(
					grand_cube[i][j][k].getPotentielCubeX()+ (*lapl_x)*(*epsilon),
					grand_cube[i][j][k].getPotentielCubeY() + (*lapl_y)*(*epsilon)
					);
					
}
}
}

//desallocation de memoire
delete epsilon;
epsilon=nullptr;

delete lapl_x;
lapl_x=nullptr;

delete lapl_y;
lapl_y=nullptr;

}
void ChampPotentiels::resolution(double s, double n, bool v, Chaine_Montagne const& chaine) {
	
	//allocation dynamique de la memoire pour stocker l altitude
	double* ptr_erreur(new double(erreur()));
	
	//compteur
	int i(1);
	
	do {
		
		//appel a iteration() pour recalculer les potentiels avec des laplaciens plus precis
		iteration();
		
		//recalcul des laplaciens
		calcule_laplacien(chaine);
		
		//recalcul de l erreur avec des laplaciens plus precis
		*ptr_erreur=erreur();

        //rajout d une iteration
		++i;
		
		//possibilite d afficher le systeme a chaque iteration
		if (v==true) {
			affiche_potentiel();
			affiche_laplacien();
		}
		
		//a repeter tant que l erreur et par dessus un seuil et le nombre d iterations en dessous un nombre d iterations maximal
	} while ((*ptr_erreur>s) and (i < n));
	
	//desallocation de la memoire
	delete ptr_erreur;
	ptr_erreur=nullptr;
}

//methode calcule de vitesse au cube (i,j,k)
Coordonnees ChampPotentiels::vitesse(double i, double j, double k) const {
	
	//allocation dynamique de la memoire pour stocker l altitude
	Coordonnees* coord(new Coordonnees());
	double* v_x(new double(0.));
	double* v_y(new double(0.));
	double* v_z(new double(0.));
	
	//conditions aux bords
	if ((i == 0) or (i==Nx-1) or (j==0) or (j==Ny-1) or (k==0) or (k==Nz-1)) {
		(*coord).setCoordX(0.0);
		(*coord).setCoordY(0.0);
		(*coord).setCoordZ(0.0);
	} else {
		
		//calcul de la vitesse au cube (i,j,k)
		*v_x = grand_cube[i][j+1][k].getPotentielCube().getCoordY() 
	       - grand_cube[i][j-1][k].getPotentielCube().getCoordY() 
	       - grand_cube[i][j][k+1].getPotentielCube().getCoordX()
	       + grand_cube[i][j][k-1].getPotentielCube().getCoordX();
	       
	    *v_y = -grand_cube[i+1][j][k].getPotentielCube().getCoordY() 
	       + grand_cube[i-1][j][k].getPotentielCube().getCoordY();
	       
	    *v_z = grand_cube[i+1][j][k].getPotentielCube().getCoordX() 
	       - grand_cube[i-1][j][k].getPotentielCube().getCoordX();
	       
	     
	     //affectation de cette vitesse a l instance COORDONNEE retournee par la methode
	    (*coord).setCoordX((1.0/(2.0*lambda))*(*v_x));
	       
	    (*coord).setCoordY((1.0/(2.0*lambda))*(*v_y));    
	      
	    (*coord).setCoordZ((1.0/(2.0*lambda))*(*v_z));  
}
	
	return *coord;
	
	//desallocation de la memoire
	delete coord;
	coord=nullptr;
	
	delete v_x;
	v_x=nullptr;
	
	delete v_y;
	v_y=nullptr;
	
	delete v_z;
	v_z=nullptr;
	       
	 
}

//methode affichage des vitesses
void ChampPotentiels::affiche_vitesse() const {
	for (unsigned int i(1) ; i < Nx; ++i) {
			for(unsigned int j(0); j < Ny; ++j) {
				for(unsigned int k(0); k < Nz; ++k) {
	          
	                //affichage de la vitesse au cube (i,j,k) format: i j k Ay Az vx vy vz V2
					cout << setprecision(14) 
					     << i << " " << j << " " << k << " ";
					
					cout << setprecision(14) 
					     << grand_cube[i][j][k].getPotentielCubeX() << " " << grand_cube[i][j][k].getPotentielCubeY() << " ";
					
					cout << setprecision(6) 
					     << vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordX() << " "
					     << vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordY() << " "
					     << vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordZ() << " " ;
					
					cout << vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordX()*vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordX() 
					+ vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordY()*vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordY() 
					+ vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordZ()*vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordZ() << endl;
				
					
				}
			}
		}
	
}

//initialisation complete pour instance de class CHAMPS POTENTIEL
void ChampPotentiels::calcule(double v, double s, double n, bool aff, Chaine_Montagne const& CHAINE) {
	initialise(v, CHAINE);
	calcule_laplacien(CHAINE);
	resolution(s, n, aff, CHAINE);
}

// methodes classe POTENTIEL //=================================================================================

//setters
void Potentiel::setLaplacien (double x, double y) {
		laplacien.setCoord(x,y);
	};
void Potentiel::setPotentiel (double x, double y) {
		potentiel.setCoord(x,y);
	};


//getters	
Vecteur2D Potentiel::getLaplacien() const {
		return laplacien;
	};
double Potentiel::getLaplacienX() const {
	return laplacien.getCoordX();
}
double Potentiel::getLaplacienY() const {
	return laplacien.getCoordY();
}
Vecteur2D Potentiel::getPotentiel() const{
		return potentiel;
	};
double Potentiel::getPotentielX() const {
	return potentiel.getCoordX();
}
double Potentiel::getPotentielY() const {
	return potentiel.getCoordY();
}
	
// methodes classe COORDONNEES //===============================================================================

//setters
void Coordonnees::setCoordX(double X) {
		x=X;
	};
void Coordonnees::setCoordY(double Y) {
		y=Y;
	};
void Coordonnees::setCoordZ(double Z) {
		z=Z;
	};

//getters
double Coordonnees::getCoordX() const{
		return x;
	};
double Coordonnees::getCoordY() const{
		return y;
	};
double Coordonnees::getCoordZ() const{
		return z;
	};
	

	
// methodes classe CUBE //======================================================================================

//setters
void Cube::setLaplacienCube(double x, double y) {
		
		p.setLaplacien(x,y);
	};
void Cube::setPotentielCube(double x, double y) {
		
		p.setPotentiel(x,y);
	};
void Cube::setCoordXCube (double a) {
	c.setCoordX(a);
}
void Cube::setCoordYCube (double a) {
	c.setCoordY(a);
}
void Cube::setCoordZCube (double a) {
	c.setCoordZ(a);
}	

//getters
Vecteur2D Cube::getLaplacienCube() const {
		return p.getLaplacien();
	};
double Cube::getLaplacienCubeX() const {
	return p.getLaplacienX();
}
double Cube::getLaplacienCubeY() const{
	return p.getLaplacienY();
}
Vecteur2D Cube::getPotentielCube() const{
		return p.getPotentiel();
	};
double Cube::getPotentielCubeX() const{
	return p.getPotentielX();
}
double Cube::getPotentielCubeY() const {
	return p.getPotentielY();
}
double Cube::getCoordXCube() const{
	return c.getCoordX();
}
double Cube::getCoordYCube() const{
	return c.getCoordY();
}
double Cube::getCoordZCube() const{
	return c.getCoordY();
}				
	
// ================================================================================================================


ostream& operator<<(ostream& sortie, ChampPotentiels const& champ) {
	for (unsigned int i(1) ; i < champ.getNx(); ++i) {
			for(unsigned int j(0); j < champ.getNy(); ++j) {
				for(unsigned int k(0); k < champ.getNz(); ++k) {
	
					sortie << setprecision(14) << i << " " << j << " " << k << " "
					<< champ.get_grand_cube()[i][j][k].getPotentielCubeX() << " " << champ.get_grand_cube()[i][j][k].getPotentielCubeY() << " ";
					sortie << setprecision(6) << champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordX() << " " << 
					champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordY() << " "
					 << champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordZ() << " " ;
					sortie << champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordX()*champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordX() 
					+ champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordY()*champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordY() 
					+ champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordZ()*champ.vitesse(int_a_double(i), int_a_double(j), int_a_double(k)).getCoordZ() << endl;
				
					
				}
			}
		}
	return sortie;
}

double int_a_double(int a) {
	double b(a);
	return b;
}
