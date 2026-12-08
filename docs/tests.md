# Vérification de la simulation

Depuis la racine, exécuter `make test`. Chaque scénario utilise le moteur de simulation en mémoire et les mêmes fabriques que l'application. Les assertions sont actives dans les binaires de test.

| Cas | Observation vérifiée |
|---|---|
| Clonage spontané et commande de clonage | Pour 300 graines, les deux chemins créent un individu vivant d'âge zéro, avec une nouvelle identité et la taille du parent. Les coordonnées sont dans l'aquarium et les quatre quadrants sont atteints. |
| Capteurs et équipement | Portée auditive, direction visuelle, seuil strict face au camouflage, coefficients des nageoires et de la carapace. |
| Comportements | Alignement grégaire, orientation vers la cible, déviation anticipée, fuite puis retour en croisière, conservation du type multiple au cours de 400 actions. |
| Déplacements | Rebond sur la paroi et collision frontale avec une cible que la bestiole rapide dépasserait en un pas. |
| Événements et export | Naissance, mort externe comptée une seule fois, changement de comportement, enregistrement et copie des CSV, relecture de configuration. |

## Deux scénarios de cinq pas

Les deux expériences commencent avec deux bestioles, une durée de vie de trois pas, une probabilité de mort en collision nulle et la graine 1. Chaque fin de pas vérifie la population initiale augmentée des naissances et clones et diminuée des trois causes de mort.

| Scénario | Population finale attendue et observée | Explication |
|---|---:|---|
| Vieillissement seul | 0 | Les deux animaux disparaissent au troisième pas. |
| Renouvellement | 3 | Au premier pas, une naissance et un clone sont demandés, puis un parent est tué. Une naissance spontanée a lieu à chaque fin de pas. Le bilan au cinquième pas donne 2 + 6 + 1 − 5 − 1 = 3. |

Les tests comparent ces bilans aux lignes effectivement exportées. Les taux forcés à zéro ou un isolent les transitions. Les 300 graines vérifient le placement des clones, sans mesurer la survie à long terme ni démontrer l'uniformité de la distribution. Les collisions sont échantillonnées par sous-pas avec un seuil circulaire. Le test de traversée porte sur un choc frontal. La lisibilité de l'affichage, les touches et les dialogues de saisie se vérifient dans la fenêtre avec les commandes du README.
