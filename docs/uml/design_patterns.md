# Modélisation et choix de conception

Ce document explique nos choix de conception, comme le demande le sujet (partie 5.1). Pour chaque choix, nous donnons le besoin du sujet auquel il répond, la façon dont nous l'avons réalisé et ce qu'il apporte. Les diagrammes cités sont dans ce dossier `docs/`.

Le design pattern principal du projet est le **Factory Method**, utilisé pour créer les bestioles. Nous utilisons trois design patterns : **Factory Method** pour créer les bestioles, **Strategy** pour les comportements et **Prototype** pour le clonage. Enfin, nous expliquons pourquoi nous n'avons pas utilisé de Singleton ni de Decorator.

## Résumé

| Besoin du sujet | Notre choix | Classes concernées |
|---|---|---|
| 2.1 Centraliser la création des bestioles et pouvoir ajouter de nouvelles espèces | Factory Method | `FabriqueBestioles`, `FabriqueBestiolesStd`, `Bestiole`, `BestioleStd` |
| 2.1 Une seule fabrique par simulation, partagée | une seule fabrique créée dans `main` et donnée au milieu (pas de Singleton) | `main`, `Milieu` |
| 2.5 Cinq comportements, qui peuvent changer pendant la simulation | Strategy : le comportement est un objet séparé ; la bestiole garde un pointeur vers lui | `Comportement` et ses 5 sous-classes |
| 2.3 Une bestiole peut se cloner en une bestiole identique | Prototype : méthode `clone()` | `Bestiole`, `BestioleStd`, `Comportement` |
| 2.4 Zéro ou plusieurs capteurs et accessoires par bestiole | un emplacement optionnel par équipement (pas de Decorator) | `Yeux`, `Oreilles`, `Nageoires`, `Carapace`, `Camouflage` |

Diagrammes d'ensemble : `01_cas_utilisation.png` (ce que l'utilisateur peut faire) et `02_classes_vue_complete.png` (toutes les classes).

## Factory Method : la création des bestioles

**Le besoin.** Le sujet demande de centraliser la création des bestioles et de prévoir l'ajout de nouvelles espèces plus tard. Les bestioles doivent recevoir leur comportement selon les pourcentages choisis par l'utilisateur, au début comme pour les naissances en cours de simulation.

**Notre solution.** Nous avons une classe abstraite `FabriqueBestioles` et une fabrique concrète `FabriqueBestiolesStd`. De la même façon, `Bestiole` est une classe abstraite et `BestioleStd` est l'espèce concrète.

La méthode `creerBestiole()` de `FabriqueBestioles` fait tout ce qui est commun à toutes les espèces :
1. elle tire le comportement selon les pourcentages ;
2. elle crée la bestiole en appelant `nouvelleBestiole()` ;
3. elle lui donne ou non chaque capteur et chaque accessoire, selon les probabilités de la configuration.

`nouvelleBestiole()` est la seule étape qui dépend de l'espèce. C'est une méthode virtuelle pure, que chaque fabrique concrète redéfinit pour créer sa propre espèce. C'est le principe du Factory Method.

**Ce que ça apporte.** Le `Milieu` ne connaît que `FabriqueBestioles` et `Bestiole` : il ne sait pas quelle espèce il manipule. Pour ajouter une nouvelle espèce, il suffit de créer deux classes (la nouvelle espèce et sa fabrique) et de choisir cette fabrique dans `main.cpp`. On ne modifie ni `Milieu`, ni `Bestiole`, ni `FabriqueBestioles`. Le tirage du comportement et des équipements n'est écrit qu'une fois et sert à toutes les espèces.

**Une seule fabrique, sans Singleton.** Le sujet dit qu'une simulation doit avoir une seule ressource de création, partagée. Un Singleton aurait rendu la fabrique unique pour tout le programme. On n'aurait alors pas pu lancer deux simulations avec deux configurations différentes, et nos tests auraient tous partagé la même fabrique. Nous créons donc une seule fabrique dans `main`, puis nous la donnons au `Milieu` avec `setFabrique()`. Chaque test crée sa propre fabrique avec sa propre configuration.

**La fabrique de comportements.** `FabriqueComportements::creer(type)` crée un comportement à partir de son type. C'est le seul endroit du code qui connaît les cinq classes de comportement. Elle est utilisée par la fabrique de bestioles, par la touche P (changement de comportement) et par les tests.

Diagrammes : `03_classes_factory_method.png` (classes) et `06_sequence_naissance.png` (une naissance, spontanée ou avec la touche N).

## Strategy : le comportement, un objet séparé accessible par un pointeur

**Le besoin.** Chaque bestiole a un comportement parmi cinq : grégaire, peureuse, kamikaze, prévoyante ou personnalités multiples. Le sujet demande que ce comportement puisse changer pendant la simulation, à la suite d'un événement extérieur.

**Notre solution.** Le comportement n'est pas écrit dans la classe `Bestiole`. C'est un objet à part : une classe abstraite `Comportement` avec une méthode `agir()`, et une sous-classe par comportement (`Gregaire`, `Peureuse`, `Kamikaze`, `Prevoyante`, `PersoMultiples`). Chaque bestiole garde un pointeur vers son comportement : `std::unique_ptr<Comportement>`. À chaque pas, la bestiole regarde quelles voisines elle détecte, puis demande à son comportement de décider de sa nouvelle direction et de sa vitesse.

**Pourquoi un pointeur plutôt qu'un comportement fixe dans chaque bestiole.**
- **On peut changer de comportement.** Pour changer le comportement d'une bestiole, il suffit de remplacer l'objet pointé (`setComportement()`). La bestiole garde son identifiant, son âge, sa position et ses équipements. Si le comportement était fixé dans la classe (par exemple une classe `BestioleGregaire`), il faudrait détruire la bestiole et en créer une nouvelle.
- **On ne peut pas faire autrement en C++.** `Comportement` est une classe abstraite : on ne peut pas créer d'objet `Comportement` directement. Pour appeler le bon `agir()` selon le comportement réel, il faut passer par un pointeur (ou une référence). Une référence ne peut pas être changée après sa création, donc elle ne permettrait pas de changer de comportement.
- **Espèce et comportement restent indépendants.** Le sujet précise que l'espèce n'a rien à voir avec le comportement. Avec des sous-classes du type `BestioleGregaire`, il faudrait une classe pour chaque couple espèce et comportement. Avec un pointeur, n'importe quelle espèce peut avoir n'importe quel comportement.
- **Ajouter un comportement ne touche pas la bestiole.** Il suffit d'écrire une nouvelle sous-classe de `Comportement` et de l'ajouter dans les listes des comportements (type, fabrique de comportements, menu, statistiques). `Bestiole` et la boucle de simulation ne changent pas.

**Pourquoi `unique_ptr`.** Chaque bestiole a son propre comportement, qu'elle ne partage avec personne : un comportement garde des informations qui lui sont propres, comme la personnalité en cours d'une bestiole à personnalités multiples. Avec `unique_ptr`, le comportement est détruit automatiquement quand la bestiole meurt ou change de comportement, sans `delete` à écrire. Le compilateur interdit aussi de copier le pointeur par erreur : pour donner un comportement à une bestiole, on le transfère avec `std::move`.

**Personnalités multiples.** `PersoMultiples` est un comportement qui contient lui-même un autre comportement. Tous les 50 à 149 pas, il en choisit un nouveau au hasard parmi les quatre autres et le laisse décider à sa place. La bestiole reste « à personnalités multiples », comme le demande le sujet : elle garde sa couleur violette.

Diagrammes : `04_classes_comportements_clonage.png` (classes) et `08_sequence_changement_comportement.png` (changement de comportement avec la touche P).

## Prototype : le clonage par clone()

**Le besoin.** Une bestiole peut se diviser en deux bestioles identiques, spontanément ou avec la touche C.

**Notre solution.** `Bestiole` a une méthode virtuelle pure `clone()`, que chaque espèce redéfinit pour se copier elle-même. `Comportement` a aussi sa propre méthode `clone()`. Le `Milieu` appelle `clone()` sans savoir quelle est l'espèce de la bestiole.

La copie est complète : les équipements sont recopiés et le comportement est copié par son propre `clone()`, avec ses informations internes. Le clone reçoit un nouvel identifiant, son âge repart de zéro, et il garde l'âge limite de son parent. Le `Milieu` le place à un endroit au hasard dans l'aquarium.

**Pourquoi cette solution.** Sans `clone()`, le `Milieu` devrait tester le type de chaque bestiole pour savoir quelle classe créer, et il faudrait modifier ce test à chaque nouvelle espèce. De la même façon, la bestiole ne connaît son comportement qu'à travers la classe `Comportement` : elle ne peut le copier qu'en lui demandant de se copier lui-même.

**Pourquoi un placement au hasard.** Au début, le clone apparaissait sur son parent. Ils entraient alors en collision dès le pas suivant : seules 17 paires sur 300 survivaient 30 pas. En plaçant le clone ailleurs, 197 à 200 paires sur 200 survivent, selon le comportement. Les rares pertes viennent des kamikazes, qui foncent sur la bestiole la plus proche.

Diagramme : `07_sequence_clonage.png` (clonage spontané ou avec la touche C).

## Capteurs et accessoires : pourquoi pas de Decorator

**Le besoin.** Chaque bestiole peut avoir zéro ou plusieurs capteurs différents (yeux, oreilles) et zéro ou plusieurs accessoires différents (nageoires, carapace, camouflage).

**Notre solution.** `Bestiole` a un emplacement pour chaque équipement : un `std::unique_ptr` vers `Yeux`, `Oreilles`, `Nageoires`, `Carapace` et `Camouflage`. Si le pointeur est vide, la bestiole n'a pas cet équipement. Les classes d'équipement contiennent seulement leurs paramètres (portée, capacité de détection, coefficients). C'est `Bestiole` qui applique leur effet : vitesse, probabilité de mort en collision, camouflage et détection des autres bestioles.

**Pourquoi pas de Decorator.** Nous avons pensé au Decorator, mais il ne convenait pas ici :
1. **Chaque équipement existe au plus une fois.** Le sujet parle d'équipements « différents » : une bestiole n'a jamais deux paires d'yeux. Un Decorator sert à empiler autant de couches qu'on veut ; un emplacement par type d'équipement nous suffit.
2. **Les équipements ne font pas la même chose.** Les nageoires changent la vitesse, la carapace la vitesse et la mortalité, le camouflage la discrétion, les yeux et les oreilles la perception. Avec un Decorator, chaque équipement aurait dû reprendre toutes les méthodes de la bestiole, juste pour en modifier une ou deux.
3. **La détection a besoin de chaque capteur séparément.** Pour savoir si une bestiole en voit une autre, on compare la capacité des oreilles, puis celle des yeux, au camouflage de l'autre. Avec un Decorator, il aurait fallu parcourir toute la chaîne d'objets pour retrouver chaque capteur, et faire de même pour l'affichage.
4. **Une bestiole doit rester un seul objet.** Avec un Decorator, la bestiole serait enveloppée dans plusieurs objets. Le clonage et l'identifiant deviendraient plus compliqués.

**Limite.** Pour ajouter un nouveau type d'équipement, il faut modifier `Bestiole`. Nous l'acceptons, car le sujet fixe la liste des équipements, alors qu'il prévoit de nouvelles espèces et des changements de comportement.

Diagramme : `09_classes_capteurs_accessoires.png`.

## Ce que nos choix permettent d'ajouter facilement

| Ajout | Fichiers à créer | Fichiers existants à modifier | `Bestiole` ou la boucle de simulation modifiées ? |
|---|---|---|---|
| Nouvelle espèce | 4 (2 classes) | 1 (`main.cpp`) | non |
| Nouveau comportement | 2 (1 classe) | les listes des comportements : type, fabrique de comportements, pourcentages par défaut, saisie et menu, statistiques | non |
| Nouveau type d'équipement | 2 (1 classe) | `Bestiole`, `FabriqueBestioles`, configuration | oui |

Les deux évolutions prévues par le sujet, de nouvelles espèces et des comportements qui changent, ne demandent aucune modification de `Bestiole` ni de la boucle de simulation.

## Liste des diagrammes

| Fichier | Contenu |
|---|---|
| `01_cas_utilisation.png` | cas d'utilisation : configuration, observation, événements extérieurs, sauvegarde |
| `02_classes_vue_complete.png` | toutes les classes |
| `03_classes_factory_method.png` | Factory Method avec les classes du projet |
| `04_classes_comportements_clonage.png` | comportements et clonage |
| `05_sequence_pas_simulation.png` | déroulement d'un pas de simulation |
| `06_sequence_naissance.png` | naissance |
| `07_sequence_clonage.png` | clonage |
| `08_sequence_changement_comportement.png` | changement de comportement |
| `09_classes_capteurs_accessoires.png` | capteurs et accessoires |
