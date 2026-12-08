# Aquarium

Simulation C++11 d'un écosystème de bestioles. Pour compiler sous Linux, installez un compilateur C++11 (g++), GNU Make, les en-têtes et la bibliothèque X11 ainsi que les bibliothèques de threads. Sur Debian ou Ubuntu, les paquets nécessaires à la compilation sont `build-essential` et `libx11-dev`. CImg est fourni dans `external/`. La fenêtre nécessite une session graphique X11 ou XWayland.

## Compiler et lancer

```sh
make -j2
make run          # équivalent à ./build/main
```

Entrez cinq pourcentages entiers de somme 100, dans l'ordre grégaire, peureuse, kamikaze, prévoyante et multiple. Chaque naissance tire son comportement selon ces poids.

Pour choisir tous les paramètres sans recompiler, lancez `./build/main configs/exemple.txt`. Modifiez ce fichier texte pour comparer les populations, probabilités, équipements et intervalles. Les paramètres omis gardent leurs valeurs par défaut. Les probabilités sont entre 0 et 1, sauf la distribution des comportements exprimée en pour cent. Les angles sont en radians et les distances en pixels.

Si la saisie ou la configuration est invalide, le programme affiche `Erreur : ...` et s'arrête avec le code de retour 1.

### Rejouer une simulation

Chaque lancement enregistre sa configuration effective, graine comprise, dans `results/date_heure_indice/configuration.txt`. Pour rejouer la même simulation sur la même installation, passez ce fichier en argument :

```sh
./build/main results/date_heure_indice/configuration.txt
```

Le déroulement n'est identique que si aucune touche n'est utilisée pendant l'exécution, car les événements externes modifient les tirages aléatoires.

## Commandes

| Touche dans la fenêtre | Action |
|---|---|
| N | Faire naître une bestiole |
| M | Tuer une bestiole : saisir son identifiant dans le terminal |
| C | Cloner une bestiole : saisir son identifiant dans le terminal |
| P | Changer le comportement d'une bestiole : saisir son identifiant, puis un choix de 1 à 5 dans le terminal |
| S | Copier les deux CSV au pas courant |
| Échap | Terminer la simulation |

L'identifiant de chaque bestiole est affiché à côté d'elle dans la fenêtre. Pendant une saisie dans le terminal (touches M, C et P), la simulation est en pause jusqu'à la validation. Chaque clone peut apparaître n'importe où dans l'aquarium.

## Lecture de l'affichage

| Couleur du corps | Comportement |
|---|---|
| Vert | Grégaire |
| Bleu | Peureuse |
| Rouge | Kamikaze |
| Orange | Prévoyante |
| Violet | Personnalités multiples |

Le secteur jaune et le disque bleu indiquent les zones de vision et d'audition. La barre transversale représente les nageoires, le point noir la carapace et l'opacité le camouflage.

## Résultats

Chaque lancement crée un répertoire `results/date_heure_indice/` avec la configuration effective et sa graine.

- `simulation_statistiques.csv` conserve une ligne par pas, y compris le pas initial : population, morts par âge, par collision et externes, naissances, clones, puis pourcentage de chaque comportement. Les naissances, clones et morts sont cumulés depuis le départ.
- `bestiole_statistiques.csv` conserve le dernier état connu de chaque individu. Les colonnes d'équipement contiennent la caractéristique de l'équipement : `camouflage` (psi), `yeux` et `oreilles` (capacité de détection gamma), `carapace` (omega), `nageoires` (nu). La valeur 0 signifie que la bestiole ne possède pas cet équipement.
- La touche S enregistre une copie des deux fichiers, suffixée par le numéro de pas.

`make clean` supprime les fichiers de compilation et `make clean_results` supprime le répertoire `results/`.

## Vérification

Exécutez `make test` pour lancer les tests sans fenêtre. Les résultats des scénarios se trouvent dans `build/test-runs/results/`. Les cas étudiés et leurs limites figurent dans [le compte rendu](docs/tests.md).

## Documentation

- [Sujet du BE](docs/BE.pdf)
- [Compte rendu des tests](docs/tests.md)
- [Diagrammes UML](docs/uml/index.html) : cas d'utilisation, diagrammes de classes et de séquences
