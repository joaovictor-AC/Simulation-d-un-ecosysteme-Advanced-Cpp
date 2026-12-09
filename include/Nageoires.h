#ifndef _NAGEOIRES_H_
#define _NAGEOIRES_H_
// Accelere le mouvement sans modifier la vitesse de croisiere stockee.
class Nageoires
{
public :
   double nu;      // multiplie la vitesse, dans [1 ; nuMax]
   Nageoires();
   explicit Nageoires( double n );
};
#endif
