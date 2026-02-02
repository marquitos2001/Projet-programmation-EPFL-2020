#include <iostream>
#include <vector>
#include "Montagne.h"
#include "Vecteur2D.h"

using namespace std;

// affichage des hauteurs
void grille_init(vector<vector<Vecteur2D>>& grille);


// initialisation grille
void afficheH(vector<vector<Vecteur2D>>& s, Montagne a);




int main() {
	
	// création d'une montagne
	Montagne a(15, 15, 18, 5, 10);
	
	// création d'une grille
	vector<vector<Vecteur2D>> test;
	
	
	// initialisaton de la grille
	grille_init(test);

	//affichage des hauteurs
	afficheH(test, a);
	
	return 0;
}


void grille_init(vector<vector<Vecteur2D>>& grille) {
	
	grille.resize(30);

		for(double i(0.); i < 30; ++i) {
			grille[i] = vector<Vecteur2D>(30);
			
			for (double j(0.); j < 30; ++j) {
				grille[i][j].setCoord(i,j);
		} 
	}
}
void afficheH(vector<vector<Vecteur2D>>& s, Montagne a) {

	for(size_t i(0); i < s.size(); ++i) {
		for (size_t j(0); j<s[i].size(); ++j) {
			double h;
			h = a.altitude(s[i][j].getCoordX(), s[i][j].getCoordY());
			cout << i << " " << j << " " << h << endl;
		}
		cout << endl;
	}
};


