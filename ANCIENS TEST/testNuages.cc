#include <iostream>                                                                                                                                                                                                                                                    
#include <vector>
#include "Montagne.h"
#include "Vecteur2D.h"
#include "Potentiel.h"
#include "Ciel.h"
#include <cmath>


using namespace std;

int main() {
	
	// creation d une montagne
	Montagne a(15.0, 15.0, 15.0, 5.0, 5.0);
	
	// creation de l environnement
	ChampPotentiels Grand_cube1(30.0,30.0,30.0, 20.0/29.0);

    // initialisation de l environnement et calcul des potentiels
	Grand_cube1.initialise(20, a);
	
	// calcul des laplaciens
	Grand_cube1.calcule_laplacien(a);
 
    //resolution de l equation de Laplace
    Grand_cube1.resolution(2.2621843e-5, 5000, false, a);
    
    //cout << "========================================";
    
    //Création d'un nouveau ciel
    Ciel ciel(Grand_cube1,20.0);
    
    //affichage du ciel
    ciel.affiche();
		
}

	
	



