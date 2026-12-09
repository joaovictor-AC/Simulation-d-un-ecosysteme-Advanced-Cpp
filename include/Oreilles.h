#ifndef OREILLES_H
#define OREILLES_H
// Capteur omnidirectionnel, limite par la portee et le camouflage adverse.
class Oreilles {
public :
   double distance;
   double gamma; // Detection si gamma depasse le camouflage adverse.
   Oreilles();
   Oreilles( double d, double g );
};
#endif
