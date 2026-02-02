#pragma once

namespace Physique {

//R est la constante des gaz parfaits
	extern const double R(8.3144621);

//Masse molaire de l'air sec
	extern const double M_sec(0.02896);

//Masse molaire de la vapeur
	extern const double M_vap(0.0180153);

//Taux d'humidité
	extern const double tau(0.008);

//Constante gravitationelle
	extern const double g(9.80665);

//Pression de référence
	extern const double P_ref(101325.0);
	
//Enthalpie par unité de masse
	const double T_sol(284.5); // Température du sol
	extern const double h_inf(7./2.*(R/M_sec)*T_sol);
	
//Constante de Bernoulli
	const double v_inf(20.0); //Vitesse
	extern const double Bern((1./2.)*v_inf*v_inf+h_inf);

};
