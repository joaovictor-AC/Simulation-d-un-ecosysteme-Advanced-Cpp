#include "Oreilles.h"

// Sensibilite nulle : aucune detection par defaut.
Oreilles::Oreilles() : distance(0.), gamma(0.) {}
Oreilles::Oreilles( double d, double g ) : distance(d), gamma(g) {}
