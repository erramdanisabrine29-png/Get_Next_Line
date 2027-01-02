*This project has been created as part of the 42 curriculum by saerramd.*

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:000000,60:2B1020,100:FF69B4&height=160&section=header&text=get_next_line&fontSize=65&fontColor=FFE4F1&desc=Reading%20a%20line%20from%20a%20file%20descriptor&descSize=15&descAlignY=72" alt="get_next_line" width="100%"/>

![Language](https://img.shields.io/badge/Language-C-FF69B4?style=for-the-badge&logo=c&logoColor=white&labelColor=111111)
![Type](https://img.shields.io/badge/Type-File%20Reading-D63384?style=for-the-badge&labelColor=111111)
![Concept](https://img.shields.io/badge/Concept-Static%20Variables-FF69B4?style=for-the-badge&labelColor=111111)
![Memory](https://img.shields.io/badge/Memory-Dynamic%20Allocation-2B2B2B?style=for-the-badge&labelColor=111111)
![School](https://img.shields.io/badge/School-42-FF69B4?style=for-the-badge&labelColor=111111)

</div>

---

## Sommaire

1. [Description](#description)
2. [Instructions](#instructions)
3. [Fonctionnement général](#fonctionnement-général)
4. [Algorithme](#algorithme)
6. [Détail des fonctions](#détail-des-fonctions)
8. [Structure du dépôt](#structure-du-dépôt)
9. [Ressources](#ressources)

---

## Description

**get_next_line** est un projet du tronc commun de 42 qui consiste à développer une fonction capable de lire un fichier ou une entrée standard et de retourner son contenu **une ligne à la fois**.

Contrairement à une lecture classique avec `read()`, qui récupère un nombre défini d'octets, `get_next_line()` permet de récupérer une ligne complète à chaque appel, jusqu'à rencontrer le caractère `\n` ou atteindre la fin du fichier (`EOF`).

Ce projet permet de comprendre plusieurs concepts fondamentaux du langage C :

- Les descripteurs de fichiers (*File Descriptors*).
- La lecture de données avec `read()`.
- L'allocation et la libération dynamique de mémoire.
- La gestion des chaînes de caractères.
- Les variables statiques (`static`).
- La gestion de la mémoire entre plusieurs appels d'une même fonction.

Le prototype de la fonction est :

```c
char    *get_next_line(int fd);
```

La fonction retourne une chaîne contenant la ligne lue, ou `NULL` lorsqu'il n'y a plus rien à lire ou lorsqu'une erreur se produit.

### Présentation

| | |
|:---|:---|
| **Objectif** | Lire un fichier ligne par ligne à partir d'un descripteur de fichier. |
| **Livrable** | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| **Langage** | C |
| **Concepts** | `read`, `static`, `malloc`, `free`, `EOF`, `BUFFER_SIZE` |
| **Fonctions externes** | `read`, `malloc`, `free` |

---

## Instructions

### Compilation

Le projet doit être compilé avec `cc` et les options suivantes :

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c
```

`BUFFER_SIZE` définit le nombre d'octets que `read()` tente de lire à chaque appel.

Il est possible de modifier cette valeur pendant la compilation :

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
get_next_line.c get_next_line_utils.c main.c
```

Le projet doit également pouvoir être compilé sans définir explicitement `BUFFER_SIZE`, grâce à une valeur par défaut définie dans le code.


## Fonctionnement général

Le principe de `get_next_line()` repose sur une lecture progressive des données.

Au lieu de lire tout le fichier en une seule fois, la fonction utilise `read()` pour récupérer des blocs de données de taille `BUFFER_SIZE`.

Les données lues sont conservées dans une variable statique appelée `saved`. Cette variable permet de garder les caractères qui n'ont pas encore été retournés lors d'un appel précédent.

### 1. Lecture des données

La fonction `read_file()` utilise `read()` pour récupérer des caractères depuis le descripteur de fichier.

La lecture continue tant qu'aucun caractère `\n` n'est trouvé et que la fin du fichier n'est pas atteinte.

### 2. Accumulation des données

Chaque bloc lu est ajouté au contenu déjà conservé dans `saved`.

Cette opération permet de reconstruire progressivement une ligne, même lorsque celle-ci est plus longue que `BUFFER_SIZE`.

### 3. Extraction de la ligne

Lorsque `\n` est trouvé, la fonction `extract_line()` parcourt le contenu de `saved`.

Elle alloue une nouvelle chaîne et copie les caractères jusqu'au premier `\n`, inclus lorsqu'il existe.

### 4. Conservation du reste

Après l'extraction, les caractères qui suivent le `\n` sont conservés dans une nouvelle chaîne.

L'ancien contenu de `saved` est libéré, puis remplacé par le reste.

Ces caractères seront utilisés lors du prochain appel à `get_next_line()`.

### Schéma de fonctionnement

```text
          get_next_line(fd)
                  |
                  v
          Vérification de fd
                  |
                  v
          Allocation buffer
                  |
                  v
             read_file()
                  |
                  v
          Recherche de '\n'
                  |
          +-------+-------+
          |               |
       Trouvé           Absent
          |               |
          |           Lire encore
          |               |
          +-------<-------+
                  |
                  v
            extract_line()
                  |
          +-------+-------+
          |               |
       Nouvelle        Reste des
        ligne           données
          |               |
          v               v
       Retourner       Conserver dans
         line             saved
```

---

## Algorithme

### Principe de l'algorithme

L'algorithme choisi repose sur une **lecture par blocs suivie d'une extraction progressive des lignes**.

L'objectif est de ne lire que les données nécessaires pour retourner la prochaine ligne, sans charger l'intégralité du fichier en mémoire.

**Étape 1 — Initialisation**

- Vérifier que le descripteur `fd` est valide.
- Vérifier que `BUFFER_SIZE` est positif.
- Allouer un buffer temporaire de `BUFFER_SIZE + 1` octets.

**Étape 2 — Lecture avec `read()`**

La fonction `read_file()` effectue la lecture dans une boucle.

À chaque itération :

- Lire jusqu'à `BUFFER_SIZE` octets.
- Vérifier le résultat de `read()`.
- Ajouter `'\0'` à la fin des données lues.
- Ajouter le nouveau bloc au contenu déjà présent dans `saved`.
- Rechercher le caractère `\n`.

La boucle s'arrête lorsqu'un saut de ligne est trouvé ou lorsque `read()` retourne `0`, indiquant la fin du fichier.

**Étape 3 — Extraction**

La fonction `extract_line()` recherche le premier `\n` dans `saved`.

Elle calcule la longueur de la ligne, alloue la mémoire nécessaire et copie les caractères dans une nouvelle chaîne.

Le `\n` est inclus dans la ligne retournée lorsqu'il est présent.

**Étape 4 — Mise à jour de la mémoire**

Les caractères restants après la ligne extraite sont copiés dans une nouvelle chaîne avec `ft_strdup()`.

L'ancien contenu est libéré avec `free()`, puis `saved` est mis à jour pour conserver uniquement les données restantes.

**Étape 5 — Retour**

La fonction retourne la ligne extraite.

Au prochain appel, elle reprend la lecture à partir des données conservées dans `saved`, sans perdre les caractères déjà lus.

---

## Détail des fonctions

### Fonction principale

| Fonction | Prototype | Rôle |
|:---|:---|:---|
| `get_next_line` | `char *get_next_line(int fd)` | Point d'entrée : valide le descripteur, prépare le buffer, appelle les fonctions de lecture et d'extraction, puis retourne la ligne. |

### Fonctions auxiliaires

| Fonction | Rôle |
|:---|:---|
| `read_file` | Lit les données avec `read()` et les accumule dans `saved` jusqu'à trouver `\n` ou atteindre EOF. |
| `extract_line` | Extrait la première ligne de `saved`, puis conserve les caractères restants. |
| `ft_strchr` | Recherche un caractère dans une chaîne, notamment `\n`. |
| `ft_strjoin` | Concatène deux chaînes afin d'accumuler les blocs lus. |
| `ft_strdup` | Duplique les caractères restants après l'extraction d'une ligne. |

---

## Structure du dépôt

```text
.
├── get_next_line.h
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line_bonus.c
├── get_next_line_bonus_utils.c
├── get_next_line_bonus.h
└── README.md
```

---

## Ressources

### Documentation et références

- `man 2 read` : documentation de la fonction `read()`.
- `man 2 open` : ouverture d'un fichier.
- `man 2 close` : fermeture d'un descripteur de fichier.
- [Static variables in C](https://en.cppreference.com/w/c/language/storage_duration) : durée de vie et stockage des variables.
- [File descriptors](https://man7.org/linux/man-pages/man2/open.2.html) : documentation des descripteurs de fichiers.

### Utilisation de l'IA

L'IA a été utilisée comme outil d'appui pour la **documentation** : rédaction et mise en forme de ce README. Le code de la bibliothèque (fonctions,`get_next_line.h`) a été écrit, testé et compris par saerramd.

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:000000,60:2B1020,100:FF69B4&height=100&section=footer" alt="" width="100%"/>

</div>