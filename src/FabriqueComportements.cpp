#include "FabriqueComportements.h"

#include "Gregaire.h"
#include "Peureuse.h"
#include "Kamikaze.h"
#include "Prevoyante.h"
#include "PersoMultiples.h"

std::unique_ptr<Comportement>
FabriqueComportements::creer(TypeComportement type)
{
    switch (type)
    {
        case TypeComportement::GREGAIRE:
            return std::unique_ptr<Comportement>(new Gregaire());

        case TypeComportement::PEUREUSE:
            return std::unique_ptr<Comportement>(new Peureuse());

        case TypeComportement::KAMIKAZE:
            return std::unique_ptr<Comportement>(new Kamikaze());

        case TypeComportement::PREVOYANTE:
            return std::unique_ptr<Comportement>(new Prevoyante());

        case TypeComportement::MULTIPLE:
            return std::unique_ptr<Comportement>(new PersoMultiples());
    }

    return nullptr; // Type inconnu : aucun comportement cree.
}
