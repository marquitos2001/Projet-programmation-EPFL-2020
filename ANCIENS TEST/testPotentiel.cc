#include <iostream>                                                                                                                                                                                                                                                    
#include <vector>
#include "Montagne.h"
#include "Vecteur2D.h"
#include "Potentiel.h"
#include <cmath>

using namespace std;

int main() {
	
	// creation d une montagne
	Montagne a(15.0, 15.0, 15, 5.0, 5.0);
	
	// creation de l environnement
	ChampPotentiels Grand_cube(30.0,30.0,30.0, 20.0/29.0);

    // initialisation de l environnement et calcul des potentiels
	Grand_cube.initialise(20, a);
	
	// calcul des laplaciens
    Grand_cube.calcule_laplacien(a);
    
    //affichage
    cout << "Potentiels:" << endl;
    cout << "//===========================================" << endl;
    Grand_cube.affiche_potentiel();
    cout << "Laplaciens:" << endl;
    cout << "//===========================================" << endl;
    Grand_cube.affiche_laplacien();
	
}

	
	



