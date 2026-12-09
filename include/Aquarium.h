#ifndef _AQUARIUM_H_
#define _AQUARIUM_H_

#include <memory>
#include <CImg.h>

class Statistiques;

class Milieu;

// Pilote l'affichage, les commandes et l'enregistrement de la simulation.
class Aquarium : public cimg_library::CImgDisplay
{
private:
    std::unique_ptr<Milieu> flotte;
    int delay;

public:
    Aquarium(int width, int height, int _delay);
    ~Aquarium(void);

    Milieu &getMilieu(void) { return *flotte; }

    void run(Statistiques &statistiques);
};

#endif
