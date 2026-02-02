#include <iostream>
#include <vector>
#include "Montagne.h"
#include "Vecteur2D.h"
#include <forward_list>
#include "dessinable.h"
#include "systeme.h"

using namespace std;


int main() {
	Montagne a(15.0,15.0,18.0,5.0,5.0);
	Montagne b(2.0,22.0,12.0,12.0,3.0);
	Montagne c(20.0,2.0,15.0,8.0,4.0);
	
	vector<Montagne> CHAINE;
	CHAINE.push_back(a);
	CHAINE.push_back(b);
	CHAINE.push_back(c);
	
	// création d'une montagne
	Chaine_Montagne chaine(CHAINE);

	//affichage des hauteurs
	chaine.affiche_chaine(30,30);
	
	return 0;
}



