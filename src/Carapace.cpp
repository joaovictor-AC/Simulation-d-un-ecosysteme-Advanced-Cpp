#include "Carapace.h"

// Diviseurs neutres : mortalite et vitesse inchangees.
Carapace::Carapace() : omega( 1. ), eta( 1. ) {}
Carapace::Carapace( double o, double e ) : omega( o ), eta( e ) {}
