#ifndef DISTRIBUTION_COMPORTEMENT_H
#define DISTRIBUTION_COMPORTEMENT_H

#include <vector>

enum class TypeComportement {
    GREGAIRE,
    PEUREUSE,
    KAMIKAZE,
    PREVOYANTE,
    MULTIPLE
};

struct ConfigComportement {
    TypeComportement type;
    double probabilite; // Pourcentage ; la distribution doit totaliser 100.
};

using DistributionComportement = std::vector<ConfigComportement>;

#endif
