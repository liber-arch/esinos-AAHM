# esinos - Mini-noyau simulé(Projet SE, UIR)
Mini noyau simulé en C, le programme regroupe trois parties dans un même menu : un ordonnanceur de processus, un gestionnaire de mémoire et un petit système de fichiers.

## Structure du dépot
```text
README.md
report.pdf               rapport du projet
demo.mp4                 vidéo de démonstration
code/
├── Makefile
├── data/
│   ├── procs.txt        processus lus par l'ordonnanceur
│   └── procs_idle.txt   variante avec un temps mort entre deux arrivées pour les tests
├── include/             un header par partie (sched.h, mem.h, fs.h...) + saisie.h
└── src/
    ├── main.c           menu principal
    ├── sched/           ordonnanceur : lecture du fichier, simulation, Gantt, métriques, sous-menu
    ├── mem/             gestion de la mémoire (mem.c)
    ├── fs/              système de fichiers (fs.c)
    └── util/            saisie.c : lecture d'un entier au clavier
```

## Prérequis

Linux ou WSL, gcc et make pour compiler.

## Compiler et Lancer
    cd code
    make
    ./esinos

    make clean supprime les executables precedents et les fichiers associés


## Utilisation
    Le menu principal propose 1 ordonnanceur, 2 gestionnaire mémoire, 3 système de fichiers et 0 pour quitter.
    Chacun de ces modules specifie les entiers a saisir pour utiliser les differentes fonctionalités de la meme maniere.
    Une saisie invalide (lettre, nombre hors limites) affiche un message d'erreur et repose la question.
    Ctrl+D ramène au menu précédent, ou quitte le programme depuis le menu principal.

### Ordonnanceur 
    Les processus sont lus dans data/procs.txt, une ligne par processus.
    La niceness sert de priorité : plus elle est petite, plus le processus est prioritaire.
    Le programme demande le quantum de Round Robin (entre 1 et 100), puis lance les quatre algorithmes à la suite :
    FCFS, SJF (non préemptif), priorité (non préemptif) et Round Robin.
    Pour chacun, il affiche le diagramme de Gantt, le tableau des temps de rotation et d'attente et les moyennes, puis un tableau comparatif qui signale le meilleur temps d'attente moyen.

### Gestionnaire Memoire
    Le Gestionnaire Memoire possede 5 fonctionnalités différentes : 
    1 - Traduit une adresse logique (0 à 31) en adresse physique en trois étapes : découpage en page et déplacement, lecture de la table des pages, calcul de l'adresse.
    Une page absente donne un défaut de page.
    2,3,4 - Remplacement de pages FIFO, LRU ou Optimal, pas à pas, sur une suite de référence classique ou sur la suite de Belady, avec 1 à 8 cadres.
    5 -  Simulation d'une TLB de 3 entrées sur 20 accès, puis calcul du taux de succès et du temps d'accès effectif (EAT).
    (Les pages font 4 octets)

### Systeme de fichiers
    1 - Crée un fichier : demande un nom et un contenu, réserve un inode libre et les blocs nécessaires.
    2 - Lit un fichier et affiche son contenu.
    3 - Liste les fichiers avec leur inode et leur taille (équivalent de ls)
    4 - Supprime un fichier : libère son inode, son entrée de répertoire et ses blocs dans la bitmap.
    5 - Affiche la table des inodes.
    6 -	Affiche la bitmap des blocs et le nombre de blocs libres.
    7 - Formate le disque après confirmation : tous les fichiers sont effacés.

## Vidéo et rapport
    Vous trouverez la vidéo de demonstration demo.mp4 ainsi que le rapport report.pdf a la racine du depot.


