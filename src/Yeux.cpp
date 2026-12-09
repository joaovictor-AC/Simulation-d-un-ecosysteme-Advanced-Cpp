#include "Yeux.h"

// Sensibilite nulle : aucune detection par defaut.
Yeux::Yeux() : distance(0.), angle(0.), gamma(0.) {}
Yeux::Yeux( double d, double a, double g ) : distance(d), angle(a), gamma(g) {}
