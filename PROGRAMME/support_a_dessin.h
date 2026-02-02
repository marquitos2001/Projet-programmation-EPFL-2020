#pragma once
class Montagne;
class Cube;
class ChampPotentiels;
class CubedAir;
class Systeme;
class Ciel;
class Chaine_Montagne;


 
class SupportADessin
{
 public:
  virtual ~SupportADessin() = default;
  SupportADessin(SupportADessin const&)            = delete; 
  SupportADessin& operator=(SupportADessin const&) = delete;
  SupportADessin(SupportADessin&&)            = default; 
  SupportADessin& operator=(SupportADessin&&) = default;
 
  SupportADessin() = default; 
 

 virtual void dessine(Ciel const& a_dessiner) = 0;
 virtual void dessine(Montagne const& a_dessiner) = 0;
 virtual void dessine(ChampPotentiels const& a_dessiner) = 0;
 virtual void dessine(Systeme const& a_dessiner) = 0;
 virtual void dessine(Chaine_Montagne const& a_dessiner) = 0;

};



