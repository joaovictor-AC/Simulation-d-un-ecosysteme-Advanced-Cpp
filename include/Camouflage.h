#ifndef _CAMOUFLAGE_H_
#define _CAMOUFLAGE_H_
// Reduit la detection lorsque psi atteint la sensibilite du capteur adverse.
class Camouflage
{
public :
   double psi;     // capacité de camouflage, dans [psiMin ; psiMax] ⊂ [0 ; 1]
   Camouflage(); // Aucun camouflage par defaut.
   explicit Camouflage( double p );
};
#endif
