#pragma once
#include "support_a_dessin.h"

#include <iostream>

class TextViewer :public SupportADessin {
	
 public:
 TextViewer(std::ostream& flot_autre)
    : flot(flot_autre)
  {};
  virtual ~TextViewer() = default;
  // on ne copie pas les TextViewer
  TextViewer(TextViewer const&)            = delete; 
  TextViewer& operator=(TextViewer const&) = delete;
   // mais on peut les déplacer
  TextViewer(TextViewer&&)            = default; 
  TextViewer& operator=(TextViewer&&) = default;
	
  virtual void dessine(Montagne const& a_dessiner) override;
  virtual void dessine(Ciel const& a_dessiner) override;
  virtual void dessine(ChampPotentiels const& a_dessiner) override;
  virtual void dessine(Systeme const& a_dessiner) override;
  virtual void dessine(Chaine_Montagne const& a_dessiner) override;
  private:
  std::ostream& flot;
};
