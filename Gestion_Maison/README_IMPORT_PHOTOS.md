# 📸 Import des Photos dans la Base de Données

Ce guide explique comment importer les photos du dataset Houses dans votre base de données MySQL.

## 📋 Prérequis

1. **Python 3.6+** installé sur votre système
2. **Base de données MySQL** configurée avec les tables `maisons` et `photos`
3. **Dataset Houses** disponible dans le dossier spécifié

## 🚀 Import Rapide (Recommandé)

### Option 1: Script Batch (Windows)
```bash
# Double-cliquez sur le fichier ou exécutez dans le terminal
import_photos.bat
```

### Option 2: Script Python Direct
```bash
python import_photos.py
```

## 📁 Structure des Photos

Le script s'attend à trouver les photos dans :
```
C:\Users\Hp\Music\photo_maisons\Houses-dataset\Houses Dataset\
```

Format des noms de fichiers :
- `1_bathroom.jpg`
- `1_bedroom.jpg`
- `1_frontal.jpg`
- `1_kitchen.jpg`
- `2_bathroom.jpg`
- etc...

## 🔧 Configuration

### Modifier le chemin des photos
Si vos photos sont dans un autre dossier, modifiez la variable `PHOTOS_PATH` dans `import_photos.py` :

```python
PHOTOS_PATH = r"Votre\Chemin\Vers\Les\Photos"
```

### Configuration de la base de données
Modifiez les paramètres de connexion dans `import_photos.py` si nécessaire :

```python
DB_CONFIG = {
    'host': '127.0.0.1',
    'database': 'gestion_maison',
    'user': 'root',
    'password': 'votre_mot_de_passe',
    'port': 3306
}
```

## 📊 Résultat Attendu

Après l'import, vous devriez avoir :
- **2140 photos** importées (535 maisons × 4 photos)
- **535 maisons** avec photos associées
- Chaque maison aura 4 photos : bathroom, bedroom, frontal, kitchen

## 🔍 Vérification

Le script affiche automatiquement :
- Nombre de photos trouvées
- Progression de l'import
- Statistiques finales
- Exemples de maisons avec leurs photos

## 🛠️ Utilisation dans l'Application Qt

### Intégration avec PhotoUtils
L'application utilise la classe `PhotoUtils` pour gérer les chemins des photos :

```cpp
#include "photo_utils.h"

// Obtenir le chemin complet d'une photo
QString photoPath = PhotoUtils::getPhotoPath("1_bathroom.jpg");

// Vérifier si une photo existe
if (PhotoUtils::photoExists("1_bathroom.jpg")) {
    // Charger la photo
}
```

### Modification du chemin des photos
Dans votre application Qt, vous pouvez changer le chemin des photos :

```cpp
PhotoUtils::setPhotosBasePath("Nouveau/Chemin/Vers/Photos");
```

## ❗ Dépannage

### Erreur de connexion à la base de données
- Vérifiez que MySQL est démarré
- Vérifiez les paramètres de connexion
- Assurez-vous que la base `gestion_maison` existe

### Erreur "Module mysql-connector non trouvé"
```bash
pip install mysql-connector-python
```

### Photos non trouvées
- Vérifiez le chemin dans `PHOTOS_PATH`
- Assurez-vous que les fichiers .jpg existent
- Vérifiez les permissions d'accès au dossier

### Erreur de permissions
- Exécutez le script en tant qu'administrateur si nécessaire
- Vérifiez les permissions sur le dossier des photos

## 📝 Fichiers Créés

- `import_photos.py` - Script principal d'import
- `import_photos.bat` - Script batch pour Windows
- `photo_utils.h` - En-tête pour la gestion des photos
- `photo_utils.cpp` - Implémentation des utilitaires photos
- `README_IMPORT_PHOTOS.md` - Ce fichier

## 🎯 Prochaines Étapes

1. Exécutez l'import des photos
2. Testez l'affichage des photos dans votre application Qt
3. Vérifiez que toutes les photos se chargent correctement
4. Ajustez le chemin des photos si nécessaire

## 📞 Support

Si vous rencontrez des problèmes :
1. Vérifiez les logs d'erreur affichés par le script
2. Assurez-vous que tous les prérequis sont satisfaits
3. Vérifiez la configuration de votre base de données 