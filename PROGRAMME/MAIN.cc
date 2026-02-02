#include <iostream>
#include <vector>
#include "Montagne.h"
#include "Vecteur2D.h"
#include <forward_list>
#include "dessinable.h"
#include "systeme.h"
#include "text_viewer.h"
#include "Potentiel.h"
#include "Ciel.h"
#include <cmath>
#include <string>
#include <fstream>


using namespace std;

void demander_int_pos(double& x, string c);
void demander_dbl_pos(double& x, string c);
void demander_montagne(double x0, double y0, double h, double ex, double ey);
void demander_chaine(double n, Chaine_Montagne& CHAINE);
void demander_bool(bool a, double i);

int main() {

//allocation dynamique de la memoire
double* Nx(new double(0.0));
string* nx(new string("Nx"));
double* Ny(new double(0.0));
string* ny(new string("Ny"));
double* Nz(new double(0.0));
string* nz(new string("Nz"));
double* Lambda(new double(0.0));
string* lambda(new string("Lambda"));
double* V_inf(new double(0.0));
string* v_inf(new string("v_inf"));
double* Nb_mont(new double(0.0));
string* nb_mont(new string("Nombre de montagnes"));
double* Seuil(new double(0.0));
string* seuil(new string("Seuil"));
double* It(new double(0.0));
string* it(new string("Nombre d'itérations maximal"));
bool* Aff(new bool(false));
double* Oui(new double(0.0));
string* oui(new string("0. Oui // 1. Non"));
Chaine* liste(new Chaine());
Chaine_Montagne* CHAINE(new Chaine_Montagne(*liste));
	
	
//interface de l utilisateur //===================================================================================================================================



//demande des attributs de CHAMP POTENTIEL //========================================================================
cout << "Étape 1: cŕeation du monde"<< endl<< endl;
cout << "Entrez les dimension du monde (entiers positifs): " << endl;

//dimensions du CHAMP POTENTIEL
demander_int_pos(*Nx, *nx);
demander_int_pos(*Ny, *ny);
demander_int_pos(*Nz, *nz);

//pas d echantillonage
cout << "Entrez le pas d'échantillonage (ŕeel positif): " << endl;
demander_dbl_pos(*Lambda, *lambda);

//vitesse infinie
cout << "Entrez la vitesse infinie (réel positif): " << endl;
demander_dbl_pos(*V_inf, *v_inf);

//seuil pour l equation de Laplace
cout << "Entrez le seuil d'erreur pour la résolution de l'équation de Laplace: " << endl;
demander_dbl_pos(*Seuil, *seuil);

//nombre maximal d iterations pour l equation de Laplace
cout << "Entrez le nombre d'itérations maximal pour la résolution de l'équation de Laplace: " << endl;
demander_int_pos(*It, *it);

//affichage a chaque iteration
cout << "Est-ce que vous voulez afficher le champ à chaque itération? (0. Oui // 1. Non): " << endl;
do {
demander_int_pos(*Oui, *oui);
} while ((*Oui!=0) and (*Oui!=1));
demander_bool(*Aff, *Oui);


//demande des attributs de CHAINE DE MONTAGNES //====================================================================
cout << "Étape 2: création de la chaîne de montagnes" << endl << endl;
cout << "Entrez le nombre de montagnes que vous désirez créer (entier positif): " << endl;

//nombre de montagnes
demander_int_pos(*Nb_mont, *nb_mont);

//attributs de chaque montagne de la chaine
demander_chaine(*Nb_mont, *CHAINE);



//================================================================================================================================================================



//creation du CHAMP POTENTIEL
ChampPotentiels* monde(new ChampPotentiels(*Nx,*Ny,*Nz,*Lambda));

//creation du CIEL
Ciel* ciel(new Ciel(*monde)); 

//creation du SYSTEME
Systeme S(*ciel, *CHAINE, *monde);

//initialisation du SYSTEME
S.initialise(*CHAINE,*V_inf, *Seuil, *It, *Aff ); 
S.set_dim_mont();

//affichage du SYSTEME
TextViewer ecran(cout);
S.dessine_sur(ecran);
//2.2621843e-5

		
//desallocation de la memoire
delete Nx; Nx=nullptr;
delete nx; nx=nullptr;
delete Ny; Ny=nullptr;
delete ny; ny=nullptr;
delete Nz; Nz=nullptr;
delete nz; nz=nullptr;
delete Lambda; Lambda=nullptr;
delete lambda; lambda=nullptr;
delete V_inf; V_inf=nullptr;
delete v_inf; v_inf=nullptr;
delete Nb_mont; Nb_mont=nullptr;
delete nb_mont; nb_mont=nullptr;
delete Seuil; Seuil=nullptr;
delete seuil; seuil=nullptr;
delete It; It=nullptr;
delete it; it=nullptr;
delete Aff; Aff=nullptr;
delete Oui; Oui=nullptr;
delete oui; oui=nullptr;
delete liste; liste=nullptr;
delete CHAINE; CHAINE=nullptr;
delete monde; monde=nullptr;
delete ciel; ciel=nullptr;
		

   return 0;
}


//methode qui demande un entier positif
void demander_int_pos(double& x, string c) {
double intpart;
do {
	//affiche ce que l on est en train de demander
	cout << c << " : ";
	
    //demande a l utilisateur d introduir l entier
	cin >> x;
	
	//repete jusqu a ce que le nombre introduit est un entier positif
} while ((x < 0) or (modf(x, &intpart) != 0));
	
}

//methode qui demande un réel positif
void demander_dbl_pos(double& x, string c) {
	do {
		//affiche ce que l on est en train de demander
		cout << c << " : ";
		
		//demande a l utilisateur d introduir l entier
		cin >> x;
		
		//repete jusqu a ce que le nombre introduit est un réel positif
	} while (x<=0);
}

//methode qui pose une question du type "oui ou non"
void demander_bool(bool a, double i) {

    //l utilisateur tappe "1" si la reponse est "non"
	if (i==1) {
		a=false;
	};
	
	//l utilisateur tappe "0" si la reponse est "oui"
	if (i==0) {
		a=true;
	};
}

//methode qui demande les attributs necessaires a la creation d une montagne
Montagne demander_montagne() {
	
	 //allocation dynamique de la memoire
	double* X0(new double(0.0)); 
	double* Y0(new double(0.0));
	double* H(new double(0.0));
	double* Ex(new double(0.0)); 
	double* Ey(new double(0.0));
	string* x0(new string("x0")); 
	string* y0(new string("y0"));
	string* h(new string("h"));
	string* ex(new string("e_x")); 
	string* ey(new string("e_y"));
	
	//demande des coordonnees du centre
	cout << "Coordonnées du centre (réels positifs)" << endl;
	demander_dbl_pos(*X0,*x0);
	demander_dbl_pos(*Y0,*y0);
	
	//demande de l hauteur
	cout << "Hauteur (réel positif)" << endl;
	demander_dbl_pos(*H,*h);
	
	//demande des etalements
	cout << "Étalement en x et y (réels positifs)" << endl;
	demander_dbl_pos(*Ex,*ex);
	demander_dbl_pos(*Ey,*ey);
	
	//creation de la montagne
	Montagne mont(*X0,*Y0,*H,*Ex,*Ey);
	return mont;
	
	//desallocation de memoire
	delete X0; X0=nullptr;
	delete Y0; Y0=nullptr;
    delete H; H=nullptr;
	delete Ex; Ex=nullptr;
	delete Ey; Ey=nullptr;
	delete x0; x0=nullptr;
	delete y0; y0=nullptr;
    delete h; h=nullptr;
	delete ex; ex=nullptr;
	delete ey; ey=nullptr;
	
	
	
}

//methode qui cree une chaine de montagnes
void demander_chaine(double n, Chaine_Montagne& CHAINE) {
	//compteur
	double i(1.0);
	
	do {
		//creer une nouvelle montagne en appelant demander_montagne()
		CHAINE.set_chaine(demander_montagne()); 
		
		//incremente le compteur
		++i;
		
	  //jusqu a ce qu on cree autant de montagnes que l utilisateur veux (entier passe en parametre)
	} while (i <= n);
	
}














