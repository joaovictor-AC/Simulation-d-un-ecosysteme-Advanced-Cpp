#include "Nageoires.h"

// Multiplicateur neutre : aucune acceleration par defaut.
Nageoires::Nageoires() : nu( 1. ) {}
Nageoires::Nageoires( double n ) : nu( n ) {}
