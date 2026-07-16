<div align="center">

# CampusPath

### Mini-projet C: Graphes, Dijkstra et navigation dans un campus

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Topic](https://img.shields.io/badge/Topic-Data%20Structures-10B981?style=for-the-badge)
![Algorithm](https://img.shields.io/badge/Algorithm-Dijkstra-F59E0B?style=for-the-badge)

</div>

Mini-projet de **Structure de Donnees en langage C** autour des graphes et de l'algorithme de Dijkstra.

L'idee du projet est simple: on modelise un petit campus comme un graphe. Chaque lieu est un sommet, chaque chemin entre deux lieux est une arete, et chaque distance represente le temps estime en minutes. Le programme cherche ensuite le chemin le plus court entre deux lieux choisis par l'utilisateur.

## Idee du projet

Au lieu de faire un exemple abstrait avec des lettres `A`, `B`, `C`, ce projet transforme Dijkstra en petit outil pratique:

> "Je suis dans un lieu du campus. Quelle est la route la plus rapide pour arriver a un autre lieu ?"

Cela rend le mini-projet plus facile a comprendre, a presenter, et a ameliorer.

## Apercu

```text
============================================================
              CampusPath - Dijkstra en C
============================================================
Mini-projet Structure de Donnees: graphes et plus court chemin

Menu
  1. Afficher les lieux du campus
  2. Afficher les connexions
  3. Chercher le plus court chemin
  4. Comprendre rapidement Dijkstra
  0. Quitter
```

## Carte simplifiee

```mermaid
graph TD
    A[Entree principale] -->|4| B[Administration]
    A -->|3| H[Parking]
    H -->|2| B
    B -->|5| C[Bibliotheque]
    B -->|6| D[Amphi A]
    C -->|4| E[Bloc Informatique]
    D -->|3| E
    E -->|2| F[Laboratoire IA]
    E -->|4| G[Cafeteria]
    G -->|5| I[Terrain sport]
    F -->|6| I
```

## Ce que le projet montre

- Representation d'un graphe avec une matrice d'adjacence.
- Utilisation de l'algorithme de Dijkstra.
- Reconstruction du chemin avec un tableau `previous`.
- Menu interactif en console.
- Code separe en fichiers `main.c`, `graph.c` et `graph.h`.
- Affichage du trajet complet avec les distances entre chaque etape.

## Exemple de scenario

L'utilisateur peut demander le chemin le plus court entre:

- `Entree principale`
- `Laboratoire IA`
- `Cafeteria`
- `Bibliotheque`
- `Bloc Informatique`

Le programme affiche le chemin exact et la distance totale.

```text
Chemin le plus court:
  Entree principale -> Administration -> Bibliotheque -> Bloc Informatique -> Laboratoire IA

Details du trajet:
  Entree principale   -> Administration       : 4 min
  Administration      -> Bibliotheque         : 5 min
  Bibliotheque        -> Bloc Informatique    : 4 min
  Bloc Informatique   -> Laboratoire IA       : 2 min

Distance totale: 15 minutes
```

## Structure du projet

```text
CampusPath-Dijkstra/
|-- include/
|   `-- graph.h
|-- src/
|   |-- graph.c
|   `-- main.c
|-- Makefile
|-- .gitignore
`-- README.md
```

## Compilation

Avec `make`:

```bash
make
./campuspath
```

Ou directement avec `gcc`:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/graph.c -o campuspath
./campuspath
```

## Explication simple de Dijkstra

Dijkstra sert a trouver le plus court chemin depuis un point de depart vers les autres points d'un graphe, quand les distances sont positives.

Dans ce projet:

1. Le lieu de depart prend la distance `0`.
2. Tous les autres lieux commencent avec une distance tres grande.
3. Le programme choisit a chaque etape le lieu non visite le plus proche.
4. Il regarde ses voisins et met a jour leurs distances si un chemin plus court est trouve.
5. Le tableau `previous` garde le lieu precedent pour reconstruire le chemin final.

## Fichiers importants

| Fichier | Role |
| --- | --- |
| `src/main.c` | Menu, saisie utilisateur, affichage principal |
| `src/graph.c` | Creation du graphe, Dijkstra, affichage du chemin |
| `include/graph.h` | Structures et prototypes |
| `Makefile` | Compilation rapide du projet |

## Pourquoi ce projet est utile

Ce mini-projet transforme une notion theorique du cours en application concrete. Au lieu d'afficher seulement des tableaux, il donne un cas pratique: se deplacer dans un campus et trouver le chemin le plus rapide.

## Ameliorations possibles

- Ajouter un fichier texte pour charger les lieux et les connexions.
- Ajouter plusieurs cartes: campus, ville, reseau informatique.
- Sauvegarder les resultats dans un fichier.
- Remplacer la matrice par des listes d'adjacence.
- Ajouter une petite interface graphique plus tard.

## Auteur

Projet realise dans le cadre du module **Structure de Donnees en C**.
