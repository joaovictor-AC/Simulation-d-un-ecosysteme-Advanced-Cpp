#include "PersoMultiples.h"
#include "Bestiole.h"
#include "Gregaire.h"
#include "Peureuse.h"
#include "Kamikaze.h"
#include "Prevoyante.h"
#include "Aleatoire.h"
#include <memory>

namespace {
constexpr int DUREE_PERSONNALITE_MIN = 50;
constexpr int DUREE_PERSONNALITE_MAX = 149;
}

PersoMultiples::PersoMultiples()
   : courant( nullptr ), compteur( 0 ), vitesseNormale( 0. ), init( false )
{
}

// Le clone conserve la phase courante sans partager la strategie interne.
PersoMultiples::PersoMultiples( const PersoMultiples & p )
   : courant( p.courant ? std::unique_ptr<Comportement>( p.courant->clone() ) : nullptr ),
     compteur( p.compteur ), vitesseNormale( p.vitesseNormale ), init( p.init )
{
}

void PersoMultiples::changer( Bestiole & b )
{
   b.setVitesse( vitesseNormale ); // annule une éventuelle fuite en cours

   switch ( Aleatoire::entier( 0, 3 ) ) { // jamais PersoMultiples : pas de récursion
      case 0 : courant.reset( new Gregaire() );   break;
      case 1 : courant.reset( new Peureuse() );   break;
      case 2 : courant.reset( new Kamikaze() );   break;
      default: courant.reset( new Prevoyante() ); break;
   }
   compteur = Aleatoire::entier( DUREE_PERSONNALITE_MIN,
                                 DUREE_PERSONNALITE_MAX );
}

void PersoMultiples::agir( Bestiole & b, const std::vector<Bestiole*> & proches, Bestiole * plusProche )
{
   // Memorise la vitesse avant que la strategie deleguee puisse l'alterer.
   if ( !init ) { vitesseNormale = b.getVitesse(); init = true; }

   // La duree se compte en appels de comportement, donc en pas de simulation.
   if ( courant == nullptr || --compteur <= 0 )
      changer( b );

   courant->agir( b, proches, plusProche );
}
