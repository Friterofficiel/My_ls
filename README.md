# My_ls - Projet ETNA

Bienvenue dans mon projet `my_ls` ! C'est une réimplémentation simplifiée de la commande standard `ls` en langage C.

## Objectif du projet

L'objectif est d'apprendre à interagir avec le système de fichiers sous Linux :
- Lire le contenu d'un dossier
- Récupérer les informations détaillées des fichiers (taille, date, droits)
- Gérer des options de ligne de commande
- Trier et formater l'affichage proprement

## Structure du projet

Le code est divisé en plusieurs fichiers pour être clair et organisé :

1.  **Makefile** : Le "chef d'orchestre" pour compiler le projet facilement avec `make`.
2.  **my_ls.h** : Le fichier "header" qui définit les structures de données et liste toutes les fonctions.
3.  **main.c** : Le point d'entrée. Il s'occupe de lire les options (`-l`, `-a`, `-R`, etc.).
4.  **utils.c** : Contient des petites fonctions pratiques (afficher du texte, comparer des mots, manipuler des chemins).
5.  **entries.c** : S'occupe de la lecture physique du disque (ouvrir un dossier, lister les fichiers).
6.  **sort.c** : L'intelligence du tri (ordre alphabétique, tri par date avec `-t`, inversion avec `-r`).
7.  **display.c** : Gère la mise en forme graphique (affichage simple ou format long type `-l`).
8.  **list.c** : Coordonne tout le reste et gère la récursivité (`-R`).

## Comment l'utiliser ?

### 1. Compilation
Dans le terminal, tape :
```bash
make
```
Cela va créer un fichier exécutable nommé `my_ls`.

### 2. Exécution
Tu peux l'utiliser comme le vrai `ls` :
```bash
./my_ls              # Liste le dossier courant
./my_ls -l           # Affichage détaillé
./my_ls -a           # Affiche aussi les fichiers cachés
./my_ls -R /home     # Explore récursivement tous les sous-dossiers
./my_ls -l -t -r     # Détail, trié par date, et inversé
```

## Pourquoi ce code est "spécial" ?

- **100% fait maison** : Aucune fonction de haut niveau comme `printf` n'a été utilisée. Tout passe par la fonction système `write`.
- **Commenté ligne par ligne** : J'ai ajouté des explications partout pour que même quelqu'un qui n'a jamais fait de C puisse comprendre la logique.
- **Gestion de la mémoire** : Chaque octet utilisé par le programme est proprement nettoyé (free) pour éviter les fuites de mémoire.

---
Projet réalisé dans le cadre du cursus ETNA.
