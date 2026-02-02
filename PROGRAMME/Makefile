CXX = g++
CC  = $(CXX)
        

all : MAIN

MAIN :  text_viewer.o Ciel.o dessinable.o Montagne.o Potentiel.o support_a_dessin.o systeme.o Vecteur2D.o MAIN.o

Ciel.o: Ciel.cc Ciel.h Potentiel.h Montagne.h dessinable.h \
 support_a_dessin.h Vecteur2D.h constantes.h
dessinable.o: dessinable.cc dessinable.h
Montagne.o: Montagne.cc Montagne.h dessinable.h support_a_dessin.h \
 Vecteur2D.h
Potentiel.o: Potentiel.cc Vecteur2D.h Montagne.h dessinable.h \
 support_a_dessin.h Potentiel.h
support_a_dessin.o: support_a_dessin.cc support_a_dessin.h
systeme.o: systeme.cc systeme.h Montagne.h dessinable.h \
 support_a_dessin.h Vecteur2D.h Ciel.h Potentiel.h
testMontagneP12.o: testMontagneP12.cc Montagne.h dessinable.h \
 support_a_dessin.h Vecteur2D.h systeme.h Ciel.h Potentiel.h
text_viewer.o: text_viewer.cc text_viewer.h support_a_dessin.h Montagne.h \
 dessinable.h Vecteur2D.h Potentiel.h Ciel.h systeme.h
Vecteur2D.o: Vecteur2D.cc Vecteur2D.h


















