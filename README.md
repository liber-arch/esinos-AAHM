
# esinos — Noyau de Système d'Exploitation Simulé

Simulation en espace utilisateur d'un système d'exploitation développée dans le cadre du module **Systèmes d'Exploitation** (**ESIN — Université Internationale de Rabat**, Pr. Ilias Tougui).  
Le projet regroupe un **ordonnanceur de processus**, un **gestionnaire de mémoire** (avec `menu_memoire()`), un **menu intégré** et, en bonus, un **mini-système de fichiers** basé sur des inodes.

---

## Table des matières
1. [Aperçu et objectifs](#aperçu-et-objectifs)
2. [Architecture du dépôt](#architecture-du-dépôt)
3. [Fonctionnalités et jalons](#fonctionnalités-et-jalons)
4. [Concepts de systèmes d'exploitation couverts](#concepts-de-systèmes-d-exploitation-couverts)
5. [Compilation et exécution](#compilation-et-exécution)
6. [Scénario de démonstration (Soutenance)](#scénario-de-démonstration-soutenance)
7. [Organisation de l'équipe et soutenance](#organisation-de-l-équipe-et-soutenance)

---

## Aperçu et objectifs
**esinos** simule en espace utilisateur les mécanismes centraux d'un noyau afin d'illustrer concrètement les notions vues en cours et en TP :
- **Ordonnancement CPU** : exécution et comparaison de politiques d'ordonnancement avec diagramme de Gantt et métriques temporelles.
- **Gestion de la mémoire** : pagination, traduction d'adresses logiques en adresses physiques, algorithmes de remplacement de pages et calcul du temps d'accès effectif (EAT) via le TLB.
- **Bonus — Mini-système de fichiers** : gestion de fichiers/blocs via une table d'inodes sur un fichier-disque simulé.

---

## Architecture du dépôt
```text
esinos/
├── code/              # Code source commenté (C / Python) et Makefile / scripts de build
│   ├── main.c         # Point d'entrée et menu intégré principal
│   ├── scheduler.c/.h # Module ordonnanceur (FCFS, SJF, RR, Priority, Gantt)
│   ├── mem.c/.h       # Module gestion mémoire (menu_memoire, pagination, TLB, FIFO/LRU/Optimal)
│   └── fs.c/.h        # [Bonus] Mini-système de fichiers à base d'inodes
├── README.md          # Documentation du projet et guide d'utilisation
├── report.pdf         # Rapport technique (2 à 4 pages : approche, difficultés, résultats, lien avec le cours)
└── demo.mp4           # Vidéo de démonstration (caméra ouverte)
```

---

## Fonctionnalités et jalons
- **Jalon 1 — Ordonnanceur CPU** :
  - Algorithmes supportés : **FCFS**, **SJF**, **Round Robin (RR)** (avec quantum configurable) et **Priority** (préemptif / non préemptif selon l'implémentation).
  - Affichage d'un **diagramme de Gantt** textuel/chronologique.
  - Calcul des **temps d'attente moyens** et **temps de séjour moyens** (turnaround time).
- **Jalon 2 — Gestionnaire mémoire (`menu_memoire()`)** :
  - Découpage en **pages** et **cadres** (frames) et **traduction d'adresse logique → adresse physique**.
  - Simulation des défauts de page et éviction avec **FIFO**, **LRU** et **Optimal**.
  - Prise en compte du **TLB** (taux de succès / hit ratio, temps d'accès TLB et mémoire) pour le calcul de l'**EAT** (*Effective Access Time*).
- **Jalon 3 (Bonus) — Mini-système de fichiers** :
  - Stockage sur un fichier-disque virtuel avec **allocation par inodes** et gestion des blocs.
  - Opérations de base : **créer**, **lire**, **supprimer** et inspection de la **table d'inodes**.
- **Jalon 4 — Menu intégré & documentation** :
  - Navigation unifiée depuis le menu principal vers chaque module, accompagnée de `report.pdf` (2–4 pages) et `demo.mp4`.

---

## Concepts de systèmes d'exploitation couverts
- **Processus & ordonnancement** : FCFS, SJF, RR, Priority, préemption, diagramme de Gantt, temps d'attente et temps de séjour.
- **Mémoire virtuelle & pagination** : page vs cadre, traduction logique → physique, défaut de page, politiques FIFO / LRU / Optimal, TLB et calcul d'EAT.
- **Système de fichiers (bonus)** : structure d'inode, allocation de blocs et persistance sur fichier-disque.

---

## Compilation et exécution
### Prérequis
- Environnement Linux / WSL (Ubuntu) avec `gcc` (ou `python3` si implémenté en Python) et `make`.

### Compilation
```bash
cd code
make
```
*(Ou compilation directe en C, à adapter selon vos fichiers sources :)*
```bash
gcc -Wall -Wextra -std=c11 main.c scheduler.c mem.c fs.c -o esinos
```

### Lancement
```bash
./esinos
```
Suivez ensuite les options du menu interactif pour tester l'ordonnanceur, le gestionnaire mémoire (`menu_memoire()`) ou le système de fichiers bonus.

---

## Scénario de démonstration (Soutenance)
1. **Ordonnanceur** : lancer des jeux de processus et afficher les diagrammes de Gantt pour **FCFS**, **SJF** et **RR**, puis comparer les temps d'attente et de séjour moyens.
2. **Mémoire** : exécuter une séquence de références mémoire pour montrer l'éviction **FIFO** pas à pas, comparer avec **LRU** (et **Optimal** / **EAT** via TLB).
3. **Bonus système de fichiers** : créer, lire et supprimer un fichier puis afficher l'état de la **table d'inodes**.

---

## Organisation de l'équipe et soutenance
- **Groupe** : 3 à 4 étudiants du même groupe de TP (ESIN / UIR)[span_28].
- **Format de la soutenance** : pendant la séance de TP (15 min max par groupe), avec tirage aléatoire de **4 cartes** (**2 CODE** et **2 CONCEPT**) ; chaque membre doit maîtriser les deux aspects[span_29]nothing.
- **Auteurs** : ALI BEROUAYEL / HAMZA LAHMAMI / AYMEN KUMHANG / MOHAMED AMINE ESSANNARHI