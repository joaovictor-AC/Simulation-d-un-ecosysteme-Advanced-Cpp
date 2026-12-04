#ifndef _FABRIQUE_COMPORTEMENTS_H_
#define _FABRIQUE_COMPORTEMENTS_H_

#include "distributionComportement.h"
#include <memory>

class Comportement;

class FabriqueComportements
{
public:
    static std::unique_ptr<Comportement> creer(TypeComportement type);
};

#endif