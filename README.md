
# Projet Snake 

**Système testé :** Windows.

## Prérequis

Pour compiler et exécuter le projet il faut:

-CMake (version 3.26 minimum).<br>
-Un compilateur compatible avec le C++20.<br>
-Git, pour récupérer la bibliothèque 'terminal_ctrl'

## Organisation du code

Le projet est organisé en plusieurs fichiers afin de séparer les différentes responsabilités :

| 'position.hpp' | Définit la structure 'Position', qui contient les coordonnées x et y. <br>
| 'grille.hpp' | Gère les dimensions du plateau et la détection des murs. <br>
| 'snake.hpp' | Contient la structure du serpent, son corps, sa direction, son score et ses déplacements. <br>
| 'random.hpp' / 'random.cpp' | Gèrent la génération de nombres aléatoires pour la disposition de la nourriture. <br>
| 'main.cpp' | Contient le menu, les choix du joueur, la génération de nourriture, la boucle de jeu, l'affichage et la gestion des collisions. <br>
| 'CMakeLists.txt' | Configure la compilation du projet et récupère automatiquement 'terminal_ctrl'.<br>


## Amélioration réalisée : 
### contrôles personnalisables

Une amélioration ajoutée au projet est la possibilité de choisir son mode de contrôle avant de commencer une partie.

Le joueur peut ainsi utiliser les flèches directionnelles, WASD ou ZQSD selon ses préférences.

Pour cela, les touches sont converties en une valeur de type 'Direction', utilisée ensuite par le serpent pour déterminer son déplacement.

### Bouton pause
L'utilisateur a la possibilité de mettre son jeu en pause en utilisant la touche p qui va afficher un message pour lui dire si il est en pause ou non.

### Vitesse augmentant graduellement
Dès que le score va augmenter le jeu va s'accèlérer, jusqu'à atteindre une vitesse maximale de 40.

## Amélioration suggérée : 

Sur le rendu dans le terminal, par exemple la grilles n'a pas l'air de faire la meme taille en width et height.



## Difficultés rencontrées et solutions

### Déplacement du serpent et suivi du corps

L'une des premières difficultés a été de comprendre comment déplacer le serpent tout en conservant la position de chaque segment de son corps.

La tête correspond au premier élément de 'body' ('body[0]'). Lors d'un déplacement, les segments doivent reprendre les anciennes positions du segment qui les précède.

Pour cela, les positions sont copiées en parcourant le corps dans le bon ordre, de la queue vers la tête.

Une autre difficulté concernait la croissance du serpent. Il a fallu sauvegarder l'ancienne position de la queue avant le déplacement afin de pouvoir ajouter un nouveau segment lorsque le serpent mange de la nourriture.

### Affichage dans le terminal

L'affichage du plateau m'a également demandé plusieurs ajustements.

Chaque case doit afficher un seul élément : un mur, la tête, le corps, la nourriture ou un espace vide. Il fallait donc éviter qu'une même case affiche plusieurs symboles.

Il m'a fallu un peu de temps pour bien comprend à quoi servait 'terminal_control' qui a été utilisé afin de replacer le curseur au début du terminal et redessiner le plateau au même endroit.

Le curseur est également masqué pendant la partie, puis restauré à la fin, afin de limiter les clignotements.

Et difficulté un peu bête; j'ai mis du temp à comprendre que je devais ouvrir le terminal en grand écran pour limiter le clignotement.

### Contrôles personnalisables

La gestion des touches a nécessité de comprendre le fonctionnement de 'get_key_non_blocking()', qui renvoie une touche sous forme de 'std::optional'.

Il a fallu convertir les touches reçues en valeurs de type 'Direction', tout en séparant le choix du mode de contrôle de la lecture des touches pendant la partie.

## Autres difficultés rencontrées

D'autres problèmes ont été rencontrés pendant le développement :

- **Génération de la nourriture :** éviter qu'elle apparaisse sur le corps du serpent.
- **Fichiers d'en-tête :** éviter les inclusions répétées et les problèmes liés à l'organisation des fichiers.
- **Génération aléatoire :** éviter certaines boucles pouvant se répéter indéfiniment.
- **Compilation :** une ancienne instance de 'main.exe' pouvait empêcher la recompilation du programme.
