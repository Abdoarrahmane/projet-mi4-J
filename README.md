# Projet-mi4-J
# Crash Tech

Projet C de préING2 (CY Tech, 2026-2027) : statistiques sur les accidents de la route
survenus en France entre 2005 et 2024, à partir d'un fichier CSV de l'ONISR
(Observatoire National Interministériel de la Sécurité Routière).

## Prérequis

- un compilateur C (`gcc`) et `make` (Linux, macOS ou WSL sous Windows)
- le fichier de données au format CSV (par exemple `data.csv`)

## Compilation

Dans le dossier du projet :

```
make
```

Cela crée l'exécutable `crashTech`. Pour supprimer les fichiers générés
par la compilation (fichiers `.o` et exécutable) :

```
make clean
```

## Exécution

Le programme prend **obligatoirement 2 arguments** : le mode et le fichier de données.

```
./crashTech <MODE> <fichier.csv>
```

| Mode         | Description                                    |
|--------------|------------------------------------------------|
| `YEAR_DATA`  | statistiques d'accidents par année             |
| `AGE_DATA`   | pyramide des âges des personnes impliquées     |
| `CRASH_DATA` | recherche d'un accident par année et identifiant |

Exemples :

```
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

Si les arguments sont absents, si le mode est inconnu ou si le fichier est
invalide, le programme affiche un message d'erreur explicite et s'arrête.

## Utilisation des modes

Dans tous les modes, le fichier est d'abord chargé en mémoire (cela peut prendre
quelques secondes avec le fichier complet), puis un menu interactif s'affiche.
Pour quitter : saisir `0` en mode YEAR_DATA, `q` (ou `Ctrl+D`) en modes AGE_DATA et CRASH_DATA.

### YEAR_DATA

Le programme demande une année entre 2005 et 2024 et affiche :

- le nombre d'accidents,
- le nombre de victimes,
- la répartition par gravité (indemnes, tués, blessés graves, blessés légers).

Saisir `0` pour quitter. On peut consulter autant d'années que souhaité.

### AGE_DATA

Le programme affiche une pyramide des âges (pourcentages par âge). Menu :

```
1) Afficher la pyramide
2) Répartition par genre ou par type
3) Filtrer par type de personne
4) Filtrer par genre
5) Changer la taille des tranches d'âge
0) Quitter
```

- **Par genre** : hommes à gauche, femmes à droite.
- **Par type** : conducteurs, passagers, piétons.
- Les **filtres** se combinent. Exemple, pour la répartition des femmes piétonnes :
  choix `3` puis `3` (piétons), choix `4` puis `2` (femmes), puis choix `1`.
- **Bonus** : les âges peuvent être regroupés par tranches de 1, 5 ou 10 ans (choix `5`).

### CRASH_DATA

Le programme demande l'année puis l'identifiant (`collision_id`) d'un accident et affiche
son récapitulatif : la liste des véhicules (avec le type de trajet), puis pour chaque
véhicule la liste de ses victimes (type d'usager, genre, âge, gravité).
Si aucun accident ne correspond, le programme l'indique.

## Format du fichier CSV

Colonnes séparées par des points-virgules, avec cette ligne d'en-tête :

```
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
```

Chaque ligne décrit une victime d'un accident. Le programme vérifie l'en-tête et chaque
ligne ; en cas de problème, il indique le fichier et le numéro de ligne fautive.

## Organisation du code

Le code est découpé en modules (un `.c` et un `.h` par module) :

| Fichier            | Rôle                                                        |
|--------------------|-------------------------------------------------------------|
| `main.c`           | lecture des arguments et choix du mode                      |
| `common.c/.h`      | constantes, erreurs, calcul de l'âge, libellés              |
| `csv_reader.c/.h`  | ouverture et lecture du fichier CSV, ligne par ligne        |
| `ui.c/.h`          | affichage des titres et saisie sécurisée des nombres        |
| `year_data.c/.h`   | mode YEAR_DATA (tableau statique de 20 années)              |
| `age_data.c/.h`    | mode AGE_DATA (liste chaînée triée, un chaînon par âge)     |
| `crash_avl.c/.h`   | AVL des accidents, listes chaînées des véhicules et victimes |
| `crash_data.c/.h`  | mode CRASH_DATA (recherche dans l'AVL)                      |

## Structures de données

- **YEAR_DATA** : tableau statique de 20 cases (une par année).
- **AGE_DATA** : liste chaînée triée par âge croissant.
- **CRASH_DATA** : AVL dont chaque noeud est un accident (clé = année suivie du `collision_id`,
  par exemple `200500000001`). Chaque noeud contient une liste chaînée de véhicules, et
  chaque véhicule une liste chaînée de victimes.

La mémoire allouée dynamiquement est libérée avant la fin du programme
(sauf en cas d'erreur fatale, où le programme s'arrête directement).

## Limites connues

- En mode YEAR_DATA, les lignes d'un même accident doivent se suivre dans le fichier
  (c'est le cas du fichier fourni).
- Un fichier contenant seulement l'en-tête, sans aucune donnée, n'est pas refusé.
- Une ligne contenant plus de 9 colonnes n'est pas détectée.
- En mode CRASH_DATA, tous les accidents sont chargés en mémoire : le chargement du
  fichier complet prend quelques secondes.

## Auteurs

Projet réalisé en trinôme : Abdoarrahmane, bkamil916 et Ttiliass (pseudos GitHub).
