Projet Perceptron - Classification Multi-Classes

# Description

Ce projet constitue un Perceptron capable de gérer plusieurs classes et est développé en langage C.

Il propose une interface pour importer des ensembles de données au format CSV, former le modèle, examiner les statistiques et visualiser les limites de décision de manière graphique avec Gnuplot sous forme de nuage de points.

## Installation

1. Cloner le projet

Téléchargez le code sur votre ordinateur :

git clone [https://gitlab.esiea.fr/goma/perceptron]

cd perceptron

### Compilation

Le projet s'appuie sur un Makefile pour simplifier le processus de compilation. Ouvrez un terminal à la racine du projet et exécutez simplement :

make

Cela va compiler les fichiers sources et créer l'exécutable dans le répertoire bin/.

Pour nettoyer le projet, c'est-à-dire enlever les fichiers compilés, utilisez make clean.

#### Utilisation

Pour exécuter l'application :

. /perceptron

Voici un exemple d'utilisation lorsque vous démarrez le programme :

Une fois dans le menu principal, suivez ces instructions avec le fichier iris_simple.csv inclus :

Option 3 (Charger CSV) : Saisissez iris. csv (Ratio recommandé : 0.8).

Option 7 (Initialisation) : Paramétrez le modèle (Taux d'apprentissage : 0.7, Époques : 1000).

Option 8 (Entraînement) : Démarrez le processus d'apprentissage.

Option 10 (Test) : Évaluez la précision sur les données non encore vues.

Option 12 (Visualisation) : Affichez la frontière de décision (Nécessite Gnuplot).

Option 13 (GIF) : Permet de voir l'évolution de la droite de décision lors des sessions d'entraînement

##### Technologies utilisées

Langage : C

Visualisation : Gnuplot et ImageMagick

Bibliothèques : Standard C (math. h, stdio. h, stdlib. h, string. h)

Système d'exploitation : Linux 

###### Éléments techniques

→ Prérequis

Pour exécuter ce projet, vous aurez besoin de :
- GCC en tant que compilateur
- Make pour construire le projet
- GNUPlot pour la visualisation
- Système d'exploitation Linux pour certaines commandes
- ImageMagick pour la création du GIF 

→ Structure du projet

├── Makefile Script d'automatisation

├── bin/ Exécutable final

├── build/ Fichiers objets (. o)

├── data/ Fichiers CSV

├── models/ Sauvegardes des modèles (. bin)

└── src/ Code source

    ├── main.c Point d'entrée

    ├── data/ Gestion des ensembles de données et CSV

    ├── interface/ Menu utilisateur

    ├── perceptron/ Création et entraînement du ML

    ├── stats/ Calculs statistiques

    └── viz/ Génération du graphique

Projet élaboré dans le cadre du module "Challenges Techniques 1" à l'ESIEA par :

→ GOMA Dorian  

→ SOUMELONG EBEMBO Frank