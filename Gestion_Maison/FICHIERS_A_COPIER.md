# 📁 FICHIERS ESSENTIELS À COPIER

Ce fichier liste tous les fichiers nécessaires pour transférer votre projet Qt avec le style et les photos vers un autre ordinateur.

## 🎨 FICHIERS DE STYLE ET INTERFACE

### Interface Utilisateur (.ui)
- `mainwindow.ui` ✅ - Interface principale avec menus stylés

### Code Source (.h et .cpp)
- `mainwindow.h` et `mainwindow.cpp` - Fenêtre principale avec style CSS
- `homewidget.h` et `homewidget.cpp` - Widget d'accueil
- `photoviewerdialog.h` et `photoviewerdialog.cpp` - Visualiseur de photos
- `displayhousedialog.h` et `displayhousedialog.cpp` - Dialogue d'affichage des maisons
- `hashcomparisondialog.h` et `hashcomparisondialog.cpp` - Comparaison de hachage

### Gestion des Photos
- `photo_utils.h` et `photo_utils.cpp` - Utilitaires pour les chemins de photos

## 🗄️ FICHIERS DE BASE DE DONNÉES

### Connexion
- `SeConnecter.h` et `SeConnecter.cpp` - Gestion de la connexion MySQL

### Structure de Données
- `table_hachage.h` et `table_hachage.cpp` - Table de hachage pour les maisons
- `maisons_postgresql_sans_date.sql` - Script de création de la base de données

## 📸 FICHIERS D'IMPORT DES PHOTOS

### Scripts d'Import
- `import_photos.py` - Script Python pour importer les photos
- `import_photos.ps1` - Script PowerShell alternatif
- `import_photos.bat` - Script batch pour Windows
- `import_photos_simple.bat` - Script batch simple

### Documentation
- `README_IMPORT_PHOTOS.md` - Guide d'utilisation des scripts d'import
- `FICHIERS_A_COPIER.md` - Ce fichier

## 🎯 FICHIERS DE RESSOURCES

### Images et Icônes
- Dossier `assets/` - Contient `logo_galletech.svg` et autres ressources
- Tout fichier `.qrc` - Fichiers de ressources Qt

### Configuration du Projet
- `*.pro` - Fichier de projet Qt
- `CMakeLists.txt` - Si vous utilisez CMake
- `*.pri` - Fichiers d'inclusion de projet

## 📋 INSTRUCTIONS DE TRANSFERT

### 1. Copier les Fichiers
```bash
# Créer un dossier pour le transfert
mkdir Projet_Transfert
cd Projet_Transfert

# Copier tous les fichiers listés ci-dessus
```

### 2. Installer les Prérequis sur le Nouvel Ordinateur
- **Qt 5.15+** avec MinGW
- **MySQL Server** avec la base `gestion_maison`
- **Python 3.6+** (pour l'import des photos)
- **Module mysql-connector-python** : `pip install mysql-connector-python`

### 3. Configurer la Base de Données
```sql
-- Créer la base de données
CREATE DATABASE gestion_maison;

-- Exécuter le script SQL
mysql -u root -p gestion_maison < maisons_postgresql_sans_date.sql
```

### 4. Importer les Photos
```bash
# Option 1: Script batch (recommandé)
import_photos_simple.bat

# Option 2: Script Python
python import_photos.py

# Option 3: Script PowerShell
powershell -ExecutionPolicy Bypass -File "import_photos.ps1"
```

### 5. Adapter les Chemins
Modifier le chemin des photos dans `photo_utils.cpp` :
```cpp
QString PhotoUtils::photosBasePath = "Nouveau/Chemin/Vers/Photos";
```

## 🔧 CONFIGURATION SPÉCIFIQUE

### Paramètres de Base de Données
Modifier dans `SeConnecter.cpp` et `import_photos.py` :
- Host: `127.0.0.1`
- Database: `gestion_maison`
- User: `root`
- Password: `votre_mot_de_passe`
- Port: `3306`

### Chemin des Photos
Modifier dans `import_photos.py` et `import_photos.ps1` :
```python
PHOTOS_PATH = r"Nouveau\Chemin\Vers\Les\Photos"
```

## ✅ VÉRIFICATION POST-TRANSFERT

1. **Compilation** : Le projet se compile sans erreur
2. **Base de données** : Connexion réussie
3. **Photos** : 2140 photos importées (535 maisons × 4 photos)
4. **Interface** : Style noir/bleu appliqué correctement
5. **Fonctionnalités** : Recherche, affichage, insertion fonctionnent

## 🆘 DÉPANNAGE

### Erreurs de Compilation
- Vérifier les chemins Qt dans le fichier `.pro`
- S'assurer que tous les fichiers `.h` et `.cpp` sont présents

### Erreurs de Base de Données
- Vérifier que MySQL est démarré
- Contrôler les paramètres de connexion
- S'assurer que la base `gestion_maison` existe

### Photos Non Affichées
- Vérifier le chemin dans `photo_utils.cpp`
- S'assurer que les photos sont importées dans la base
- Contrôler les permissions d'accès aux fichiers

## 📞 SUPPORT

En cas de problème :
1. Vérifier les logs d'erreur
2. Contrôler la configuration
3. S'assurer que tous les prérequis sont installés
4. Vérifier les chemins et permissions 