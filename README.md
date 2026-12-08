# Aquarium

Simulation C++11 d'un écosystème de bestioles. Pour compiler sous Linux, installez un compilateur C++11 (g++), GNU Make, les en-têtes et la bibliothèque X11 ainsi que les bibliothèques de threads. Sur Debian ou Ubuntu, les paquets nécessaires à la compilation sont `build-essential` et `libx11-dev`. CImg est fourni dans `external/`. La fenêtre nécessite une session graphique X11 ou XWayland.

## Compiler et lancer

```sh
make -j2
make run
```

Entrez cinq pourcentages entiers de somme 100, dans l'ordre grégaire, peureuse, kamikaze, prévoyante et multiple. Chaque naissance tire son comportement selon ces poids.

Pour répéter une simulation avec les mêmes paramètres et la même graine sur la même installation, lancez `./build/main configs/exemple.txt`. Modifiez ce fichier texte pour comparer les populations, probabilités, équipements et intervalles sans recompiler. Les paramètres omis gardent leurs valeurs par défaut. Les probabilités sont entre 0 et 1, sauf la distribution des comportements exprimée en pour cent. Les angles sont en radians et les distances en pixels.

## Commandes

| Touche dans la fenêtre | Action |
|---|---|
| N | Faire naître une bestiole |
| M | Tuer la bestiole dont on saisit l'identifiant dans le terminal |
| C | Cloner la bestiole sélectionnée |
| P | Choisir le nouveau comportement de la bestiole sélectionnée |
| S | Copier les deux CSV au pas courant |
| Échap | Terminer la simulation |

Chaque clone peut apparaître n'importe où dans l'aquarium. La couleur du corps indique le comportement. Le secteur jaune et le disque bleu indiquent les zones de vision et d'audition. La barre transversale représente les nageoires, le point noir la carapace et l'opacité le camouflage.

## Résultats

Chaque lancement crée un répertoire `results/date_heure_indice/` avec la configuration effective et sa graine. Le fichier `simulation_statistiques.csv` conserve une ligne par pas, y compris le pas initial. Les naissances, clones et morts sont cumulés depuis le départ. Le fichier `bestiole_statistiques.csv` conserve le dernier état connu de chaque individu. La touche S enregistre une copie datée par le numéro de pas.

## Vérification

Exécutez `make test` pour lancer les tests sans fenêtre. Les résultats des scénarios se trouvent dans `build/test-runs/results/`. Les cas étudiés et leurs limites figurent dans [le compte rendu](docs/tests.md).
