#ifndef YEUX_H
#define YEUX_H
// Capteur directionnel : portee, ouverture et sensibilite au camouflage.
class Yeux {
public :
   double distance;
   double angle; // Ouverture totale du champ de vision, en radians.
   double gamma; // Detection si gamma depasse le camouflage adverse.
   Yeux();
   Yeux( double d, double a, double g );
};
#endif
