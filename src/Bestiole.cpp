#include "Bestiole.h"
#include "Milieu.h"
#include "Comportement.h"
#include "Aleatoire.h"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <string>

namespace
{
    constexpr double PI = 3.14159265358979323846;
}

int Bestiole::next = 0;

Bestiole::Bestiole(int ageLimite, double vitesseCroisiere,
                   double taille, double probaMortCollision, 
                    std::unique_ptr<Comportement> comportement)
    : id(++next),
      ageLimite(ageLimite),
      orientation(Aleatoire::reel(0., 2. * PI)),
      vitesse(vitesseCroisiere),
      vitesseCroisiere(vitesseCroisiere),
      taille(taille),
      probaMortCollision(probaMortCollision),
      comportement(std::move(comportement))

{
    if (!this->comportement)
        throw std::invalid_argument("Comportement obligatoire");
    if (ageLimite <= 0 || !std::isfinite(vitesseCroisiere) || vitesseCroisiere < 0. ||
        !std::isfinite(taille) || taille <= 0. || !std::isfinite(probaMortCollision) ||
        probaMortCollision < 0. || probaMortCollision > 1.)
        throw std::invalid_argument("Parametres de Bestiole invalides");
}

// La copie garde l'age et l'etat de vie ; clone() les reinitialise ensuite.
Bestiole::Bestiole(const Bestiole &b)
    : id(++next), age(b.age), ageLimite(b.ageLimite), x(b.x), y(b.y), orientation(b.orientation),
      vitesse(b.vitesse), vitesseCroisiere(b.vitesseCroisiere), taille(b.taille),
      probaMortCollision(b.probaMortCollision), marqueeMorte(b.marqueeMorte),
      comportement(b.comportement->clone()),
      yeux(b.yeux ? new Yeux(*b.yeux) : nullptr),
      oreilles(b.oreilles ? new Oreilles(*b.oreilles) : nullptr),
      carapace(b.carapace ? new Carapace(*b.carapace) : nullptr),
      nageoires(b.nageoires ? new Nageoires(*b.nageoires) : nullptr),
      camouflage(b.camouflage ? new Camouflage(*b.camouflage) : nullptr) {}
Bestiole::Bestiole(Bestiole &&) noexcept = default;
Bestiole &Bestiole::operator=(Bestiole &&) noexcept = default;
Bestiole::~Bestiole() = default;

void Bestiole::choisirMouvement( Milieu & monMilieu )
{
   if ( estMorte() ) return;

    // DÉTECTION : la bestiole détecte les bestioles proches avec ses capteurs
    Detection d = detecterProches(monMilieu.getBestioles());

    //Le comportement modifie orientation et/ou facteur de vitesse
    if (comportement)
        comportement->agir(*this, d.proches, d.plusProche);

}

void Bestiole::bouge(int xLim, int yLim, double fraction)
{
    if (xLim <= 0 || yLim <= 0)
        throw std::invalid_argument("Dimensions du milieu invalides");
    if (estMorte())
        return;
    // fraction represente un sous-pas ; l'axe vertical de l'image est inverse.
    double nx = x + std::cos(orientation) * getVitesseEffective() * fraction;
    double ny = y - std::sin(orientation) * getVitesseEffective() * fraction;
    // Repli sur les bords, y compris plusieurs rebonds dans un seul pas.
    const auto replier = [](double &position, int limite)
    {
        if (limite == 1)
        {
            position = 0.;
            return false;
        }
        // Une periode aller-retour suffit pour ramener tout depassement dans l'image.
        const double bord = limite - 1.;
        position = std::fmod(position, 2. * bord);
        if (position < 0.)
            position += 2. * bord;
        if (position > bord)
        {
            position = 2. * bord - position;
            return true;
        }
        return false;
    };
    // La branche reflechie inverse la composante de direction correspondante.
    if (replier(nx, xLim))
        setOrientation(PI - orientation);
    if (replier(ny, yLim))
        setOrientation(-orientation);
    x = nx;
    y = ny;
}
void Bestiole::collision(const Bestiole &autre)
{
    if (estMorte() || *this == autre)
        return;
    // Un seul tirage apres application de la carapace (pas p * p).
    if (Aleatoire::evenement(getProbaMortCollision()))
        mourir();
    else
        setOrientation(orientation + PI);
}
void Bestiole::vieillir()
{
    if (!estMorte() && ++age >= ageLimite)
        mourir();
}
double Bestiole::distance(const Bestiole &b) const { return std::hypot(x - b.x, y - b.y); }
bool Bestiole::enCollision(const Bestiole &b) const
{
    // Pour les collisions, chaque corps est assimile a un disque de diametre taille.
    return !(*this == b) && !estMorte() && !b.estMorte() && distance(b) < (getTaille() + b.getTaille()) / 2.;
}
bool Bestiole::jeTeVois(const Bestiole &b) const
{
    if (*this == b || estMorte() || b.estMorte())
        return false;
    const double d = distance(b);
    // gamma est un seuil de detection, pas une probabilite tiree a chaque pas.
    if (oreilles && d <= oreilles->distance && oreilles->gamma > b.getCamouflage())
        return true;
    if (!yeux || d > yeux->distance || yeux->gamma <= b.getCamouflage())
        return false;
    // Ramene l'ecart angulaire a [-pi, pi], meme au passage par zero.
    const double direction = std::atan2(y - b.y, b.x - x);
    return d == 0. || std::abs(std::remainder(direction - orientation, 2. * PI)) <= yeux->angle / 2.;
}
Detection Bestiole::detecterProches(
    std::vector<std::unique_ptr<Bestiole>> &bestioles) const
{
    Detection resultat;
    double minimum = std::numeric_limits<double>::infinity();

    for (std::unique_ptr<Bestiole> &p : bestioles)
    {
        Bestiole &autre = *p;
        if (!jeTeVois(autre))
            continue;

        resultat.proches.push_back(&autre);

        const double d = distance(autre);
        if (d < minimum)
        {
            minimum = d;
            resultat.plusProche = &autre;
        }
    }
    return resultat;
}
void Bestiole::setComportement(std::unique_ptr<Comportement> c)
{
    if (!c)
        throw std::invalid_argument("Une bestiole doit avoir un comportement");
    comportement = std::move(c);
    vitesse = vitesseCroisiere; // Annule l'acceleration de l'ancien comportement.
}
void Bestiole::setComportement(const Comportement &c)
{
    setComportement(
        std::unique_ptr<Comportement>(c.clone()));
}
void Bestiole::setOrientation(double angle)
{
    if (!std::isfinite(angle))
        throw std::invalid_argument("Orientation non finie");
    orientation = std::fmod(angle, 2. * PI);
    if (orientation < 0.)
        orientation += 2. * PI;
}
void Bestiole::setVitesse(double valeur)
{
    if (!std::isfinite(valeur) || valeur < 0. || !std::isfinite(valeur * (nageoires ? nageoires->nu : 1.)))
        throw std::invalid_argument("Vitesse invalide");
    vitesse = valeur;
}
void Bestiole::setPosition(double px, double py)
{
    if (!std::isfinite(px) || !std::isfinite(py))
        throw std::invalid_argument("Position non finie");
    x = px;
    y = py;
}
double Bestiole::getVitesseEffective() const
{
    // Combine les accessoires au deplacement, sans cumuler leurs effets dans vitesse.
    return vitesse * (nageoires ? nageoires->nu : 1.) / (carapace ? carapace->eta : 1.);
}
double Bestiole::getProbaMortCollision() const
{
    return probaMortCollision / (carapace ? carapace->omega : 1.);
}
double Bestiole::getCamouflage() const { return camouflage ? camouflage->psi : 0.; }

double Bestiole::getYeux() const { return yeux ? yeux->gamma : 0.; }

double Bestiole::getOreilles() const { return oreilles ? oreilles->gamma : 0.; }

double Bestiole::getCarapace() const { return carapace ? carapace->omega : 0.; }

double Bestiole::getNageoires() const { return nageoires ? nageoires->nu : 0.;}

const Comportement &Bestiole::getComportement() const { return *comportement; }
bool Bestiole::possede(TypeEquipement type) const
{
    switch (type)
    {
    case TypeEquipement::YEUX:
        return bool(yeux);
    case TypeEquipement::OREILLES:
        return bool(oreilles);
    case TypeEquipement::CARAPACE:
        return bool(carapace);
    case TypeEquipement::NAGEOIRES:
        return bool(nageoires);
    case TypeEquipement::CAMOUFLAGE:
        return bool(camouflage);
    }
    return false;
}
void Bestiole::equiperYeux(double distance, double angle, double gamma)
{
    if (!std::isfinite(distance) || distance <= 0. || !std::isfinite(angle) || angle <= 0. ||
        angle > 2. * PI || !std::isfinite(gamma) || gamma < 0. || gamma > 1.)
        throw std::invalid_argument("Parametres des yeux invalides");
    yeux.reset(new Yeux(distance, angle, gamma));
}
void Bestiole::equiperOreilles(double distance, double gamma)
{
    if (!std::isfinite(distance) || distance <= 0. || !std::isfinite(gamma) || gamma < 0. || gamma > 1.)
        throw std::invalid_argument("Parametres des oreilles invalides");
    oreilles.reset(new Oreilles(distance, gamma));
}
void Bestiole::equiperCarapace(double omega, double eta)
{
    if (!std::isfinite(omega) || omega < 1. || !std::isfinite(eta) || eta < 1.)
        throw std::invalid_argument("Parametres de carapace invalides");
    carapace.reset(new Carapace(omega, eta));
}
void Bestiole::equiperNageoires(double nu)
{
    if (!std::isfinite(nu) || nu < 1. || !std::isfinite(vitesse * nu) || !std::isfinite(vitesseCroisiere * nu))
        throw std::invalid_argument("Coefficient de nageoires invalide");
    nageoires.reset(new Nageoires(nu));
}
void Bestiole::equiperCamouflage(double valeur)
{
    if (!std::isfinite(valeur) || valeur < 0. || valeur > 1.)
        throw std::invalid_argument("Camouflage hors de [0, 1]");
    camouflage.reset(new Camouflage(valeur));
}
void Bestiole::initCoords(int xLim, int yLim)
{
    if (xLim <= 0 || yLim <= 0)
        throw std::invalid_argument("Dimensions du milieu invalides");
    x = Aleatoire::reel(0., xLim - 1.);
    y = Aleatoire::reel(0., yLim - 1.);
}
void Bestiole::draw(UImg &support) const
{
    if (estMorte())
        return;

    const Couleur rgb = comportement->getCouleur();
    const T couleur[] = {static_cast<T>(rgb[0]), static_cast<T>(rgb[1]), static_cast<T>(rgb[2])};
    const T noir[] = {0, 0, 0};
    // const T gris[] = {120, 120, 120};
    const T jaune[] = {255, 210, 0}; // Zone des yeux.
    const T bleu[] = {60, 150, 255}; // Zone des oreilles.

    const double rayon = getTaille() / 2.;
    const int cx = static_cast<int>(std::round(x)), cy = static_cast<int>(std::round(y));
    const int xt = static_cast<int>(x + std::cos(orientation) * rayon / 2.1);
    const int yt = static_cast<int>(y - std::sin(orientation) * rayon / 2.1);

    const float opacite = static_cast<float>(1.0 - getCamouflage());

    // Representation approchee des portees ; jeTeVois conserve le calcul exact.
    if (oreilles && oreilles->gamma > 0.) {
        support.draw_circle(cx, cy, static_cast<int>(std::round(oreilles->distance)), bleu, 0.12f);
    }
    if (yeux && yeux->gamma > 0.) {
        if (yeux->angle >= 2. * PI - 1e-9) {
            support.draw_circle(cx, cy, static_cast<int>(std::round(yeux->distance)), jaune, 0.18f);
        } else {
            const int segments = 32;
            // Secteur de vision : le centre suivi des points de l'arc.
            cimg_library::CImg<int> points(segments + 2, 2, 1, 1, 0);
            points(0, 0) = cx;
            points(0, 1) = cy;
            for (int i = 0; i <= segments; ++i) {
                const double angle = orientation - yeux->angle / 2. + yeux->angle * i / segments;
                points(i + 1, 0) = static_cast<int>(std::round(x + std::cos(angle) * yeux->distance));
                points(i + 1, 1) = static_cast<int>(std::round(y - std::sin(angle) * yeux->distance));
            }
            support.draw_polygon(points, jaune, 0.18f);
        }
    }

    if (possede(TypeEquipement::NAGEOIRES))
    {
        const int fx = static_cast<int>(std::sin(orientation) * rayon);
        const int fy = static_cast<int>(std::cos(orientation) * rayon);
        support.draw_line(cx - fx + 1, cy - fy + 1, cx + fx + 1, cy + fy + 1, couleur, opacite);
    }

    support.draw_ellipse(cx, cy, rayon, rayon / 5., -orientation / PI * 180., couleur, opacite);
    support.draw_circle(xt, yt, static_cast<int>(rayon / 2.), couleur, opacite);

    if (possede(TypeEquipement::CARAPACE))
        support.draw_circle(xt, yt, static_cast<int>(rayon / 4.), noir);
    // Affichage de l'identifiant
    support.draw_text(cx + 10, cy + 10,
                      std::to_string(id).c_str(),
                      noir, 0, 1, 13);
}
