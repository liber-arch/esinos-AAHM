# esinos - Mini-noyau simulé(Projet SE, UIR)
# ESINOS - Mini Noyau Simulé

Une simulation modulaire d'un mini-noyau développée dans le cadre du cours de programmation système à l'**Université Internationale de Rabat (UIR)**. Ce projet implémente les composants fondamentaux d'un système d'exploitation, en mettant l'accent sur la gestion de la mémoire virtuelle, les algorithmes de remplacement de pages et l'ordonnancement des processus.

---

## 🛠️ Environnement & Technologies

* **Langage :** C (C99 / C11)
* **Outils de compilation & débogage :** GCC, GNU Make, GDB, Valgrind
* **Environnement :** Linux (testé sous Ubuntu / WSL)
* **Gestion de versions :** Git & GitHub

---

## 📂 Structure du Dépôt

```text
.
├── include/            # Fichiers d'en-tête (mémoire virtuelle, tables de pages, processus)
├── src/                # Fichiers sources d'implémentation
│   ├── main.c          # Point d'entrée du noyau et harnais de test
│   ├── memory.c        # Mappage mémoire virtuelle et interface de table de pages
│   ├── replacement.c   # Algorithmes de remplacement de pages (FIFO, LRU, Optimal)
│   └── scheduler.c     # Logique d'ordonnancement des processus
├── tests/              # Tests unitaires et scripts de validation
├── Makefile            # Automatisation de la compilation
└── README.md           # Documentation du projet
