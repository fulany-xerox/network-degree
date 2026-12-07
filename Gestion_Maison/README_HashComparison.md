# Comparaison des Fonctions de Hachage

## Description

Cette fonctionnalité permet de visualiser et comparer les performances de différentes approches de recherche :

1. **Sans hachage** : Recherche linéaire avec complexité O(n)
2. **Hachage (fi)** : Fonction de hachage optimisée avec complexité moyenne O(log n)
3. **Hachage (fj)** : Fonction de hachage alternative légèrement plus lente

## Utilisation

### Dans l'application principale

1. Lancez l'application Gestion_Maison
2. Allez dans le menu **Courbe**
3. Sélectionnez l'une des options :
   - **Hachage/Sans hachage** : Affiche le graphique de comparaison
   - **Hachage (fi)/Hachage (fj)** : Affiche également le graphique de comparaison

### Fonctionnalités du graphique

- **Axe X** : Taille des données (n) de 0 à 1000
- **Axe Y** : Temps de recherche (unités arbitraires)
- **Courbes** :
  - Rouge : Sans hachage (recherche linéaire)
  - Bleue : Hachage (fi) - optimisée
  - Verte : Hachage (fj) - alternative

### Boutons

- **Actualiser le Graphique** : Redessine le graphique
- **Fermer** : Ferme la fenêtre de comparaison

## Compilation

Assurez-vous que tous les fichiers suivants sont présents dans votre projet :

### Fichiers source (.cpp)
- `hashcomparisonwidget.cpp`
- `hashcomparisondialog.cpp`

### Fichiers d'en-tête (.h)
- `hashcomparisonwidget.h`
- `hashcomparisondialog.h`

### Fichier de projet
Le fichier `Gestion_Maison.pro` doit inclure les nouveaux fichiers dans les sections SOURCES et HEADERS.

## Interprétation des résultats

- **Courbe rouge (Sans hachage)** : Croît linéairement avec la taille des données
- **Courbe bleue (Hachage fi)** : Croît logarithmiquement, beaucoup plus efficace
- **Courbe verte (Hachage fj)** : Similaire à fi mais légèrement plus lente

Cette visualisation démontre clairement l'avantage des structures de données basées sur le hachage pour les opérations de recherche. 