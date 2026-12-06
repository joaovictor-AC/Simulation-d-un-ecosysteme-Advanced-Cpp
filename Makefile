
main : main.cpp FabriqueBestioles.o FabriqueBestiolesStd.o FabriqueComportements.o Aquarium.o Bestiole.o BestioleStd.o Milieu.o Gregaire.o Kamikaze.o Peureuse.o Prevoyante.o PersoMultiples.o
	g++ -O2 -Wall -std=c++11 -o main main.cpp FabriqueBestioles.o FabriqueBestiolesStd.o FabriqueComportements.o Aquarium.o Bestiole.o BestioleStd.o Milieu.o Gregaire.o Kamikaze.o Peureuse.o Prevoyante.o PersoMultiples.o -I . -lX11 -lpthread

FabriqueBestioles.o : FabriqueBestioles.h FabriqueBestioles.cpp FabriqueComportements.h distributionComportement.h Bestiole.h Aleatoire.h
	g++ -O2 -Wall -std=c++11 -c FabriqueBestioles.cpp -I .

FabriqueBestiolesStd.o : FabriqueBestiolesStd.h FabriqueBestiolesStd.cpp FabriqueBestioles.h BestioleStd.h Bestiole.h ConfigurationAquarium.h Aleatoire.h
	g++ -O2 -Wall -std=c++11 -c FabriqueBestiolesStd.cpp -I .

FabriqueComportements.o : FabriqueComportements.h FabriqueComportements.cpp distributionComportement.h Comportement.h Gregaire.h Peureuse.h Kamikaze.h Prevoyante.h PersoMultiples.h
	g++ -O2 -Wall -std=c++11 -c FabriqueComportements.cpp -I .

Aquarium.o : Aquarium.h Aquarium.cpp Milieu.h
	g++ -O2 -Wall -std=c++11 -c Aquarium.cpp -I .

Bestiole.o : Bestiole.h Bestiole.cpp Comportement.h Gregaire.h Aleatoire.h Yeux.h Oreilles.h Carapace.h Nageoires.h Camouflage.h
	g++ -O2 -Wall -std=c++11 -c Bestiole.cpp -I .

BestioleStd.o : BestioleStd.h BestioleStd.cpp Bestiole.h
	g++ -O2 -Wall -std=c++11 -c BestioleStd.cpp -I .

Milieu.o : Milieu.h Milieu.cpp FabriqueBestioles.h FabriqueComportements.h
	g++ -O2 -Wall -std=c++11 -c Milieu.cpp -I .

Gregaire.o : Gregaire.h Gregaire.cpp Comportement.h
	g++ -O2 -Wall -std=c++11 -c Gregaire.cpp -I .

Kamikaze.o : Kamikaze.h Kamikaze.cpp Comportement.h
	g++ -O2 -Wall -std=c++11 -c Kamikaze.cpp -I .

Peureuse.o : Peureuse.h Peureuse.cpp Comportement.h
	g++ -O2 -Wall -std=c++11 -c Peureuse.cpp -I .

Prevoyante.o : Prevoyante.h Prevoyante.cpp Comportement.h
	g++ -O2 -Wall -std=c++11 -c Prevoyante.cpp -I .

PersoMultiples.o : PersoMultiples.h PersoMultiples.cpp Comportement.h
	g++ -O2 -Wall -std=c++11 -c PersoMultiples.cpp -I .

clean:
	rm -rf *.o main

# Recompiler les utilisateurs des constantes quand Bestiole.h change.
Aquarium.o Milieu.o Gregaire.o Kamikaze.o Peureuse.o Prevoyante.o PersoMultiples.o FabriqueComportements.o FabriqueBestiolesStd.o BestioleStd.o: Bestiole.h

# Les changements des options de compilation reconstruisent tous les objets.
FabriqueBestioles.o FabriqueBestiolesStd.o FabriqueComportements.o Aquarium.o Bestiole.o BestioleStd.o Milieu.o Gregaire.o Kamikaze.o Peureuse.o Prevoyante.o PersoMultiples.o: Makefile
