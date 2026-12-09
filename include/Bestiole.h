#ifndef BESTIOLE_H
#define BESTIOLE_H
#include "UImg.h"
#include "Comportement.h"
#include "Yeux.h"
#include "Oreilles.h"
#include "Carapace.h"
#include "Nageoires.h"
#include "Camouflage.h"
#include <memory>
#include <vector>
enum class TypeEquipement
{
    YEUX,
    OREILLES,
    CARAPACE,
    NAGEOIRES,
    CAMOUFLAGE
};
class Milieu;
class Bestiole;
// References non possedees vers les voisins percus dans le milieu.
struct Detection
{
    std::vector<Bestiole *> proches;
    Bestiole *plusProche = nullptr;
};
// Etat commun aux especes ; comportement et equipements possedes par l'individu.
class Bestiole
{
private:
    static int next;

private:
    int id;
    int age = 0;
    int ageLimite;
    double x = 0., y = 0.; // Positions reelles pour conserver les petits deplacements.
    double orientation, vitesse, vitesseCroisiere;
    double taille, probaMortCollision;
    bool marqueeMorte = false;
    std::unique_ptr<Comportement> comportement;
    std::unique_ptr<Yeux> yeux;
    std::unique_ptr<Oreilles> oreilles;
    std::unique_ptr<Carapace> carapace;
    std::unique_ptr<Nageoires> nageoires;
    std::unique_ptr<Camouflage> camouflage;

public:
    explicit Bestiole(int ageLimite, double vitesseCroisiere,
                      double taille, double probaMortCollision, std::unique_ptr<Comportement> comportement);
    Bestiole(const Bestiole &);            // Nouvelle identite, copie profonde de l'etat.
    Bestiole &operator=(const Bestiole &) = delete; // Interdit d'ecraser un individu par copie.
    Bestiole(Bestiole &&) noexcept;
    Bestiole &operator=(Bestiole &&) noexcept;
    virtual ~Bestiole();   // virtuel : detruit correctement une espece derivee via un Bestiole*

    // Chaque espece se clone elle-meme (nouveau-ne : age nul, nouvel identifiant).
    // Methode virtuelle pure : Bestiole est une classe abstraite.
    virtual std::unique_ptr<Bestiole> clone() const = 0;

    void choisirMouvement(Milieu &);
    void bouge(int xLim, int yLim, double fraction = 1.);
    void collision(const Bestiole &);
    void vieillir();
    void mourir() { marqueeMorte = true; } // Suppression differee par Milieu::step().
    bool estMorte() const { return marqueeMorte; }
    double distance(const Bestiole &) const;
    bool enCollision(const Bestiole &) const;
    bool jeTeVois(const Bestiole &) const; // Yeux OU oreilles.
    Detection detecterProches(std::vector<std::unique_ptr<Bestiole>> &bestioles) const;

    void setComportement(std::unique_ptr<Comportement>); // Transfere la propriete.
    void setComportement(const Comportement &); // Conserve une copie independante.
    void setOrientation(double angle);
    void setVitesse(double valeur);
    void setPosition(double px, double py);

    int getId() const { return id; }
    int getAge() const { return age; }
    int getAgeLimite() const { return ageLimite; }
    double getX() const { return x; }
    double getY() const { return y; }
    double getTaille() const { return taille; }
    double getOrientation() const { return orientation; }
    double getVitesse() const { return vitesse; }

    double getVitesseCroisiere() const { return vitesseCroisiere; }
    double getVitesseEffective() const;
    double getProbaMortCollision() const;
    double getCamouflage() const;
    double getYeux() const;
    double getOreilles() const;
    double getCarapace() const;
    double getNageoires() const;
    const Comportement &getComportement() const;

    bool possede(TypeEquipement type) const;
    // Ouverture des yeux en radians (pi/2 par defaut).

    void equiperYeux(double distance = 80., double angle = 1.5707963267948966, double gamma = 0.8);
    void equiperOreilles(double distance = 50., double gamma = 0.6);
    void equiperCarapace(double omega = 2., double eta = 1.5);
    void equiperNageoires(double nu = 1.5);
    void equiperCamouflage(double valeur = 0.5);
    
    void initCoords(int xLim, int yLim);
    void draw(UImg &) const;
    friend bool operator==(const Bestiole &a, const Bestiole &b) { return a.id == b.id; }

protected:
    // Utilise par clone() des especes derivees : age et etat de mort sont prives.
    void devenirNouveauNe() { age = 0; marqueeMorte = false; }
};
#endif
