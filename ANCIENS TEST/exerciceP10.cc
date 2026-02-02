#include <iostream>                                                                                                                                                                                                                                                    
#include "text_viewer.h"
#include "Potentiel.h"
#include "Montagne.h"
#include "Ciel.h"
#include "dessinable.h"
#include "systeme.h"

using namespace std;

int main()
{
	
 //creation du champs potentiel
 ChampPotentiels champs(30.0,30.0,30.0,20.0/29.0);
 
 //creation de la montagne
 Montagne a(15.0,15.0,15.0,5.0,5.0);
 
 //initialisation et resolution de l equation de Laplace pour le champs potentiel
 champs.initialise(20.0,a);
 champs.calcule_laplacien(a);
 champs.resolution(2.261843e-5, 5000, false, 20.0/29.0);
 
 //creation du ciel
 Ciel ciell(champs,20.0);
 

  /* Nous voulons un support à dessin :                          *
   * ici un TextViewer qui écrit sur cout                        */
  TextViewer ecran(cout);
  
  // Nous voulons un contenu à dessiner
  Systeme c(ciell, a, champs);

  // Nous dessinons notre contenu  sur notre support à dessin précédent
  c.dessine_sur(ecran);

  return 0;
}
