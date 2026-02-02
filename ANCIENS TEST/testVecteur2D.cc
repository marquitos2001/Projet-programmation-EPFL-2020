
#include <iostream>
#include "Vecteur2D.h"
using namespace std;


int main() {
	
	//creation des vecteurs//
	Vecteur2D a(1.0, 2.0);
	Vecteur2D b(2.6, 3.5);
	Vecteur2D c(3.4, 5.3);
	Vecteur2D vecteur_nul;
	
	//test d addition//
	cout << a + b;
	cout << b + a;                                                
	
	//test d addition du vecteur nul//
	cout << a + vecteur_nul;
	cout << vecteur_nul + a;
	
	 //test de soustraction //
	cout << a - b;
	cout << b - a;
	
	//test de soustraction d un vecteur avec lui meme//
	cout << a - a;
	
	//test oppose//
	cout << -a;
	
	//test addition de l oppose//
	cout << a + (-b);
	
	//test multiplication scalaire//
	cout << a*3;
	cout << 3*a;

	
	//test produit scalaire//
	cout << (a)*(b) << endl;
	
	//test norme au carre//
	cout << a.norme2() << endl;
	
	//test norme//
	cout << b.norme() << endl;
	
	//test vecteur unitaire//
	cout << ~a;
	
	//corps du main//
	cout << "Le vecteur 1 est ";
		
    if (a == b) {
         cout << "égal au";
    } else {
         cout << "différent du";
    };

    cout << " vecteur 2," << endl << "et est ";
       
    if (a != c) {
         cout << "différent du";
    } else {
         cout << "égal au";
    }
         cout << " vecteur 3." << endl;
return 0;
}

