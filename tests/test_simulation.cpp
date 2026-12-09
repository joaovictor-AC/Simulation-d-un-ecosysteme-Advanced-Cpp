#include "Aleatoire.h"
#include "BestioleStd.h"
#include "FabriqueBestiolesStd.h"
#include "FabriqueComportements.h"
#include "Milieu.h"
#include "Statistiques.h"
#include <cassert>
#include <cmath>
#include <fstream>
#include <sstream>

using Type = TypeComportement;
static BestioleStd animal(double vitesse = 1., double mortalite = 0.)
{
    return BestioleStd(100, vitesse, 10., mortalite, FabriqueComportements::creer(Type::GREGAIRE));
}
static void perceptionEtComportements()
{
    auto a = animal(), b = animal();
    a.setPosition(50, 50); a.setOrientation(0); b.setPosition(60, 50);
    assert(!a.jeTeVois(b));
    a.equiperYeux(20, 1, .6); assert(a.jeTeVois(b));
    b.equiperCamouflage(.6); assert(!a.jeTeVois(b));
    b.setPosition(40, 50); b.equiperCamouflage(0); assert(!a.jeTeVois(b));
    a.equiperOreilles(15, .7); assert(a.jeTeVois(b));
    b.setPosition(20, 50); assert(!a.jeTeVois(b));
    auto protegee = animal(4., .8);
    protegee.equiperNageoires(2); protegee.equiperCarapace(4, 2);
    assert(protegee.getVitesseEffective() == 4 && protegee.getProbaMortCollision() == .2);

    std::vector<Bestiole*> proches{&b};
    b.setOrientation(1.);
    FabriqueComportements::creer(Type::GREGAIRE)->agir(a, proches, &b);
    assert(std::abs(a.getOrientation()-1.) < 1e-8);
    FabriqueComportements::creer(Type::KAMIKAZE)->agir(a, proches, &b);
    assert(std::cos(a.getOrientation()) < -.99);
    a.setOrientation(0.); b.setOrientation(std::acos(-1.)); b.setPosition(61,50);
    FabriqueComportements::creer(Type::PREVOYANTE)->agir(a, proches, &b);
    assert(std::abs(std::sin(a.getOrientation())) > .5);
    auto c = animal(), d = animal(), e = animal();
    for (auto *voisin : {&c,&d,&e}) { voisin->setPosition(61,50); proches.push_back(voisin); }
    auto peur = FabriqueComportements::creer(Type::PEUREUSE);
    peur->agir(a, proches, &b);
    assert(a.getVitesse() == 3 && std::cos(a.getOrientation()) < -.99);
    peur->agir(a, {}, nullptr); assert(a.getVitesse() == 1);
    auto multiple = FabriqueComportements::creer(Type::MULTIPLE);
    for (int i=0; i<400; ++i) multiple->agir(a, proches, &b);
    assert(multiple->getType() == Type::MULTIPLE);
    a.setPosition(0, 0); a.setOrientation(std::acos(-1.)); a.setVitesse(1);
    a.bouge(30,30); assert(a.getX() > .99 && std::cos(a.getOrientation()) > .99);
}

// La collision doit etre detectee meme si un pas complet depasse la cible.
static void collisionRapide()
{
    Milieu m(200,100);
    m.addMember(std::unique_ptr<Bestiole>(new BestioleStd(animal(40,1))));
    m.addMember(std::unique_ptr<Bestiole>(new BestioleStd(animal(0,0))));
    auto &p = m.getBestioles();
    p[0]->setPosition(20,50); p[0]->setOrientation(0); p[1]->setPosition(40,50);
    p[1]->setOrientation(0);
    m.step();
    assert(p.size() == 1 && m.getMortsCollision() == 1);
    assert(std::cos(p[0]->getOrientation()) < -.99);
}

static void scenario(bool croissance)
{
    ConfigurationAquarium config;
    config.population = 2;
    config.largeur = 200; config.hauteur = 160;
    config.TAUX_NAISSANCE = croissance ? 1 : 0;
    config.TAUX_CLONAGE = 0; config.ageLimite = {3,3};
    config.probaMortCollision = {0,0};
    Aleatoire::initialiser(config.graine);
    FabriqueBestiolesStd fabrique(config);
    Milieu m(config.largeur,config.hauteur); m.setFabrique(&fabrique);
    Statistiques stats(config);
    for (int i=0; i<config.population; ++i) m.addMember(fabrique.creerBestiole());
    stats.enregistrerSimulation(0,m);
    for (int pas=1; pas<=5; ++pas) {
        if (croissance && pas==1) {
            const int id = m.getBestioles()[0]->getId();
            assert(m.changerPersonnalite(id,Type::PEUREUSE));
            assert(m.getBestioles()[0]->getComportement().getType()==Type::PEUREUSE);
            assert(m.clonerBestiole(id) && m.naissance() && m.tuerBestiole(id));
            assert(!m.tuerBestiole(id));
        }
        m.step([&](const Bestiole &b){stats.enregistrerBestiole(b);});
        for (auto &b : m.getBestioles()) stats.enregistrerBestiole(*b);
        stats.sauvegarderBestioles(); stats.enregistrerSimulation(pas,m);
        // Bilan de population, y compris les interventions manuelles.
        const int attendu = 2+m.getNaissances()+m.getClonages()-m.getMortsAge()-m.getMortsCollision()-m.getMortsExternes();
        assert(static_cast<int>(m.getBestioles().size()) == attendu);
    }
    stats.copierAuPas(5); stats.terminer();
    std::ifstream csv(stats.dossier()+"/simulation_statistiques_pas_5.csv");
    std::string ligne, derniere;
    while (std::getline(csv,ligne)) derniere=ligne;
    assert(derniere.find(croissance ? "5,3,5,0,1,6,1," : "5,0,2,0,0,0,0,") == 0);
    ConfigurationAquarium copie;
    std::ifstream fichier(stats.dossier()+"/configuration.txt"); copie.lire(fichier);
    assert(copie.population == 2 && copie.TAUX_NAISSANCE == config.TAUX_NAISSANCE);
    std::cout << derniere << '\n';
}
int main()
{
    perceptionEtComportements(); collisionRapide(); scenario(false); scenario(true);
}
