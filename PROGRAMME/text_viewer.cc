#include <iostream>
#include "text_viewer.h"
#include "Montagne.h"
#include "Potentiel.h"
#include "Ciel.h"
#include "systeme.h"

//methode dessiner pour la classe SYSTEME
void TextViewer::dessine(Systeme const& a_dessiner) {
	
	//affichage du systeme
	std::cout << a_dessiner << std::endl;
	
	//affichage de l attribut chaine de montagnes
	std::cout << a_dessiner.get_chaine_montagne() << std::endl;
	
	//affichage de l attribut champs potentiel
	a_dessiner.affiche_vitesse_sys();
	
	//affichage de l attribut ciel
	a_dessiner.affiche_ciel_sys();
}

//methode dessiner pour la classe MONTAGNE
void TextViewer::dessine(Montagne const& a_dessiner) {
	std::cout << a_dessiner;
}

//methode dessiner pour la classe CHAMPS POTENTIEL
void TextViewer::dessine(ChampPotentiels const& a_dessiner) {
	std::cout << a_dessiner;
}

//methode dessiner pour la classe CIEL
void TextViewer::dessine(Ciel const& a_dessiner) {
	std::cout << a_dessiner;
}

//methode dessiner pour la classe CHAINE DE MONTAGNES
void TextViewer::dessine(Chaine_Montagne const& a_dessiner) {
	std::cout << a_dessiner;
}
